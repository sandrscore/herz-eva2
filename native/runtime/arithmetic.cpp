// EE results for arithmetic where x86 differs. Native code runs with the invalid-operation and
// overflow exceptions unmasked, so ordinary results cost nothing and these cases trap:
// the EE has no infinities or NaNs, saturates, and does not trap on integer division by zero.
#include "bridge.h"
#include <bit>
#include <climits>
#include <cmath>
#include <cstring>
#include <ucontext.h>
#include <xmmintrin.h>

namespace
{
    constexpr int kRegisters[16] = {REG_RAX, REG_RCX, REG_RDX, REG_RBX, REG_RSP, REG_RBP, REG_RSI, REG_RDI,
                                    REG_R8, REG_R9, REG_R10, REG_R11, REG_R12, REG_R13, REG_R14, REG_R15};
    constexpr uint32_t kMasks = 0x1F80, kStatus = 0x3F;

    struct Instruction
    {
        uint8_t prefix = 0, opcode = 0;     // prefix: 0xF3 or 0xF2 for scalar floats
        bool sse = false, wide = false;
        unsigned reg = 0;
        int rm = -1;                        // register operand, or -1 for memory
        uint64_t address = 0;
        unsigned length = 0;
    };

    Instruction decode(const mcontext_t &m)
    {
        const auto *const start = reinterpret_cast<const uint8_t *>(m.gregs[REG_RIP]);
        const uint8_t *p = start;
        Instruction i;
        bool window = false, narrow = false;
        for (;; ++p)
        {
            if (*p == 0x65) window = true;
            else if (*p == 0x67) narrow = true;
            else if (*p == 0xF2 || *p == 0xF3) i.prefix = *p;
            else if (*p != 0x66) break;
        }
        const uint8_t rex = (*p & 0xF0) == 0x40 ? *p++ : 0;
        i.wide = rex & 8;
        if (*p == 0x0F) { i.sse = true; ++p; }
        i.opcode = *p++;
        const uint8_t modrm = *p++;
        const unsigned mod = modrm >> 6;
        unsigned base = modrm & 7;
        i.reg = (modrm >> 3 & 7) | (rex & 4 ? 8 : 0);
        if (mod == 3) i.rm = base | (rex & 1 ? 8 : 0);
        else
        {
            uint64_t address = 0;
            bool hasBase = true, ripRelative = false;
            if (base == 4)
            {
                const uint8_t sib = *p++;
                const unsigned index = (sib >> 3 & 7) | (rex & 2 ? 8 : 0);
                if (index != 4) address = static_cast<uint64_t>(m.gregs[kRegisters[index]]) << (sib >> 6);
                base = sib & 7;
                if (base == 5 && mod == 0) hasBase = false;
            }
            else if (base == 5 && mod == 0) { hasBase = false; ripRelative = true; }
            if (hasBase) address += m.gregs[kRegisters[base | (rex & 1 ? 8 : 0)]];
            int32_t offset = 0;
            if (mod == 1) offset = static_cast<int8_t>(*p++);
            else if (mod == 2 || !hasBase) { std::memcpy(&offset, p, 4); p += 4; }
            address += offset;
            if (ripRelative) address += reinterpret_cast<uint64_t>(p);
            if (narrow) address = static_cast<uint32_t>(address);
            i.address = window ? eva2_native::windowBase() + address : address;
        }
        i.length = p - start;
        return i;
    }

    float clamp(float value)
    {
        const uint32_t bits = std::bit_cast<uint32_t>(value);
        return (bits & 0x7F800000) == 0x7F800000 ? std::bit_cast<float>((bits & 0x80000000) | 0x7F7FFFFF) : value;
    }

    // PS2Recomp's results, so that both versions of a function agree: see Ps2FpuExceptionalBinary
    // and the DIV.S case of its code generator.
    float binary(uint8_t opcode, float a, float b)
    {
        switch (opcode)
        {
        case 0x58: return clamp(clamp(a) + clamp(b));
        case 0x59: return clamp(clamp(a) * clamp(b));
        case 0x5C: return clamp(clamp(a) - clamp(b));
        default:
            if (b != 0) return a / b;
            return std::bit_cast<float>(((std::bit_cast<uint32_t>(a) ^ std::bit_cast<uint32_t>(b)) & 0x80000000) | 0x7F800000);
        }
    }

    int32_t orderKey(float value)
    {
        const uint32_t bits = std::bit_cast<uint32_t>(value);
        const auto magnitude = static_cast<int32_t>(bits & 0x7FFFFFFF);
        return bits & 0x80000000 ? -magnitude : magnitude;
    }

    template <typename Signed, typename Unsigned>
    void divide(greg_t *registers, bool isSigned)
    {
        const auto dividend = static_cast<Signed>(registers[REG_RAX]);
        // The other trap is the most negative number divided by -1. Zero is far more likely for it too.
        const Signed quotient = isSigned && dividend < 0 ? 1 : -1;
        registers[REG_RAX] = static_cast<Unsigned>(quotient);
        registers[REG_RDX] = static_cast<Unsigned>(dividend);
    }
}

namespace eva2_native
{
    uint32_t nativeMxcsr(uint32_t host)
    {
        return host & ~(_MM_MASK_INVALID | _MM_MASK_OVERFLOW | kStatus);
    }

    bool emulateArithmetic(void *context)
    {
        auto &m = static_cast<ucontext_t *>(context)->uc_mcontext;
        const uint64_t guestRip = m.gregs[REG_RIP] - windowBase();
        if (guestRip >> 32) return false;       // not native game code
        const Instruction i = decode(m);

        if (!i.sse)
        {
            if ((i.opcode != 0xF7) || (i.reg & 7) < 6) return false;
            const bool isSigned = (i.reg & 7) == 7;
            if (i.wide) divide<int64_t, uint64_t>(m.gregs, isSigned);
            else divide<int32_t, uint32_t>(m.gregs, isSigned);
            m.gregs[REG_RIP] += i.length;
            return true;
        }

        const uint32_t saved = _mm_getcsr();
        _mm_setcsr((m.fpregs->mxcsr | kMasks) & ~kStatus);
        auto *const xmm = m.fpregs->_xmm;
        const auto load = [&](int n) { return std::bit_cast<float>(xmm[n].element[0]); };
        float operand = 0;
        if (i.rm >= 0) operand = load(i.rm);
        else if (i.prefix == 0xF3 || i.opcode == 0x2E) std::memcpy(&operand, reinterpret_cast<void *>(i.address), 4);

        bool done = true;
        if (i.prefix == 0xF3 && (i.opcode == 0x58 || i.opcode == 0x59 || i.opcode == 0x5C || i.opcode == 0x5E))
            xmm[i.reg].element[0] = std::bit_cast<uint32_t>(binary(i.opcode, load(i.reg), operand));
        else if (i.prefix == 0xF3 && i.opcode == 0x51)
            xmm[i.reg].element[0] = std::bit_cast<uint32_t>(sqrtf(operand));
        else if (i.prefix == 0xF3 && i.opcode == 0x2C && !i.wide)
            m.gregs[kRegisters[i.reg]] = static_cast<uint32_t>(std::signbit(operand) ? INT_MIN : INT_MAX);
        else if (i.prefix == 0xF2 && i.opcode == 0x2C && !i.wide)
        {
            // Doubles are software on the EE. Its conversion saturates too, and turns NaN into 0.
            uint64_t bits;
            if (i.rm >= 0) std::memcpy(&bits, xmm[i.rm].element, 8);
            else std::memcpy(&bits, reinterpret_cast<void *>(i.address), 8);
            const bool nan = (bits & ~(uint64_t{1} << 63)) > uint64_t{0x7FF} << 52;
            m.gregs[kRegisters[i.reg]] = static_cast<uint32_t>(nan ? 0 : bits >> 63 ? INT_MIN : INT_MAX);
        }
        else if (!i.prefix && i.opcode == 0x2E)
        {
            const int32_t a = orderKey(load(i.reg)), b = orderKey(operand);
            m.gregs[REG_EFL] = (m.gregs[REG_EFL] & ~0x8D5) | (a < b ? 1 : a == b ? 0x40 : 0);
        }
        else done = false;
        _mm_setcsr(saved);

        m.fpregs->mxcsr &= ~kStatus;
        if (done) m.gregs[REG_RIP] += i.length;
        else m.fpregs->mxcsr |= kMasks;         // doubles are IEEE in software on the EE: retry without traps
        return true;
    }
}
