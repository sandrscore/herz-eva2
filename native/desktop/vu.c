/* The PS2's vector units: an interpreter for the game's microprograms.
 *
 * Results that depend on timing are kept: registers become ready 4 cycles after
 * they are written, flags are read 4 cycles late, and Q changes when a division
 * ends. A branch sees the register an integer instruction just before it wrote;
 * the hardware would use the old value, but no program does that. Status flags and the P unit are left out, as no program uses them. */
#include "platform.h"
#include "vu.h"
#include <emmintrin.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ACC = 32, TRASH = 33 };
enum Upper { U_NOP, U_ADD, U_SUB, U_MUL, U_MADD, U_MSUB, U_MAX, U_MINI, U_OPMULA, U_OPMSUB, U_ABS, U_CLIP, U_ITOF, U_FTOI };
enum Second { S_BC, S_VEC = 4, S_Q, S_I };
enum Lower { L_NOP, L_LQ, L_SQ, L_LQI, L_SQI, L_LQD, L_SQD, L_ILW, L_ISW, L_MOVE, L_MR32, L_MTIR, L_MFIR, L_DIV, L_SQRT, L_RSQRT,
             L_WAITQ, L_XTOP, L_XITOP, L_XGKICK, L_IADD, L_ISUB, L_IADDI, L_IADDIU, L_IAND, L_IOR, L_FCAND, L_FCSET, L_FMAND,
             L_B, L_BAL, L_JR, L_JALR, L_IBEQ, L_IBNE, L_IBLTZ, L_IBGTZ, L_IBLEZ, L_IBGEZ, L_LOI };

struct VuOp {
    unsigned char up, umask, ud, us, ut, second, shift, end;
    unsigned char lo, lmask, ld, ls, lt, fsf, ftf, sources;
    struct { unsigned char reg, mask; } src[5];
    unsigned char int_src[2];           /* integer registers a load may still be writing */
    int imm;
    float loi;
};

static __m128 field_mask[16];

static _Noreturn void unknown(const char *what, unsigned word)
{
    static char text[64];
    snprintf(text, sizeof(text), "%s %08X", what, word);
    platform_fail(__FILE__, __LINE__, text);
}

static void source(VuOp *o, int reg, int mask)
{
    if (reg && reg != ACC && mask) {
        o->src[o->sources].reg = reg;
        o->src[o->sources++].mask = mask;
    }
}

static void decode_upper(VuOp *o, unsigned w)
{
    static const unsigned char kinds[7] = {U_ADD, U_SUB, U_MADD, U_MSUB, U_MAX, U_MINI, U_MUL};
    unsigned op = w & 0x3F;
    int field = 8;
    o->umask = w >> 21 & 15, o->ut = w >> 16 & 31, o->us = w >> 11 & 31, o->ud = w >> 6 & 31;
    if (op >= 0x3C) {                   /* results to ACC, and conversions */
        static const unsigned char acc[4] = {U_ADD, U_SUB, U_MADD, U_MSUB};
        op = (w >> 4 & 0x7C) | (w & 3);
        if (op == 0x2F || op == 0x30) {
            o->up = U_NOP;
            return;
        }
        if (op >= 0x10 && op < 0x18) {
            static const unsigned char shifts[4] = {0, 4, 12, 15};
            o->up = op < 0x14 ? U_ITOF : U_FTOI, o->shift = shifts[op & 3];
            o->ud = o->ut;
            source(o, o->us, o->umask);
            goto done;
        }
        if (op == 0x1D) {
            o->up = U_ABS, o->ud = o->ut;
            source(o, o->us, o->umask);
            goto done;
        }
        if (op == 0x1F) {
            o->up = U_CLIP, o->second = 3;
            source(o, o->us, 14), source(o, o->ut, 1);
            return;
        }
        o->ud = ACC;
        if (op < 0x10) o->up = acc[op >> 2], o->second = field = op & 3;
        else if (op >= 0x18 && op < 0x1C) o->up = U_MUL, o->second = field = op & 3;
        else if (op == 0x1C) o->up = U_MUL, o->second = S_Q;
        else if (op == 0x1E) o->up = U_MUL, o->second = S_I;
        else if (op >= 0x20 && op < 0x28) {
            static const unsigned char k[4] = {U_ADD, U_MADD, U_SUB, U_MSUB};
            o->up = k[(op >> 1 & 2) | (op & 1)], o->second = op & 2 ? S_I : S_Q;
        } else {
            static const unsigned char k[7] = {U_ADD, U_MADD, U_MUL, 0, U_SUB, U_MSUB, U_OPMULA};
            o->up = op >= 0x28 && op < 0x2F ? k[op - 0x28] : 0, o->second = S_VEC;
        }
    } else if (op < 0x1C) o->up = kinds[op >> 2], o->second = field = op & 3;
    else if (op < 0x20) {
        static const unsigned char k[4] = {U_MUL, U_MAX, U_MUL, U_MINI};
        o->up = k[op & 3], o->second = op == 0x1C ? S_Q : S_I;
    } else if (op < 0x28) {
        static const unsigned char k[4] = {U_ADD, U_MADD, U_SUB, U_MSUB};
        o->up = k[(op >> 1 & 2) | (op & 1)], o->second = op & 2 ? S_I : S_Q;
    } else {
        static const unsigned char k[8] = {U_ADD, U_MADD, U_MUL, U_MAX, U_SUB, U_MSUB, U_OPMSUB, U_MINI};
        o->up = op < 0x30 ? k[op - 0x28] : 0, o->second = S_VEC;
    }
    if (!o->up)
        unknown("vector instruction", w);
    int whole = o->up == U_OPMULA || o->up == U_OPMSUB ? 14 : o->umask;
    source(o, o->us, whole);
    if (o->second == S_VEC)
        source(o, o->ut, whole);
    else if (field < 4)
        source(o, o->ut, 8 >> field);
done:
    if (o->ud == 0)
        o->ud = TRASH;
}

static void decode_lower(VuOp *o, unsigned w, unsigned pc)
{
    unsigned op = w >> 25, d = w >> 21 & 15, t = w >> 16 & 31, s = w >> 11 & 31;
    int imm11 = (int)(w << 21) >> 21;
    o->lmask = d, o->imm = imm11, o->fsf = w >> 21 & 3, o->ftf = w >> 23 & 3;
    o->ld = t, o->ls = s, o->lt = t;
    if (op == 0x40) {
        unsigned f = w & 0x3F;
        if (f < 0x3C) {
            o->ld = w >> 6 & 31;
            switch (f) {
            case 0x30: o->lo = L_IADD; break;
            case 0x31: o->lo = L_ISUB; break;
            case 0x32: o->lo = L_IADDI, o->imm = (int)(w << 21) >> 27, o->ld = t; break;
            case 0x34: o->lo = L_IAND; break;
            case 0x35: o->lo = L_IOR; break;
            default: unknown("integer instruction", w);
            }
            o->int_src[0] = s, o->int_src[1] = f == 0x32 ? 0 : t;
            return;
        }
        switch ((w >> 4 & 0x7C) | (f & 3)) {
        case 0x30: o->lo = d ? L_MOVE : L_NOP; if (d) source(o, s, d); break;
        case 0x31: o->lo = L_MR32, source(o, s, (d >> 3 | d << 1) & 15); break;     /* x takes y, w takes x */
        case 0x34: o->lo = L_LQI, o->int_src[0] = s; break;
        case 0x35: o->lo = L_SQI, source(o, s, d), o->int_src[0] = t; break;
        case 0x36: o->lo = L_LQD, o->int_src[0] = s; break;
        case 0x37: o->lo = L_SQD, source(o, s, d), o->int_src[0] = t; break;
        case 0x38: o->lo = L_DIV, source(o, s, 8 >> o->fsf), source(o, t, 8 >> o->ftf); break;
        case 0x39: o->lo = L_SQRT, source(o, t, 8 >> o->ftf); break;
        case 0x3A: o->lo = L_RSQRT, source(o, s, 8 >> o->fsf), source(o, t, 8 >> o->ftf); break;
        case 0x3B: o->lo = L_WAITQ; break;
        case 0x3C: o->lo = L_MTIR, source(o, s, 8 >> o->fsf); break;
        case 0x3D: o->lo = L_MFIR, o->int_src[0] = s; break;
        case 0x3E: o->lo = L_ILW, o->imm = 0, o->int_src[0] = s; break;
        case 0x3F: o->lo = L_ISW, o->imm = 0, o->int_src[0] = s, o->int_src[1] = t; break;
        case 0x68: o->lo = L_XTOP; break;
        case 0x69: o->lo = L_XITOP; break;
        case 0x6C: o->lo = L_XGKICK, o->int_src[0] = s; break;
        default: unknown("vector instruction", w);
        }
        return;
    }
    switch (op) {
    case 0x00: o->lo = L_LQ, o->int_src[0] = s; break;
    case 0x01: o->lo = L_SQ, source(o, s, d), o->int_src[0] = t; break;
    case 0x04: o->lo = L_ILW, o->int_src[0] = s; break;
    case 0x05: o->lo = L_ISW, o->int_src[0] = s, o->int_src[1] = t; break;
    case 0x08: case 0x09:
        o->lo = L_IADDIU, o->imm = (w >> 10 & 0x7800) | (w & 0x7FF), o->int_src[0] = s;
        if (op == 9)
            o->imm = -o->imm;
        break;
    case 0x11: o->lo = L_FCSET, o->imm = w & 0xFFFFFF; break;
    case 0x12: o->lo = L_FCAND, o->imm = w & 0xFFFFFF; break;
    case 0x1A: o->lo = L_FMAND, o->int_src[0] = s; break;
    case 0x20: o->lo = L_B; break;
    case 0x21: o->lo = L_BAL; break;
    case 0x24: o->lo = L_JR, o->int_src[0] = s; break;
    case 0x25: o->lo = L_JALR, o->int_src[0] = s; break;
    case 0x28: o->lo = L_IBEQ, o->int_src[0] = s, o->int_src[1] = t; break;
    case 0x29: o->lo = L_IBNE, o->int_src[0] = s, o->int_src[1] = t; break;
    case 0x2C: o->lo = L_IBLTZ, o->int_src[0] = s; break;
    case 0x2D: o->lo = L_IBGTZ, o->int_src[0] = s; break;
    case 0x2E: o->lo = L_IBLEZ, o->int_src[0] = s; break;
    case 0x2F: o->lo = L_IBGEZ, o->int_src[0] = s; break;
    default: unknown("vector instruction", w);
    }
    if (o->lo >= L_B && o->lo != L_JR && o->lo != L_JALR)
        o->imm = pc + 1 + imm11;
}

void vu_init(Vu *vu, unsigned words, unsigned pairs, void (*kick)(Vu *, unsigned))
{
    memset(vu, 0, sizeof(*vu));
    vu->words = words, vu->pairs = pairs, vu->kick = kick;
    vu->data = platform_alloc(words * 16);
    vu->code = platform_alloc(pairs * 8);
    vu->ops = calloc(pairs, sizeof(VuOp));
    vu->vf[0][3] = 1.0f;
    for (int m = 0; m < 16; m++)
        field_mask[m] = _mm_castsi128_ps(_mm_setr_epi32(m & 8 ? -1 : 0, m & 4 ? -1 : 0, m & 2 ? -1 : 0, m & 1 ? -1 : 0));
}

void vu_load(Vu *vu, unsigned at, const void *code, unsigned pairs)
{
    if (at + pairs > vu->pairs)
        platform_fail(__FILE__, __LINE__, "microprogram size");
    if (!memcmp(vu->code[at], code, pairs * 8))
        return;
    memcpy(vu->code[at], code, pairs * 8);
    for (unsigned i = at; i < at + pairs; i++) {
        unsigned lower = vu->code[i][0], upper = vu->code[i][1];
        VuOp *o = &vu->ops[i];
        memset(o, 0, sizeof(*o));
        decode_upper(o, upper);
        o->end = upper >> 30 & 1;
        if (upper >> 31) {
            o->lo = L_LOI;
            memcpy(&o->loi, &lower, 4);
        } else {
            decode_lower(o, lower, i);
        }
    }
}

typedef struct { unsigned cycle; __m128 value; __m128 mask; } MacFlag;

void vu_run(Vu *vu, unsigned at)
{
    const __m128 most = _mm_set1_ps(FLT_MAX), least = _mm_set1_ps(-FLT_MAX);
    const __m128 signs = _mm_castsi128_ps(_mm_set1_epi32(0x80000000));
    __m128i ready[34];
    unsigned int_ready[32] = {0}, latest[34] = {0}, cycle = 8, q_ready = 0, pc = at, target = 0, words = vu->words - 1;
    float q_next = vu->q;
    MacFlag mac[8];
    struct { unsigned cycle, value; } clip[8];
    unsigned macs = 0, clips = 0, clip_now = 0;
    int left = -1, jump = 0;
    unsigned mode = _mm_getcsr();

    _mm_setcsr(0x7F80 | 0x8040);        /* round to zero, no denormals */
    memset(ready, 0, sizeof(ready));
    memset(mac, 0, sizeof(mac));
    memset(clip, 0, sizeof(clip));
#define VF(n) _mm_load_ps(vu->vf[n])
#define VI(n) vu->vi[n]
    for (unsigned steps = 0;; steps++) {
        if (steps > 50000000)
            platform_fail(__FILE__, __LINE__, "microprogram without an end");
        const VuOp *o = &vu->ops[pc & (vu->pairs - 1)];
        __m128 result = _mm_setzero_ps();
        unsigned next = pc + 1;

        cycle++;
        for (int i = 0; i < o->sources; i++) {
            if (latest[o->src[i].reg] <= cycle)
                continue;
            __m128i r = _mm_and_si128(ready[o->src[i].reg], _mm_castps_si128(field_mask[o->src[i].mask]));
            if (_mm_movemask_epi8(_mm_cmpgt_epi32(r, _mm_set1_epi32(cycle)))) {
                unsigned v[4];
                _mm_storeu_si128((__m128i *)v, r);
                for (int k = 0; k < 4; k++)
                    if (v[k] > cycle)
                        cycle = v[k];
            }
        }
        for (int i = 0; i < 2; i++)
            if (int_ready[o->int_src[i]] > cycle)
                cycle = int_ready[o->int_src[i]];
        if (o->lo >= L_DIV && o->lo <= L_WAITQ && q_ready > cycle)
            cycle = q_ready;
        if (cycle >= q_ready)
            vu->q = q_next;

        if (o->up) {
            __m128 a = VF(o->us), b;
            switch (o->second) {
            case S_VEC: b = VF(o->ut); break;
            case S_Q: b = _mm_set1_ps(vu->q); break;
            case S_I: b = _mm_set1_ps(vu->i); break;
            default: b = _mm_set1_ps(vu->vf[o->ut][o->second]); break;
            }
            switch (o->up) {
            case U_ADD: result = _mm_add_ps(a, b); break;
            case U_SUB: result = _mm_sub_ps(a, b); break;
            case U_MUL: result = _mm_mul_ps(a, b); break;
            case U_MADD: result = _mm_add_ps(VF(ACC), _mm_mul_ps(a, b)); break;
            case U_MSUB: result = _mm_sub_ps(VF(ACC), _mm_mul_ps(a, b)); break;
            case U_MAX: result = _mm_max_ps(a, b); goto plain;
            case U_MINI: result = _mm_min_ps(a, b); goto plain;
            case U_ABS: result = _mm_andnot_ps(signs, a); goto plain;
            case U_OPMULA: case U_OPMSUB:
                b = VF(o->ut);
                result = _mm_mul_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)), _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2)));
                if (o->up == U_OPMSUB)
                    result = _mm_sub_ps(VF(ACC), result);
                break;
            case U_ITOF:
                result = _mm_mul_ps(_mm_cvtepi32_ps(_mm_castps_si128(a)), _mm_set1_ps(1.0f / (1 << o->shift)));
                goto plain;
            case U_FTOI: {
                __m128 scaled = _mm_mul_ps(a, _mm_set1_ps(1 << o->shift));
                __m128i whole = _mm_cvttps_epi32(scaled);       /* 0x80000000 out of range */
                __m128i high = _mm_castps_si128(_mm_cmpge_ps(scaled, _mm_set1_ps(2147483648.0f)));
                result = _mm_castsi128_ps(_mm_xor_si128(whole, high));
                goto plain;
            }
            case U_CLIP: {
                float w = fabsf(vu->vf[o->ut][3]);
                __m128 over = _mm_cmpgt_ps(a, _mm_set1_ps(w)), under = _mm_cmplt_ps(a, _mm_set1_ps(-w));
                int p = _mm_movemask_ps(over), n = _mm_movemask_ps(under);
                clip_now = (clip_now << 6 & 0xFFFFFF) | (p & 1) | (n & 1) << 1 | (p & 2) << 1 | (n & 2) << 2 | (p & 4) << 2 | (n & 4) << 3;
                clip[clips & 7].cycle = cycle + 4, clip[clips++ & 7].value = clip_now;
                goto plain;
            }
            }
            result = _mm_max_ps(_mm_min_ps(result, most), least);
            mac[macs & 7].cycle = cycle + 4, mac[macs & 7].mask = field_mask[o->umask], mac[macs++ & 7].value = result;
        plain:;
        }

#define ADDRESS(base) (((base) + o->imm) & words)
#define STORE(to, value, m) _mm_store_ps(to, _mm_or_ps(_mm_and_ps(field_mask[m], value), _mm_andnot_ps(field_mask[m], _mm_load_ps(to))))
#define SET_VF(n, value) do { \
            __m128 v_ = (value); \
            if (n) { \
                STORE(vu->vf[n], v_, o->lmask); \
                latest[n] = cycle + 4; \
                ready[n] = _mm_or_si128(_mm_and_si128(_mm_castps_si128(field_mask[o->lmask]), _mm_set1_epi32(cycle + 4)), \
                                        _mm_andnot_si128(_mm_castps_si128(field_mask[o->lmask]), ready[n])); \
            } } while (0)
#define SET_VI(n, value) do { int v_ = (value); if (n) VI(n) = v_; } while (0)
        switch (o->lo) {
        case L_NOP: break;
        case L_LQ: SET_VF(o->lt, _mm_load_ps(vu->data[ADDRESS(VI(o->ls))])); break;
        case L_SQ: STORE(vu->data[ADDRESS(VI(o->lt))], VF(o->ls), o->lmask); break;
        case L_LQI: SET_VF(o->lt, _mm_load_ps(vu->data[VI(o->ls) & words])); SET_VI(o->ls, VI(o->ls) + 1); break;
        case L_SQI: STORE(vu->data[VI(o->lt) & words], VF(o->ls), o->lmask); SET_VI(o->lt, VI(o->lt) + 1); break;
        case L_LQD: SET_VI(o->ls, VI(o->ls) - 1); SET_VF(o->lt, _mm_load_ps(vu->data[VI(o->ls) & words])); break;
        case L_SQD: SET_VI(o->lt, VI(o->lt) - 1); STORE(vu->data[VI(o->lt) & words], VF(o->ls), o->lmask); break;
        case L_ILW: {
            const unsigned short *p = (const unsigned short *)vu->data[ADDRESS(VI(o->ls))];
            if (o->lt)
                VI(o->lt) = p[(o->lmask & 8 ? 0 : o->lmask & 4 ? 1 : o->lmask & 2 ? 2 : 3) * 2], int_ready[o->lt] = cycle + 4;
            break;
        }
        case L_ISW: {
            unsigned *p = (unsigned *)vu->data[ADDRESS(VI(o->ls))];
            for (int k = 0; k < 4; k++)
                if (o->lmask & 8 >> k)
                    p[k] = VI(o->lt);
            break;
        }
        case L_MOVE: SET_VF(o->lt, VF(o->ls)); break;
        case L_MR32: { __m128 v = VF(o->ls); SET_VF(o->lt, _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 3, 2, 1))); break; }
        case L_MTIR: { unsigned short v; memcpy(&v, &vu->vf[o->ls][o->fsf], 2); if (o->lt) VI(o->lt) = v; break; }
        case L_MFIR: SET_VF(o->lt, _mm_castsi128_ps(_mm_set1_epi32((short)VI(o->ls)))); break;
        case L_DIV: case L_RSQRT: {
            float a = vu->vf[o->ls][o->fsf], b = vu->vf[o->lt][o->ftf];
            float d = o->lo == L_DIV ? b : sqrtf(fabsf(b));
            q_next = d == 0.0f ? (!signbit(a) == !signbit(b) || o->lo == L_RSQRT ? FLT_MAX : -FLT_MAX) : a / d;
            q_next = fminf(fmaxf(q_next, -FLT_MAX), FLT_MAX);
            q_ready = cycle + (o->lo == L_DIV ? 7 : 13);
            break;
        }
        case L_SQRT: q_next = sqrtf(fabsf(vu->vf[o->lt][o->ftf])), q_ready = cycle + 7; break;
        case L_WAITQ: break;
        case L_XTOP: if (o->lt) VI(o->lt) = vu->top; break;
        case L_XITOP: if (o->lt) VI(o->lt) = vu->itop; break;
        case L_XGKICK: vu->kick(vu, VI(o->ls) & words); break;
        case L_IADD: SET_VI(o->ld, VI(o->ls) + VI(o->lt)); break;
        case L_ISUB: SET_VI(o->ld, VI(o->ls) - VI(o->lt)); break;
        case L_IADDI: case L_IADDIU: SET_VI(o->ld, VI(o->ls) + o->imm); break;
        case L_IAND: SET_VI(o->ld, VI(o->ls) & VI(o->lt)); break;
        case L_IOR: SET_VI(o->ld, VI(o->ls) | VI(o->lt)); break;
        case L_FCSET: clip_now = o->imm; clip[clips & 7].cycle = cycle + 4, clip[clips++ & 7].value = clip_now; break;
        case L_FCAND: {
            unsigned k = clips - 1, n = 0;
            while (n < 7 && clip[k & 7].cycle > cycle)
                k--, n++;
            VI(1) = (clip[k & 7].value & o->imm) != 0;
            break;
        }
        case L_FMAND: {
            static const unsigned char turn[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
            unsigned k = macs - 1, n = 0;
            while (n < 7 && mac[k & 7].cycle > cycle)
                k--, n++;
            __m128 v = mac[k & 7].value, m = mac[k & 7].mask;
            unsigned flags = turn[_mm_movemask_ps(_mm_and_ps(m, _mm_cmpeq_ps(v, _mm_setzero_ps())))] |
                             turn[_mm_movemask_ps(_mm_and_ps(m, v))] << 4;
            if (o->lt)
                VI(o->lt) = flags & VI(o->ls);
            break;
        }
        case L_BAL: if (o->lt) VI(o->lt) = pc + 2; /* fall through */
        case L_B: target = o->imm, jump = 2; break;
        case L_JALR: target = VI(o->ls), jump = 2; if (o->lt) VI(o->lt) = pc + 2; break;
        case L_JR: target = VI(o->ls), jump = 2; break;
        case L_IBEQ: if (VI(o->ls) == VI(o->lt)) target = o->imm, jump = 2; break;
        case L_IBNE: if (VI(o->ls) != VI(o->lt)) target = o->imm, jump = 2; break;
        case L_IBLTZ: if ((short)VI(o->ls) < 0) target = o->imm, jump = 2; break;
        case L_IBGTZ: if ((short)VI(o->ls) > 0) target = o->imm, jump = 2; break;
        case L_IBLEZ: if ((short)VI(o->ls) <= 0) target = o->imm, jump = 2; break;
        case L_IBGEZ: if ((short)VI(o->ls) >= 0) target = o->imm, jump = 2; break;
        case L_LOI: vu->i = o->loi; break;
        }
        if (o->up && o->up != U_CLIP) {
            STORE(vu->vf[o->ud], result, o->umask);
            latest[o->ud] = cycle + 4;
            __m128i m = _mm_castps_si128(field_mask[o->umask]);
            ready[o->ud] = _mm_or_si128(_mm_and_si128(m, _mm_set1_epi32(cycle + 4)), _mm_andnot_si128(m, ready[o->ud]));
        }
        if (jump && --jump == 0)
            next = target;
        pc = next;
        if (left == 0)
            break;
        left = o->end ? 0 : -1;
    }
    vu->q = q_next;
    vu->pc = pc & (vu->pairs - 1);
    _mm_setcsr(mode);
}
