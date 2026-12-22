// Runs game functions recompiled and native from the same guest RAM and compares the results.
// Driven by tools/native_compare.py. Output is one tab-separated line per function.
#include "../runtime/bridge.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "runtime/ee_scheduler.h"

#include <sys/mman.h>
#include <sys/resource.h>
#include <algorithm>
#include <bit>
#include <csetjmp>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

namespace
{
    // Ordinary large numbers on the EE, NaN or infinity on x86. The game's data has some (--extreme).
    constexpr uint32_t kExtreme[] = {0x7FFFFFFF, 0xFFFFFFFF, 0x7F800000, 0xFF800000};
    bool g_extreme = false;

    constexpr uint32_t kGp = 0x0021D770;  // _gp in eva2.elf; func_0012A5F0 loads a constant through it
    constexpr uint32_t kStack = 0x01E00000, kStackSize = 0x10000, kBuffers = 0x01E10000, kSentinel = 0x01EFFFF0;
    constexpr uint32_t kInflate = 0x2C1000, kInflateSize = 0x2000;
    constexpr uint32_t kNativeReturn = 0x3FFF0100;      // in bridge.cpp
    constexpr uint32_t kRodata = 0x1F6300, kRodataEnd = 0x215780;
    constexpr uint32_t kAssert = 0x1051D0;      // (file, line)
    constexpr uint32_t kFatal = 0x134B58;       // hhdprint: (format, ...), with file and line in globals
    constexpr uint32_t kFatalFile = 0x21583C, kFatalLine = 0x215840;
    // Sony's SDK and kernel calls between the pure VU0 math and libc. A case ends at the first one.
    constexpr std::pair<uint32_t, uint32_t> kSystem[] = {{0x193000, 0x1988C8}, {0x199768, 0x1AF1A0}};
    constexpr size_t kScratchpadSize = 0x4000;

    constexpr uint32_t kOverlay = 0x01F00000;
    uint32_t g_overlayEnd = kOverlay;       // of the code of the overlay under test

    uint8_t *g_shared[2];   // guest RAM and scratchpad, allocated once
}

// PS2Memory allocates guest RAM and then the scratchpad with new uint8_t[].
void *operator new[](size_t size)
{
    if (size == PS2_RAM_SIZE && !g_shared[0]) return g_shared[0] = eva2_native::allocateGuestRam(size);
    if (size == kScratchpadSize && g_shared[0] && !g_shared[1]) return g_shared[1] = eva2_native::allocateScratchpad(size);
    if (void *p = std::malloc(size ? size : 1)) return p;
    throw std::bad_alloc();
}
void operator delete[](void *p) noexcept { if (p != g_shared[0] && p != g_shared[1]) std::free(p); }
void operator delete[](void *p, size_t) noexcept { operator delete[](p); }

namespace
{
    // Missing: the recompiled side called a function that the recompiler never found. Wild: native code
    // used a pointer outside guest memory, where the recompiled code wraps around. Both end the case.
    enum class End { Returned, Assert, System, Fault, Hang, Missing, Wild, Error };
    const char *const kEndNames[] = {"returned", "assert", "system", "fault", "hang", "missing", "wild", "error"};

    struct Result
    {
        End end = End::Error;
        uint64_t value = 0;                 // return value, assertion file and line, or system call
        uint64_t fault = 0;
        std::vector<std::pair<uint32_t, uint8_t>> changes;  // scratchpad at 0x70000000
        std::string text;
        std::vector<std::pair<uint32_t, uint32_t>> freeOwners;
        bool same(const Result &o) const { return end == o.end && value == o.value && changes == o.changes; }

        // The debug heap records its caller's address, which is in the module for native code.
        void normalizeCodeAddresses(const std::vector<uint8_t> &initial)
        {
            std::map<uint32_t, uint32_t> words;
            const auto original = [&](uint32_t a) {
                uint32_t v = 0;
                if (a < initial.size()) std::memcpy(&v, &initial[a], 4);
                return v;
            };
            for (const auto &[a, v] : changes)
            {
                auto &word = words.try_emplace(a & ~3u, original(a & ~3u)).first->second;
                word = (word & ~(0xFFu << a % 4 * 8)) | uint32_t{v} << a % 4 * 8;
            }
            const auto isCode = [](uint32_t v) {
                return (v >= 0x100008 && v < 0x1C4AC0 && !eva2_native::find(v)) || (v >= 0x40000000 && v < 0x42000000) ||
                       (v >= kOverlay && v < g_overlayEnd && !eva2_native::find(v)) ||
                       v == kSentinel || v == kNativeReturn;
            };
            std::erase_if(changes, [&](const auto &c) { return isCode(words[c.first & ~3u]); });

            // The module uses one of several copies of a constant string.
            const auto first = [&](uint32_t v) {
                if (v < kRodata || v >= kRodataEnd) return v;
                const auto text = initial.begin() + v;
                const auto end = std::find(text, initial.begin() + kRodataEnd, 0) + 1;
                return static_cast<uint32_t>(std::search(initial.begin() + kRodata, end, text, end) - initial.begin());
            };
            if (end == End::Returned && value < initial.size()) value = first(value);
            if (end == End::Assert) value = uint64_t{first(value >> 32)} << 32 | (value & 0xFFFFFFFF);
            for (const auto &[a, v] : words)
            {
                const uint32_t shared = first(v);
                if (shared == v) continue;
                std::erase_if(changes, [&](const auto &c) { return (c.first & ~3u) == a; });
                for (int i = 0; i < 4; ++i)
                    if (const auto b = static_cast<uint8_t>(shared >> 8 * i); b != static_cast<uint8_t>(original(a) >> 8 * i))
                        changes.emplace_back(a + i, b);
            }
            std::sort(changes.begin(), changes.end());
        }
    };

    struct Case
    {
        eva2_native::Function *function;
        std::vector<uint64_t> integers;
        std::vector<float> floats;
        Result expected;
        bool stable = true;
    };

    sigjmp_buf g_escape;
    volatile sig_atomic_t g_active = 0;
    uint64_t g_faultAddress = 0;
    std::pair<uint32_t, uint32_t> g_assertion;

    void onSignal(int sig, siginfo_t *info, void *context)
    {
        if (sig == SIGFPE && eva2_native::emulateArithmetic(context)) return;
        if (!g_active) { std::signal(sig, SIG_DFL); return; }
        g_active = 0;
        g_faultAddress = reinterpret_cast<uint64_t>(info->si_addr);
        siglongjmp(g_escape, sig);
    }

    // Reports an assertion and never returns. It ends the case.
    void onAssert(uint8_t *, R5900Context *ctx, PS2Runtime *, uint32_t)
    {
        g_assertion = {GPR_U32(ctx, 4), GPR_U32(ctx, 5)};
        g_active = 0;
        siglongjmp(g_escape, -1);
    }

    void onFatal(uint8_t *ram, R5900Context *, PS2Runtime *, uint32_t)
    {
        std::memcpy(&g_assertion.first, ram + kFatalFile, 4);
        std::memcpy(&g_assertion.second, ram + kFatalLine, 4);
        g_active = 0;
        siglongjmp(g_escape, -1);
    }

    void onSystem(uint8_t *, R5900Context *, PS2Runtime *, uint32_t address)
    {
        g_assertion = {0, address};
        g_active = 0;
        siglongjmp(g_escape, -2);
    }

    void onMissing(uint8_t *, R5900Context *ctx, PS2Runtime *)
    {
        g_assertion = {0, ctx->pc};
        g_active = 0;
        siglongjmp(g_escape, -3);
    }

    using Hook = void (*)(uint8_t *, R5900Context *, PS2Runtime *, uint32_t);

    // Generated code makes tail calls directly, without the function table. Hook the host function
    // itself: mov ecx, address; movabs rax, hook; jmp rax.
    void hookRecompiled(PS2Runtime &runtime, const std::map<uint32_t, Hook> &hooks)
    {
        constexpr size_t kLength = 17;
        std::map<uintptr_t, uint32_t> hosts;
        for (const auto &[address, hook] : hooks)
        {
            const auto host = reinterpret_cast<uintptr_t>(runtime.lookupFunction(address));
            if (!hosts.emplace(host, address).second) throw std::runtime_error("two hooked functions share host code: " + std::to_string(hosts[host]) + " " + std::to_string(address));
        }
        uintptr_t previous = 0;
        for (const auto &[host, address] : hosts)
        {
            if (host < previous + kLength) throw std::runtime_error("a hooked host function is too short");
            previous = host;
            uint8_t code[kLength] = {0xB9, 0, 0, 0, 0, 0x48, 0xB8};
            const Hook hook = hooks.at(address);
            std::memcpy(code + 1, &address, 4);
            std::memcpy(code + 7, &hook, 8);
            code[15] = 0xFF, code[16] = 0xE0;
            const uintptr_t first = host & ~uintptr_t{4095}, last = (host + kLength + 4095) & ~uintptr_t{4095};
            if (mprotect(reinterpret_cast<void *>(first), last - first, PROT_READ | PROT_WRITE | PROT_EXEC))
                throw std::runtime_error("cannot hook recompiled code");
            std::memcpy(reinterpret_cast<void *>(host), code, kLength);
        }
    }

    void setTimer(int milliseconds)
    {
        const itimerval t{{0, 0}, {milliseconds / 1000, milliseconds % 1000 * 1000}};
        setitimer(ITIMER_REAL, &t, nullptr);
    }

    bool isMapped(uint64_t guest)
    {
        return guest % 0x20000000 < PS2_RAM_SIZE && guest < 0x40000000;
    }

    class Harness
    {
    public:
        PS2Runtime runtime;
        uint32_t stack = kStack;
        bool archiveIds = false;
        std::vector<uint8_t> initial;
        std::vector<uint8_t> initialPad;
        uint8_t *ram = nullptr, *pad = nullptr;
        R5900Context context{};
        std::set<uint32_t> recompiled;

        void start(const std::string &path, const std::string &elf, const std::string &table)
        {
            std::ifstream in(path, std::ios::binary);
            initial.assign(std::istreambuf_iterator<char>(in), {});
            if (initial.size() != PS2_RAM_SIZE) throw std::runtime_error("wrong RAM size: " + path);
            if (!runtime.memory().initialize()) throw std::runtime_error("memory initialization failed");
            ram = runtime.memory().getRDRAM();
            pad = g_shared[1];
            if (ram != g_shared[0] || !pad) throw std::runtime_error("guest memory is not shared");
            // Records for pointer arguments: small integers, floats and pointers to each other.
            std::mt19937 rng(1);
            for (uint32_t a = kBuffers; !archiveIds && a < kBuffers + 0x8000; a += 4)
            {
                uint32_t v = rng();
                if (v % 8 < 5) v = (v >> 8) % 20;
                else if (v % 8 == 5 && g_extreme && (v >> 8) % 3 == 0) v = kExtreme[(v >> 12) % 4];
                else if (v % 8 == 5) { const float f = static_cast<int>(v >> 8) % 2000 / 8.0f - 100; std::memcpy(&v, &f, 4); }
                else v = kBuffers + ((v >> 8) % 28) * 0x400;
                std::memcpy(&initial[a], &v, 4);
            }
            std::memcpy(ram, initial.data(), initial.size());
            initialPad.assign(pad, pad + kScratchpadSize);
            runtime.setMissingFunctionPolicy(PS2Runtime::MissingFunctionPolicy::SkipCallDebug);
            runtime.eeScheduler().bindMainContextForSyscall(context, ram);
            eva2_native::load(runtime, ram, elf, table);
            for (const auto &f : eva2_native::functions())
                if (runtime.hasFunction(f.guest)) recompiled.insert(f.guest);
            std::map<uint32_t, Hook> hooks{{kAssert, &onAssert}, {kFatal, &onFatal}};
            for (const auto &f : eva2_native::functions())
            {
                if (recompiled.count(f.guest) == 0) runtime.replaceFunction(f.guest, &onMissing);
                else
                    for (const auto &[low, high] : kSystem)
                        if (f.guest >= low && f.guest < high) hooks[f.guest] = &onSystem;
            }
            hookRecompiled(runtime, hooks);
        }

        Result run(const Case &c)
        {
            Result r;
            context = R5900Context{};
            context.pc = c.function->guest;
            SET_GPR_U32(&context, 28, kGp);
            SET_GPR_U32(&context, 29, stack);
            SET_GPR_U32(&context, 31, kSentinel);
            size_t integers = 0, floats = 0;
            uint32_t slot = stack;         // integers and floats past the eighth
            for (const char *a = c.function->signature.c_str() + 2; *a; ++a)
            {
                const void *const value = *a == 'f' ? static_cast<const void *>(&c.floats[floats]) : &c.integers[integers];
                const size_t size = *a == 'f' ? 4 : 8, n = *a == 'f' ? floats++ : integers++;
                if (n >= 8) { std::memcpy(ram + slot, value, size); slot += 8; }
                else if (*a == 'f') context.f[12 + n] = c.floats[n];
                else SET_GPR_U64(&context, 4 + n, c.integers[n]);
            }

            const uint32_t mxcsr = _mm_getcsr();
            const int escaped = sigsetjmp(g_escape, 1);
            if (escaped == 0)
            {
                g_active = 1;
                setTimer(300);
                try
                {
                    unsigned steps = 0;
                    while (context.pc != kSentinel && context.pc && !runtime.isStopRequested() && ++steps < 50000000)
                    {
                        const uint32_t pc = context.pc;
                        if (!runtime.hasFunction(pc))       // a bad pointer, after yielding: skip the call
                        {
                            context.pc = GPR_U32(&context, 31);
                            continue;
                        }
                        const auto f = runtime.lookupFunction(pc);
                        f(ram, &context, &runtime);
                        // A host stub leaves the PC alone, but so does a loop that yields to the scheduler.
                        if (context.pc == pc && eva2_native::find(pc)) context.pc = GPR_U32(&context, 31);
                    }
                    r.end = context.pc == kSentinel ? End::Returned : End::Hang;
                }
                catch (const std::exception &e) { r.end = End::Error; r.text = e.what(); }
                g_active = 0;
                setTimer(0);
            }
            else
            {
                setTimer(0);
                _mm_setcsr(mxcsr);
                eva2_native::abandon();
                r.end = escaped == -1 ? End::Assert : escaped == -2 ? End::System : escaped == -3 ? End::Missing : escaped == SIGALRM ? End::Hang : End::Fault;
                r.fault = g_faultAddress - eva2_native::windowBase();
                if (r.end == End::Assert || r.end == End::System || r.end == End::Missing) r.value = uint64_t{g_assertion.first} << 32 | g_assertion.second;
                if (r.end == End::Fault) r.text = strsignal(escaped);
                // Misaligned vector access, reported without an address. LQ and SQ round down instead.
                if (escaped == SIGSEGV && g_faultAddress == 0) r.end = End::Wild;
                if (escaped == SIGSEGV && r.fault < uint64_t{1} << 32 && !isMapped(r.fault)) r.end = End::Wild;
            }
            if (r.end == End::Returned)
            {
                const char type = c.function->signature[0];
                if (type == 'f') { uint32_t bits; std::memcpy(&bits, &context.f[0], 4); r.value = bits; }
                else if (type == 'd' || type == 'l') r.value = GPR_U64(&context, 2);
                else if (type != 'v') r.value = GPR_U64(&context, 2);
            }
            if (archiveIds) recordFreeOwners(r);
            collect(r);
            r.normalizeCodeAddresses(initial);
            return r;
        }

        // A released HHMemBlock becomes an HHMemBlk. Its old owner slot
        // (+0x30) can still point into the caller's stack. Report these
        // addresses for diagnosis without removing them from comparison.
        void recordFreeOwners(Result &r) const
        {
            const auto word = [&](size_t offset) {
                uint32_t v = 0;
                if (offset <= initial.size() - sizeof(v)) std::memcpy(&v, ram + offset, sizeof(v));
                return v;
            };
            for (unsigned i = 0; i < 4; ++i)
            {
                const size_t heap = word(0x2A9268 + i * 4);
                if (!heap) continue;
                size_t prev = word(heap + 8);
                const size_t tail = word(heap + 12);
                if (prev != heap + 0x18 || tail >= initial.size()) continue;
                for (size_t p = word(prev); p > prev && p < tail; prev = p, p = word(p))
                {
                    if (word(p + 4) != prev || word(p) <= p || word(p) > tail || word(p + 8) < 64) break;
                    const uint32_t owner = word(p + 0x30);
                    if (owner >= stack - kStackSize && owner < stack)
                        r.freeOwners.emplace_back(p + 0x30, owner);
                }
            }
        }

        // Record and undo every change to guest memory.
        void collect(Result &r)
        {
            constexpr uint32_t page = 0x1000;
            for (uint32_t p = 0; p < PS2_RAM_SIZE; p += page)
            {
                if (std::memcmp(ram + p, &initial[p], page) == 0) continue;
                // The stack, and inflate's tables: they are scratch space and their padding is stack garbage.
                if ((p < stack - kStackSize || p >= stack) && (p < kInflate || p >= kInflate + kInflateSize))
                    for (uint32_t a = p; a < p + page; ++a)
                        if (ram[a] != initial[a]) r.changes.emplace_back(a, ram[a]);
                std::memcpy(ram + p, &initial[p], page);
            }
            for (uint32_t a = 0; a < kScratchpadSize; ++a)
                if (pad[a] != initialPad[a]) r.changes.emplace_back(0x70000000 + a, pad[a]);
            std::memcpy(pad, initialPad.data(), kScratchpadSize);
        }
    };

    int g_show = 12;        // changed bytes listed per function

    std::string describe(const Case &c, const Result &native, bool all = false)
    {
        std::ostringstream out;
        out << std::hex << "args";
        for (uint64_t v : c.integers) out << ' ' << static_cast<uint32_t>(v);
        for (float v : c.floats) out << ' ' << v;
        const auto one = [&](const char *who, const Result &r) {
            out << "; " << who << ' ' << kEndNames[static_cast<int>(r.end)] << ' ' << r.value;
            if (r.end == End::Fault) out << " at " << r.fault;
            if (!r.text.empty()) out << " (" << r.text << ')';
            out << ", " << std::dec << r.changes.size() << std::hex << " bytes";
        };
        one("recompiled", c.expected);
        one("native", native);
        // normalizeCodeAddresses sorts changes. Avoid copying two large
        // asset buffers into trees to print just the first few differences.
        const auto &a = c.expected.changes;
        const auto &b = native.changes;
        int shown = 0;
        for (const auto &[only, other, tag] : {std::tuple{&a, &b, "r"}, std::tuple{&b, &a, "n"}})
            for (const auto &x : *only)
            {
                if (shown >= g_show) break;
                if (all || !std::binary_search(other->begin(), other->end(), x))
                {
                    out << ' ' << tag << x.first << '=' << unsigned{x.second};
                    ++shown;
                }
            }
        for (const auto &[tag, result] : {std::pair{"ref", &c.expected}, std::pair{"native", &native}})
            for (const auto &[slot, owner] : result->freeOwners)
                out << ' ' << tag << "-free-owner[" << slot << "]=" << owner;
        std::string s = out.str();
        std::replace(s.begin(), s.end(), '\n', ' ');
        std::replace(s.begin(), s.end(), '\t', ' ');
        return s;
    }

#include "packet_cases.inc"

    // Exercise the successful lookup path with IDs in the snapshot's mounted
    // HHArchive tables. Layout and tag mask follow hhfile.c, func_00115100.
    std::vector<Case> archiveCases(eva2_native::Function &f, const std::vector<uint8_t> &ram, unsigned count)
    {
        const bool texture = f.name == "func_00130A98";
        const uint32_t tag = texture ? 0x10000000u : 0x11000000u;
        const auto word = [&](size_t offset) {
            uint32_t value;
            if (offset > ram.size() - sizeof(value)) throw std::runtime_error("invalid archive offset");
            std::memcpy(&value, ram.data() + offset, sizeof(value));
            return value;
        };
        std::set<uint32_t> seen;
        std::vector<Case> out;
        for (unsigned slot = 0; slot < 64 && out.size() < count; ++slot)
        {
            const size_t base = word(0x32F958 + 4 * slot);
            if (!base) continue;
            const unsigned entries = word(base + 4) >> 16;
            for (unsigned i = 0; i < entries && out.size() < count; ++i)
            {
                const uint32_t id = word(base + word(base + 8 + 4 * i) + 12);
                if ((id & 0x7F000000u) != tag || !seen.insert(id & 0xFFFFFFu).second) continue;
                Case c{&f, std::vector<uint64_t>(texture ? 2 : 1), {}, {}};
                c.integers[0] = id & 0xFFFFFFu;
                out.push_back(std::move(c));
            }
        }
        return out;
    }

    std::vector<Case> makeCases(eva2_native::Function &f, unsigned count)
    {
        static const int32_t values[] = {1, 0, 2, 3, 5, 7, 8, 12, 15, 16, 17, 31, 64, 100, 255, 999, 4096, -1, -2, -100};
        static const float reals[] = {0.0f, 1.0f, -1.0f, 0.5f, 3.14159f, 100.25f, 0.001f, -1234.5f, 60.0f};
        std::mt19937 rng(f.guest);
        std::vector<Case> out;
        const std::string args = f.signature.substr(2);
        for (unsigned n = 0; n < (args.empty() ? 1 : count); ++n)
        {
            Case c{&f, {}, {}, {}};
            unsigned position = 0;
            for (char a : args)
            {
                const uint32_t r = n == 0 ? position : rng();
                ++position;
                int64_t v = n < 8 && a != 'p' && args.size() == 1 ? values[n] : values[r % std::size(values)];
                if (a == 'f' && g_extreme && n % 3 == 2) { c.floats.push_back(std::bit_cast<float>(kExtreme[r % 4])); continue; }
                if (a == 'f') { c.floats.push_back(reals[r % std::size(reals)]); continue; }
                if (a == 'd') { const double d = reals[r % std::size(reals)]; std::memcpy(&v, &d, 8); }
                if (a == 'p') v = kBuffers + (r % 24) * 0x400;
                if (a == 'b') v = static_cast<int8_t>(v);
                if (a == 'B') v = static_cast<uint8_t>(v);
                if (a == 'H') v = static_cast<uint16_t>(v);
                // One large value at a time: the others must stay valid to get past the checks.
                if (a == 'i' && n % 4 == 3 && (args.size() == 1 || position - 1 == n / 4 % args.size())) v = static_cast<int32_t>(rng());
                c.integers.push_back(static_cast<uint64_t>(v));
            }
            out.push_back(std::move(c));
        }
        return out;
    }
}

int main(int argc, char **argv)
try
{
    std::map<std::string, std::string> option;
    for (int i = 1; i + 1 < argc; i += 2) option[argv[i]] = argv[i + 1];
    g_extreme = option.count("--extreme");
    const unsigned count = option.count("--cases") ? std::stoul(option["--cases"]) : 12;
    if (option.count("--show")) g_show = std::stoi(option["--show"]);
    unsigned shard = 0, shards = 1;
    if (option.count("--shard")) std::sscanf(option["--shard"].c_str(), "%u/%u", &shard, &shards);
    std::set<std::string> only;
    for (std::istringstream in(option["--functions"]); in;) { std::string s; if (std::getline(in, s, ',')) only.insert(s); }

    std::ofstream report(option.at("--report"), std::ios::app);
    static Harness h;
    h.archiveIds = option.count("--archive-ids");
    h.start(option.at("--ram"), option.at("--elf"), option.at("--table"));

    const bool packets = option.count("--packets");
    if (h.archiveIds || packets)
    {
        // malloc.c allocates up to 0x1E00000, including the default test stack.
        // Use a vacant region above the heap and below the live thread stacks.
        h.stack = 0x1ED0000;
        if (std::any_of(h.initial.begin() + h.stack - kStackSize, h.initial.begin() + h.stack,
                        [](uint8_t x) { return x != 0; }))
            throw std::runtime_error("fixture stack is occupied in this snapshot");
    }

    if (option.count("--call"))
    {
        // Read "address argument..." lines in hex, run the recompiled function and print $v0.
        std::ifstream calls(option["--call"]);
        for (std::string line; std::getline(calls, line);)
        {
            std::istringstream in(line);
            uint32_t address;
            in >> std::hex >> address;
            h.context = R5900Context{};
            h.context.pc = address;
            SET_GPR_U32(&h.context, 28, kGp);
            SET_GPR_U32(&h.context, 29, kStack);
            SET_GPR_U32(&h.context, 31, kSentinel);
            int reg = 4;
            for (uint64_t v; in >> v; ++reg)
            {
                SET_GPR_U64(&h.context, reg, v);
                if (reg == 4) { const uint32_t bits = static_cast<uint32_t>(v); std::memcpy(&h.context.f[12], &bits, 4); }
            }
            for (int steps = 0; h.context.pc != kSentinel && steps < 1000000; ++steps)
                h.runtime.lookupFunction(h.context.pc)(h.ram, &h.context, &h.runtime);
            uint32_t f0;
            std::memcpy(&f0, &h.context.f[0], 4);
            std::cout << std::hex << line << " = " << GPR_U64(&h.context, 2) << ' ' << f0 << '\n';
        }
        std::cout << std::flush;
        std::_Exit(0);
    }

    static char signalStack[65536];
    const stack_t alternate{signalStack, 0, sizeof(signalStack)};
    sigaltstack(&alternate, nullptr);
    struct sigaction action{};
    action.sa_sigaction = onSignal;
    action.sa_flags = SA_SIGINFO | SA_ONSTACK;
    for (int s : {SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGTRAP, SIGALRM}) sigaction(s, &action, nullptr);

    std::vector<eva2_native::Function *> natives, tested;
    for (auto &f : eva2_native::functions())
        if (f.native && f.guest != kAssert && f.guest != kFatal) natives.push_back(&f);
    tested = natives;
    if (option.count("--overlay"))
    {
        // Test the overlay's functions; those of the game run natively too.
        auto &functions = eva2_native::loadOverlay(h.runtime, option["--overlay"], option.at("--overlay-table"));
        if (eva2_native::activeOverlay() != &functions) throw std::runtime_error("this snapshot has another overlay in RAM");
        tested.clear();
        for (auto &f : functions)
        {
            g_overlayEnd = std::max(g_overlayEnd, f.guest + 0x1000);
            if (h.runtime.hasFunction(f.guest)) h.recompiled.insert(f.guest);
            if (f.native) tested.push_back(&f);
        }
        natives.insert(natives.end(), tested.begin(), tested.end());
    }
    std::vector<eva2_native::Function *> enabled = natives;
    if (option.count("--native"))
        std::erase_if(enabled, [&](auto *f) { return ("," + option["--native"] + ",").find("," + f->name + ",") == std::string::npos; });
    const auto test = [&](eva2_native::Function &f) {
        auto cases = packets ? packetCases(f, h) :
                     h.archiveIds ? archiveCases(f, h.initial, count) : makeCases(f, count);
        for (Case &c : cases)
        {
            c.expected = h.run(c);
            c.stable = c.expected.same(h.run(c));
        }
        eva2_native::enable(h.runtime, enabled, true);
        unsigned counts[8] = {}, equal = 0, unusable = 0;
        std::string first;
        Case *failed = nullptr;
        for (Case &c : cases)
        {
            ++counts[static_cast<int>(c.expected.end)];
            if (!c.stable || c.expected.end == End::Hang || c.expected.end == End::Missing) { ++unusable; continue; }
            const Result r = h.run(c);
            if (r.end == End::Wild) { ++unusable; continue; }
            if (c.expected.same(r)) { ++equal; if (option.count("--all")) std::cerr << f.name << ' ' << describe(c, r, true) << '\n'; }
            else if (first.empty() || option.count("--all"))
            {
                const auto detail = describe(c, r);
                if (first.empty()) { first = detail; failed = &c; }
                if (option.count("--all")) std::cerr << f.name << " differs " << detail << '\n';
            }
        }
        if (failed && option.count("--bisect"))
        {
            // Enable ever shorter lists until one more native function makes the difference.
            size_t good = 0, bad = natives.size();
            while (bad - good > 1)
            {
                const size_t middle = (good + bad) / 2;
                eva2_native::enable(h.runtime, natives, false);
                eva2_native::enable(h.runtime, {natives.begin(), natives.begin() + middle}, true);
                (failed->expected.same(h.run(*failed)) ? good : bad) = middle;
            }
            first = "because of " + natives[bad - 1]->name + "; " + first;
        }
        report << cases.size() << '\t' << equal << '\t' << unusable;
        for (unsigned n : counts) report << '\t' << n;
        report << '\t' << first;
    };
    unsigned position = 0;
    for (eva2_native::Function *f : tested)
    {
        if (h.archiveIds && f->name != "func_00130A98" && f->name != "hhObjectGetByID") continue;
        if (!f->bridgeable() || !h.recompiled.count(f->guest)) continue;
        if (only.empty() ? position++ % shards != shard : !only.count(f->name)) continue;
        report << std::hex << f->guest << std::dec << '\t' << f->name << '\t' << f->signature << '\t' << std::flush;
        // Each function gets a fresh copy of the host runtime. Guest memory is shared, so reset it.
        const pid_t child = fork();
        if (child == 0)
        {
            const rlimit cpu{20, 20};       // a bad pointer can corrupt the host heap
            setrlimit(RLIMIT_CPU, &cpu);
            test(*f);
            report << std::flush;
            std::_Exit(0);
        }
        int status = 0;
        waitpid(child, &status, 0);
        report.seekp(0, std::ios::end);
        if (status != 0) report << "0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\tworker status " << status;
        report << std::endl;
        std::memcpy(h.ram, h.initial.data(), PS2_RAM_SIZE);
        std::memcpy(h.pad, h.initialPad.data(), kScratchpadSize);
    }
    std::_Exit(0);      // skip runtime shutdown
}
catch (const std::exception &e) { std::cerr << e.what() << '\n'; return 1; }
