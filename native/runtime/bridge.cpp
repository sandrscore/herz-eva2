#include "bridge.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "runtime/ee_scheduler.h"

#include <algorithm>
#include <csignal>
#include <cstddef>
#include <cstring>
#include <fcntl.h>
#include <fstream>
#include <memory>
#include <elf.h>
#include <sstream>
#include <stdexcept>
#include <asm/prctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

namespace
{
    constexpr int kInterface = 2;       // also in tools/native_build.py
    constexpr uint32_t kPage = 0x1000;
    constexpr uint32_t kText = 0x100000;
    constexpr uint32_t kTextEnd = 0x1C5000;     // page end after the last function; only VU code follows there
    constexpr uint32_t kScratchpad = 0x70000000;
    constexpr uint32_t kModule = 0x40000000;    // MODULE_BASE in tools/native_build.py
    constexpr uint32_t kThunk = 0x3FFF0000;     // near guest code and the module
    constexpr uint32_t kReturn = kThunk + 0x100;    // native functions called by the bridge return here
    constexpr uint32_t kBaseSlot = kThunk + 0xF00;  // these two are read by module_lib.S
    constexpr uint32_t kCallSlot = kThunk + 0xF08;
    constexpr uint32_t kBudget = 0x3FFE0000;    // guest time left until a checkpoint, in units of 8 cycles
    constexpr uint32_t kRoundingSlots = kBudget + 0x10;     // MXCSR for native code, and truncating
    constexpr int32_t kBudgetUnits = 1024, kCyclesPerUnit = 8;
    constexpr uint32_t kCheckpoint = 4;         // the address native code "calls" when the budget runs out
    constexpr uint64_t kWindow = uint64_t{1} << 32;
    constexpr uint32_t kOverlay = 0x1F00000;
    constexpr size_t kOverlayKey = 64;          // leading bytes that identify an overlay
    constexpr uint32_t kStubSize = 16;          // in an overlay's module, on pages of their own
    constexpr uint32_t kResume = 0x1657EC;      // alignment padding in the function table's range
    constexpr unsigned kStackArgs = 8, kVariadicSlots = 32;
    constexpr uint32_t kVprintf = 0x1C0FA0, kVsprintf = 0x1C0FC8;   // their va_list needs converting

    struct Switch       // offsets are used in switch.S
    {
        uint64_t hostSp, guestSp, target, gpr[6];
        double xmm[8];
        uint64_t rax, reason;
    };
    static_assert(offsetof(Switch, xmm) == 72 && offsetof(Switch, rax) == 136 && offsetof(Switch, reason) == 144);
    enum : uint64_t { kReturned = 0, kCalled = 1 };

    // Saved above the stack arguments of every native call made by recompiled code. It stays on
    // the guest stack, so a suspended thread needs no host state.
    struct Frame
    {
        uint64_t s0;
        uint32_t ra, sp, function, pad[3];
    };
    static_assert(sizeof(Frame) == 32);

    int g_ramFd = -1, g_scratchpadFd = -1;
    uint64_t g_base = 0;        // host address of guest address 0, a multiple of 4 GB
    std::vector<eva2_native::Function> g_functions;
    std::vector<int32_t> g_index;                           // by (guest - kText) / 4
    std::vector<PS2Runtime::RecompiledFunction> g_original; // parallel to g_functions

    struct Overlay
    {
        uint8_t key[kOverlayKey];
        std::vector<eva2_native::Function> functions;
        std::vector<int32_t> index;                         // by (guest - kOverlay) / 4
        uint32_t firstStub = 0, stubBytes = 0;
    };
    std::vector<std::unique_ptr<Overlay>> g_overlays;
    std::vector<std::pair<uint32_t, PS2Runtime::RecompiledFunction>> g_overlayOriginal;     // sorted by address

    [[noreturn]] void fail(const std::string &what) { throw std::runtime_error("native module: " + what); }

    int sharedFile(const char *name, size_t size)
    {
        const int fd = memfd_create(name, MFD_CLOEXEC);
        if (fd < 0 || ftruncate(fd, size) != 0) fail("memfd failed");
        return fd;
    }

    // Reserve the guest's address space. Its alignment makes the low half of every host
    // address in the window a guest address, so stack pointers need no conversion.
    void reserveWindow()
    {
        void *const p = mmap(nullptr, 2 * kWindow, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        if (p == MAP_FAILED) fail("cannot reserve the guest window");
        g_base = (reinterpret_cast<uint64_t>(p) + kWindow - 1) & ~(kWindow - 1);
    }

    template <typename T> T *at(uint64_t guest)
    {
        return reinterpret_cast<T *>(g_base + static_cast<uint32_t>(guest));
    }

    Overlay *currentOverlay()
    {
        for (const auto &o : g_overlays)
            if (std::memcmp(at<void>(kOverlay), o->key, kOverlayKey) == 0) return o.get();
        return nullptr;
    }

    void *map(uint32_t address, size_t size, int prot, int flags, int fd, off_t offset)
    {
        void *const p = mmap(at<void>(address), size, prot, flags | MAP_FIXED, fd, offset);
        if (p == MAP_FAILED) fail("cannot map guest memory");
        return p;
    }

    // Native code addresses the window through %gs, which is free in 64-bit Linux processes.
    void bindThread()
    {
        static thread_local bool bound = false;
        if (bound) return;
        if (syscall(SYS_arch_prctl, ARCH_SET_GS, g_base) != 0) fail("cannot set the guest window base");
        // Native code runs on the guest stack, so signals need their own. The rounding modes are this
        // thread's: the loader may run on another one.
        stack_t current{};
        if (sigaltstack(nullptr, &current) == 0 && (current.ss_flags & SS_DISABLE))
        {
            constexpr size_t kSignalStack = 256 * 1024;
            void *const p = mmap(nullptr, kSignalStack, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            const stack_t own{p, 0, kSignalStack};
            if (p == MAP_FAILED || sigaltstack(&own, nullptr) != 0) fail("signal stack");
        }
        const uint32_t nearest = eva2_native::nativeMxcsr(_mm_getcsr());
        const uint32_t rounding[] = {nearest, nearest | _MM_ROUND_TOWARD_ZERO};
        std::memcpy(at<void>(kRoundingSlots), rounding, sizeof(rounding));
        *at<int32_t>(kBudget) = kBudgetUnits;
        bound = true;
    }

    // Guest cycles that native code used since the last call.
    uint32_t spentCycles()
    {
        int32_t &budget = *at<int32_t>(kBudget);
        const int32_t spent = kBudgetUnits - budget;
        budget = kBudgetUnits;
        return static_cast<uint32_t>(std::max(spent, 0)) * kCyclesPerUnit;
    }

    void setGpr(R5900Context *ctx, int reg, uint64_t value) { SET_GPR_U64(ctx, reg, value); }

    // EE registers hold 32-bit values sign-extended. x86 leaves the upper half undefined.
    uint64_t toGuest(char type, uint64_t value)
    {
        switch (type)
        {
        case 'b': return static_cast<int64_t>(static_cast<int8_t>(value));
        case 'B': return static_cast<uint8_t>(value);
        case 'h': return static_cast<int64_t>(static_cast<int16_t>(value));
        case 'H': return static_cast<uint16_t>(value);
        case 'l': return value;
        default: return static_cast<int64_t>(static_cast<int32_t>(value));
        }
    }

    const char *arguments(const eva2_native::Function &f)
    {
        const size_t colon = f.signature.find(':');
        return colon == std::string::npos ? nullptr : f.signature.c_str() + colon + 1;
    }

    // Guest arguments: integers in $a0-$a3 and $t0-$t3, floats in $f12-$f19 (the unit is single
    // precision), the rest in 8-byte stack slots in order.
    struct GuestArguments
    {
        const R5900Context *ctx;
        unsigned integers = 0, floats = 0, slots = 0;

        uint64_t stack() { return *at<uint64_t>(GPR_U32(ctx, 29) + 8 * slots++); }
        uint64_t integer()
        {
            if (integers == 8) return stack();
            const int reg = 4 + integers++;
            return GPR_U64(ctx, reg);       // the macro evaluates its argument twice
        }
        uint64_t real()
        {
            if (floats == 8) return static_cast<uint32_t>(stack());
            uint32_t bits;
            std::memcpy(&bits, &ctx->f[12 + floats++], 4);
            return bits;
        }
    };

    void run(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, Switch &s, void (*enter)(Switch *));
}

extern "C"
{
    void *eva2_current_switch = nullptr;
    void eva2_switch_enter(Switch *);
    void eva2_switch_resume(Switch *);
    void eva2_native_return();
    void eva2_guest_call();
    void eva2_guest_call_r11();
}

namespace
{
    // Argument types a printf format consumes, one letter each.
    std::string formatArguments(const char *format)
    {
        std::string types;
        for (const char *p = format; *p; ++p)
        {
            if (*p != '%') continue;
            int longs = 0;
            for (++p; *p && std::strchr("-+ #0123456789.*hlLqjzt", *p); ++p)
            {
                if (*p == '*') types += 'i';
                longs += *p == 'l' ? 1 : *p == 'q' || *p == 'L' ? 2 : 0;
            }
            if (!*p) break;
            if (std::strchr("eEfgG", *p)) types += 'd';
            else if (std::strchr("diouxX", *p)) types += longs ? 'l' : 'i';     // EE long is 64-bit
            else if (*p != '%') types += 'i';
        }
        return types;
    }

    // x32 va_list
    struct HostVaList { uint32_t gp, fp, overflow, saved; };

    // Convert to the EE form, a pointer to 8-byte slots.
    void convertVaList(uint64_t *slots, size_t capacity, uint32_t list, const std::string &types)
    {
        HostVaList v = *at<HostVaList>(list);
        if (types.size() > capacity) fail("too many formatted arguments");
        for (char type : types)
        {
            uint64_t value;
            uint32_t &offset = type == 'd' ? v.fp : v.gp;
            if (offset < (type == 'd' ? 176u : 48u))
            {
                value = *at<uint64_t>(v.saved + offset);
                offset += type == 'd' ? 16 : 8;
            }
            else
            {
                value = *at<uint64_t>(v.overflow);
                v.overflow += 8;
            }
            *slots++ = type == 'd' ? value : toGuest(type, value);
        }
    }

    // Recompiled code called a function whose native version is enabled.
    void nativeEntry(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        eva2_native::Function *const f = eva2_native::find(ctx->pc);
        if (!f || !f->native) fail("entry at an unknown address");
        ++f->calls;
        const uint32_t sp = GPR_U32(ctx, 29);
        const uint32_t frame = (sp & ~15u) - sizeof(Frame);
        uint32_t top = frame - 8 * kStackArgs;

        Switch s{};
        unsigned integers = 0, floats = 0, used = 0;
        GuestArguments guest{ctx};
        for (const char *a = arguments(*f); *a; ++a)
        {
            const uint64_t value = *a == 'f' ? guest.real() : guest.integer();
            const bool real = *a == 'f' || *a == 'd';
            if (real && floats < 8) std::memcpy(&s.xmm[floats++], &value, 8);
            else if (!real && integers < 6) s.gpr[integers++] = value;
            else if (used == kStackArgs) fail("too many stack arguments: " + f->name);
            else *at<uint64_t>(top + 8 * used++) = value;
        }
        *at<Frame>(frame) = {GPR_U64(ctx, 16), GPR_U32(ctx, 31), sp, f->guest, {}};
        top -= 8;
        *at<uint64_t>(top) = g_base + kReturn;
        s.guestSp = g_base + top;
        s.target = g_base + f->native;
        run(rdram, ctx, runtime, s, &eva2_switch_enter);
    }

    // Every overlay function's entry in the runtime's table: which overlay is in RAM decides.
    void overlayEntry(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const eva2_native::Function *const f = eva2_native::find(ctx->pc);
        if (f && f->enabled && f->bridgeable()) return nativeEntry(rdram, ctx, runtime);
        const auto original = std::lower_bound(g_overlayOriginal.begin(), g_overlayOriginal.end(), ctx->pc,
                                               [](const auto &o, uint32_t pc) { return o.first < pc; });
        original->second(rdram, ctx, runtime);
    }

    void loadResult(const R5900Context *ctx, Switch &s)
    {
        const uint32_t called = static_cast<uint32_t>(*at<uint64_t>(s.guestSp));   // pushed by eva2_guest_call
        const eva2_native::Function *const f = eva2_native::find(called);
        s.rax = GPR_U64(ctx, 2);
        s.xmm[0] = 0;
        if (f && f->signature[0] == 'd') std::memcpy(&s.xmm[0], &s.rax, 8);
        else std::memcpy(&s.xmm[0], &ctx->f[0], 4);
    }

    // A recompiled function called by native code returned here through the scheduler.
    void nativeResume(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        Switch s{};
        s.guestSp = g_base + GPR_U32(ctx, 16);
        loadResult(ctx, s);
        run(rdram, ctx, runtime, s, &eva2_switch_resume);
    }

    void run(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, Switch &s, void (*enter)(Switch *))
    {
        bindThread();
        for (;;)
        {
            void *const outer = eva2_current_switch;
            eva2_current_switch = &s;
            const uint32_t mxcsr = _mm_getcsr();
            _mm_setcsr(eva2_native::nativeMxcsr(mxcsr));
            enter(&s);
            _mm_setcsr(mxcsr);
            eva2_current_switch = outer;

            const uint32_t target = s.reason == kCalled ? static_cast<uint32_t>(s.target) : 0;
            if (target == kCheckpoint)
            {
                if (runtime->eeCheckpointDue(spentCycles()))
                {
                    SET_GPR_U32(ctx, 16, static_cast<uint32_t>(s.guestSp));
                    SET_GPR_U32(ctx, 29, static_cast<uint32_t>(s.guestSp) & ~15u);
                    SET_GPR_U32(ctx, 31, kResume);
                    ctx->pc = kResume;
                    return;
                }
                enter = &eva2_switch_resume;
                continue;
            }
            // Only charged here. The next checkpoint, in the caller or the dispatcher, acts on it.
            EeScheduler &scheduler = runtime->eeScheduler();
            if (const uint32_t cycles = spentCycles(); cycles != 0 && !scheduler.unchargedWork())
                scheduler.accountCycles(cycles);

            if (s.reason == kReturned)
            {
                const Frame frame = *at<Frame>(s.guestSp + 8 * kStackArgs);
                const eva2_native::Function *const f = eva2_native::find(frame.function);
                const char type = f->signature[0];
                if (type == 'f') std::memcpy(&ctx->f[0], &s.xmm[0], 4);
                else if (type == 'd')
                {
                    uint64_t bits;
                    std::memcpy(&bits, &s.xmm[0], 8);
                    setGpr(ctx, 2, bits);
                }
                else if (type != 'v') setGpr(ctx, 2, toGuest(type, s.rax));
                setGpr(ctx, 16, frame.s0);
                SET_GPR_U32(ctx, 29, frame.sp);
                ctx->pc = frame.ra;
                return;
            }

            const eva2_native::Function *const f = eva2_native::find(target);   // null without a table entry
            // Without a prototype pass every register and eight stack words: func_00191D20 has nine
            // arguments. '?' is a va_list, or a structure in one register.
            const char *args = f && arguments(*f) ? arguments(*f) : "iiiiiiiiffffffffiiiiiiii";
            std::string formatted;
            if (const char *const variadic = std::strchr(args, '.'))
            {
                formatted.assign(args, variadic);
                formatted += formatArguments(at<char>(s.gpr[variadic - args - 1]));
                args = formatted.c_str();
            }
            const uint64_t *stack = at<uint64_t>(s.guestSp + 8 * 8);    // seven saved registers, return address
            uint64_t extra[kVariadicSlots];
            unsigned integers = 0, floats = 0, guestIntegers = 0, guestFloats = 0, guestSlots = 0;
            for (const char *a = args; *a; ++a)
            {
                uint64_t value;
                if (*a != 'f' && *a != 'd') value = toGuest(*a, integers < 6 ? s.gpr[integers++] : *stack++);
                else if (floats < 8) std::memcpy(&value, &s.xmm[floats++], 8);
                else value = *stack++;
                if (*a == 'f' && guestFloats < 8) std::memcpy(&ctx->f[12 + guestFloats++], &value, 4);
                else if (*a != 'f' && guestIntegers < 8) setGpr(ctx, 4 + guestIntegers++, value);
                else if (guestSlots < kVariadicSlots) extra[guestSlots++] = value;
                else fail("too many arguments: " + (f ? f->name : "overlay code"));
            }
            // $s0 survives the call and finds the native frame again.
            SET_GPR_U32(ctx, 16, static_cast<uint32_t>(s.guestSp));
            uint32_t sp = static_cast<uint32_t>(s.guestSp) & ~15u;
            if (guestSlots > 0)
            {
                sp -= 8 * kVariadicSlots;
                std::memcpy(at<uint64_t>(sp), extra, 8 * guestSlots);
            }
            if (target == kVsprintf || target == kVprintf)
            {
                const int format = target == kVsprintf ? 1 : 0;
                sp -= 8 * kVariadicSlots;
                convertVaList(at<uint64_t>(sp), kVariadicSlots, static_cast<uint32_t>(s.gpr[format + 1]),
                              formatArguments(at<char>(s.gpr[format])));
                setGpr(ctx, 4 + format + 1, sp);
            }
            SET_GPR_U32(ctx, 29, sp);
            SET_GPR_U32(ctx, 31, kResume);
            if (!runtime->dispatchGuestBranch(rdram, ctx, target, kResume - 8, kResume,
                                              PS2Runtime::GuestBranchKind::DirectCall, "native"))
                return;         // the scheduler continues at ctx->pc and comes back through kResume
            s.guestSp = g_base + GPR_U32(ctx, 16);
            loadResult(ctx, s);
            enter = &eva2_switch_resume;
        }
    }

    void writeStub(const eva2_native::Function &f)
    {
        const bool native = f.enabled;
        const uint32_t from = f.stub ? f.stub : f.guest;
        const int64_t distance = int64_t{native ? f.native : kThunk} - (int64_t{from} + 5);
        const int32_t rel = static_cast<int32_t>(distance);
        uint8_t *const p = at<uint8_t>(from);
        if (f.stub && !native)
        {
            // mov r11d, guest; jmp gs:[kCallSlot]. The stub's address does not tell the function's.
            const uint8_t code[] = {0x41, 0xBB, 0, 0, 0, 0, 0x65, 0xFF, 0x24, 0x25, 0, 0, 0, 0};
            static_assert(sizeof(code) <= kStubSize);
            std::memcpy(p, code, sizeof(code));
            std::memcpy(p + 2, &f.guest, 4);
            std::memcpy(p + 10, &kCallSlot, 4);
            return;
        }
        p[0] = native ? 0xE9 : 0xE8;
        std::memcpy(p + 1, &rel, 4);
    }

    void mapModule(const std::string &path)
    {
        std::ifstream in(path, std::ios::binary);
        const std::vector<char> file{std::istreambuf_iterator<char>(in), {}};
        if (file.size() < sizeof(Elf32_Ehdr)) fail("cannot read " + path);
        Elf32_Ehdr header;
        std::memcpy(&header, file.data(), sizeof(header));
        if (std::memcmp(header.e_ident, ELFMAG, SELFMAG) != 0 || header.e_ident[EI_CLASS] != ELFCLASS32 ||
            header.e_machine != EM_X86_64) fail(path + " is not an x32 module");
        for (unsigned i = 0; i < header.e_phnum; ++i)
        {
            Elf32_Phdr segment;
            if (header.e_phoff + (i + 1) * sizeof(segment) > file.size()) fail("truncated module");
            std::memcpy(&segment, file.data() + header.e_phoff + i * sizeof(segment), sizeof(segment));
            if (segment.p_type != PT_LOAD || segment.p_memsz == 0) continue;
            if (segment.p_offset + uint64_t{segment.p_filesz} > file.size()) fail("truncated module");
            const uint32_t start = segment.p_vaddr & ~(kPage - 1);
            const size_t size = (segment.p_vaddr + segment.p_memsz - start + kPage - 1) & ~size_t{kPage - 1};
            void *const p = map(start, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            std::memcpy(at<char>(segment.p_vaddr), file.data() + segment.p_offset, segment.p_filesz);
            const int prot = PROT_READ | (segment.p_flags & PF_X ? PROT_EXEC : 0) |
                             (segment.p_flags & PF_W ? PROT_WRITE : 0);
            if (mprotect(p, size, prot) != 0) fail("mprotect");
        }
    }
}

namespace eva2_native
{
    bool Function::bridgeable() const
    {
        return native != 0 && arguments(*this) && !std::strpbrk(signature.c_str(), ".?");
    }

    uint8_t *allocateGuestRam(size_t size)
    {
        g_ramFd = sharedFile("eva2-ram", size);
        void *const p = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, g_ramFd, 0);
        if (p == MAP_FAILED) fail("guest RAM");
        reserveWindow();
        // Recompiled code finds RAM at every address modulo its size, apart from hardware, and the
        // game relies on it: hhobjmot keeps a structure at 0x70004000, just past the scratchpad.
        for (uint32_t alias = 0; alias < 0xC0000000; alias += size)
        {
            const uint32_t physical = alias >= 0x80000000 ? alias & 0x1FFFFFFF : alias;
            const bool hardware = (physical >= 0x10000000 && physical < 0x14000000) || physical == 0x1E000000;   // I/O, BIOS
            if (!hardware && (alias & ~0x1FFFFFFu) != (kModule & ~0x1FFFFFFu))
                map(alias, size, PROT_READ | PROT_WRITE, MAP_SHARED, g_ramFd, 0);
        }
        return static_cast<uint8_t *>(p);
    }

    uint8_t *allocateScratchpad(size_t size)
    {
        g_scratchpadFd = sharedFile("eva2-scratchpad", size);
        void *const p = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, g_scratchpadFd, 0);
        if (p == MAP_FAILED) fail("scratchpad");
        map(kScratchpad, size, PROT_READ | PROT_WRITE, MAP_SHARED, g_scratchpadFd, 0);
        return static_cast<uint8_t *>(p);
    }

    void load(PS2Runtime &runtime, const uint8_t *rdram, const std::string &elf, const std::string &table)
    {
        if (g_ramFd < 0) fail("guest RAM is not shared");
        mapModule(elf);

        map(kThunk, kPage, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        map(kBudget, kPage, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        const auto jump = [](uint32_t from, void (*to)()) {
            const uint8_t code[] = {0xFF, 0x25, 0, 0, 0, 0};    // jmp [rip+0]
            std::memcpy(at<void>(from), code, sizeof(code));
            std::memcpy(at<uint8_t>(from) + sizeof(code), &to, sizeof(to));
        };
        jump(kThunk, &eva2_guest_call);
        jump(kReturn, &eva2_native_return);
        void (*const indirect)() = &eva2_guest_call_r11;
        std::memcpy(at<void>(kCallSlot), &indirect, sizeof(indirect));
        std::memcpy(at<void>(kBaseSlot), &g_base, sizeof(g_base));

        if (mprotect(at<void>(kThunk), kPage, PROT_READ | PROT_EXEC) != 0) fail("mprotect");

        std::ifstream in(table);
        if (std::string first; !std::getline(in, first) || first != "# interface " + std::to_string(kInterface))
            fail(table + " is missing or from another version: run tools/native_build.py");
        g_index.assign((kTextEnd - kText) / 4, -1);
        for (std::string line; std::getline(in, line);)
        {
            std::istringstream fields(line);
            Function f;
            fields >> std::hex >> f.guest >> f.native >> f.signature >> f.name;
            if (!fields || f.guest < kText || f.guest >= kTextEnd || f.guest % 4) fail("bad line in " + table);
            g_index[(f.guest - kText) / 4] = static_cast<int32_t>(g_functions.size());
            g_original.push_back(runtime.hasFunction(f.guest) ? runtime.lookupFunction(f.guest) : nullptr);
            g_functions.push_back(std::move(f));
        }
        if (g_functions.empty()) fail("cannot read " + table);

        void *const text = map(kText, kTextEnd - kText, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        std::memcpy(text, rdram + kText, kTextEnd - kText);
        for (const Function &f : g_functions) writeStub(f);
        if (mprotect(text, kTextEnd - kText, PROT_READ | PROT_EXEC) != 0) fail("mprotect");
        if (runtime.hasFunction(kResume) || !runtime.replaceFunction(kResume, &nativeResume)) fail("resume address");
    }

    std::vector<Function> &loadOverlay(PS2Runtime &runtime, const std::string &elf, const std::string &table)
    {
        if (g_functions.empty()) fail("load the game module first");
        mapModule(elf);
        auto overlay = std::make_unique<Overlay>();
        std::ifstream in(table);
        std::string first, key;
        const std::string expected = "# interface " + std::to_string(kInterface) + " ";
        if (!std::getline(in, first) || first.compare(0, expected.size(), expected) != 0 ||
            (key = first.substr(expected.size())).size() != 2 * kOverlayKey)
            fail(table + " is missing or from another version: run tools/native_build.py");
        for (size_t i = 0; i < kOverlayKey; ++i)
            overlay->key[i] = static_cast<uint8_t>(std::stoul(key.substr(2 * i, 2), nullptr, 16));
        for (std::string line; std::getline(in, line);)
        {
            std::istringstream fields(line);
            Function f;
            fields >> std::hex >> f.guest >> f.native >> f.signature >> f.name >> f.stub;
            if (!fields || f.guest < kOverlay || f.guest >= PS2_RAM_SIZE || f.guest % 4 || !f.stub) fail("bad line in " + table);
            const size_t slot = (f.guest - kOverlay) / 4;
            if (slot >= overlay->index.size()) overlay->index.resize(slot + 1, -1);
            overlay->index[slot] = static_cast<int32_t>(overlay->functions.size());
            overlay->functions.push_back(std::move(f));
        }
        if (overlay->functions.empty()) fail("cannot read " + table);
        const auto [low, high] = std::minmax_element(overlay->functions.begin(), overlay->functions.end(),
                                                     [](const Function &a, const Function &b) { return a.stub < b.stub; });
        overlay->firstStub = low->stub;
        overlay->stubBytes = high->stub + kStubSize - low->stub;
        if (overlay->firstStub % kPage) fail("misplaced stubs in " + elf);
        for (const auto &o : g_overlays)
            if (std::memcmp(o->key, overlay->key, kOverlayKey) == 0) fail("overlay loaded twice: " + elf);

        if (mprotect(at<void>(overlay->firstStub), overlay->stubBytes, PROT_READ | PROT_WRITE) != 0) fail("mprotect");
        for (const Function &f : overlay->functions) writeStub(f);
        if (mprotect(at<void>(overlay->firstStub), overlay->stubBytes, PROT_READ | PROT_EXEC) != 0) fail("mprotect");
        for (const Function &f : overlay->functions)
        {
            const auto place = std::lower_bound(g_overlayOriginal.begin(), g_overlayOriginal.end(), f.guest,
                                                [](const auto &o, uint32_t guest) { return o.first < guest; });
            if (!runtime.hasFunction(f.guest) || (place != g_overlayOriginal.end() && place->first == f.guest)) continue;
            g_overlayOriginal.emplace(place, f.guest, runtime.lookupFunction(f.guest));
            runtime.replaceFunction(f.guest, &overlayEntry);
        }
        g_overlays.push_back(std::move(overlay));
        return g_overlays.back()->functions;
    }

    std::vector<Function> &functions() { return g_functions; }

    std::vector<Function> *activeOverlay()
    {
        Overlay *const o = currentOverlay();
        return o ? &o->functions : nullptr;
    }

    Function *find(uint32_t guest)
    {
        if (guest >= kOverlay && guest < PS2_RAM_SIZE && !g_overlays.empty())
        {
            Overlay *const o = currentOverlay();
            const uint32_t at = (guest - kOverlay) / 4;
            return o && guest % 4 == 0 && at < o->index.size() && o->index[at] >= 0 ? &o->functions[o->index[at]] : nullptr;
        }
        const uint32_t slot = (guest - kText) / 4;
        if (slot >= g_index.size() || guest % 4 || g_index[slot] < 0) return nullptr;
        return &g_functions[g_index[slot]];
    }

    void enable(PS2Runtime &runtime, const std::vector<Function *> &list, bool native)
    {
        const auto protect = [](int access) {
            if (mprotect(at<void>(kText), kTextEnd - kText, PROT_READ | access) != 0) fail("mprotect");
            for (const auto &o : g_overlays)
                if (mprotect(at<void>(o->firstStub), o->stubBytes, PROT_READ | access) != 0) fail("mprotect");
        };
        protect(PROT_WRITE);
        for (Function *f : list)
        {
            if (native && !f->native) fail(f->name + " has no native version");
            if (f->enabled == native) continue;
            f->enabled = native;
            writeStub(*f);
            // Variadic and by-value functions are native only for native callers.
            if (f->bridgeable() && !f->stub)
                runtime.replaceFunction(f->guest, native ? &nativeEntry : g_original[f - g_functions.data()]);
        }
        protect(PROT_EXEC);
    }

    uint64_t windowBase() { return g_base; }

    void abandon() { eva2_current_switch = nullptr; }
}
