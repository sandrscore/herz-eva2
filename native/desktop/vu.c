/* The PS2's vector units, which run the game's microprograms.
 *
 * Timing never depends on the numbers, so each stretch of a program is worked out
 * once for each timing it is entered with, and becomes a list of steps to repeat.
 *
 * Results that depend on timing are kept: registers become ready 4 cycles after
 * they are written, flags are read 4 cycles late, and Q changes when a division
 * ends. A branch sees the register an integer instruction just before it wrote;
 * the hardware would use the old value, but no program does that. Status flags and the P unit are left out, as no program uses them.
 *
 * The stretches in vu_blocks.txt are compiled: tools/vu_blocks.py makes C of their steps. All others are interpreted. */
#include "keep.h"
#include "platform.h"
#include "vu.h"
#include <emmintrin.h>
#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ACC = 32, TRASH = 33, TEMP = 34 };
enum Upper { U_NOP, U_ADD, U_SUB, U_MUL, U_MADD, U_MSUB, U_MAX, U_MINI, U_OPMULA, U_OPMSUB, U_ABS, U_CLIP, U_ITOF, U_FTOI };
enum Second { S_BC, S_VEC = 4, S_Q, S_I };
enum Lower { L_NOP, L_LQ, L_SQ, L_LQI, L_SQI, L_LQD, L_SQD, L_ILW, L_ISW, L_MOVE, L_MR32, L_MTIR, L_MFIR, L_DIV, L_SQRT, L_RSQRT,
             L_WAITQ, L_XTOP, L_XITOP, L_XGKICK, L_IADD, L_ISUB, L_IADDI, L_IADDIU, L_IAND, L_IOR, L_FCAND, L_FCSET, L_FMAND,
             L_B, L_BAL, L_JR, L_JALR, L_IBEQ, L_IBNE, L_IBLTZ, L_IBGTZ, L_IBLEZ, L_IBGEZ, L_LOI };

typedef struct {
    unsigned char up, umask, ud, us, ut, second, shift, end;
    unsigned char lo, lmask, ld, ls, lt, fsf, ftf, sources;
    struct { unsigned char reg, mask; } src[5];
    unsigned char int_src[2];           /* integer registers a load may still be writing */
    int imm;
    float loi;
} VuOp;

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

static inline __m128 to_int(__m128 scaled)
{
    __m128i high = _mm_castps_si128(_mm_cmpge_ps(scaled, _mm_set1_ps(2147483648.0f)));
    return _mm_castsi128_ps(_mm_xor_si128(_mm_cvttps_epi32(scaled), high));     /* 0x80000000 out of range */
}

/* Steps */

#define WITH_MASK(X, op) X(op) X(op##_PART)
#define ARITHMETIC(X, op) WITH_MASK(X, op##_ONE) WITH_MASK(X, op##_VEC)
#define STEPS(X) \
    ARITHMETIC(X, ADD) ARITHMETIC(X, SUB) ARITHMETIC(X, MUL) ARITHMETIC(X, MADD) ARITHMETIC(X, MSUB) \
    ARITHMETIC(X, MAX) ARITHMETIC(X, MINI) WITH_MASK(X, ABS) WITH_MASK(X, ITOF) WITH_MASK(X, FTOI) \
    WITH_MASK(X, OPMULA) WITH_MASK(X, OPMSUB) WITH_MASK(X, LOAD) WITH_MASK(X, LOAD_NEXT) WITH_MASK(X, STORE) WITH_MASK(X, STORE_NEXT) \
    WITH_MASK(X, MOVE) WITH_MASK(X, TURN) X(CLIP) X(MAC) X(SET_Q) X(LOAD_INT) X(STORE_INT) X(ADD_INT) X(TO_INT) X(FROM_INT) \
    X(DIVIDE) X(ROOT) X(DIVIDE_ROOT) X(SET_INT) X(TOP) X(ITOP) X(KICK) X(SUM) X(DIFFERENCE) X(AND) X(OR) X(SET_CLIP) X(TEST_CLIP) \
    X(TEST_MAC) X(SET_I) X(JUMP) X(IF_EQ) X(IF_NE) X(IF_LT) X(IF_GT) X(IF_LE) X(IF_GE) X(END)
enum Step { NONE,
#define NAME(n) STEP_##n,
    STEPS(NAME)
};

typedef struct {
    unsigned char kind, s, t, lane;     /* s, t: integer registers */
    union { int n; float f; };
    const float *a, *b;
    float *d;
    const __m128 *mask;
} Step;

/* How long results are still on their way when a block starts. */
typedef struct { unsigned char vf[34][4], vi[16], clip[5], mac[5], q; } Timing;

/* What the vector unit has besides its registers while it runs */
typedef struct {
    struct { __m128 flags, zero; } mac[8];  /* the results' signs, and which are zero */
    unsigned clip[8], macs, clips, clip_now, target;
    float q_next;
} Run;
typedef bool Made(Vu *vu, Run *run);        /* whether it branches */

typedef struct Block {
    struct Block *link, *next, *taken;  /* link: the next in the same bucket */
    unsigned pc, next_pc, taken_pc;     /* where it starts and where it leads */
    bool stop, moving;                  /* moving: a register held the address */
    Timing before, after;
    Made *made;                         /* its compiled steps, if there are any */
    Step steps[];
} Block;

struct VuProgram {
    struct VuProgram *link;
    unsigned long long hash;
    bool uses_mac;
    Block *blocks[256];
};

void vu_init(Vu *vu, unsigned words, unsigned pairs, void (*kick)(Vu *, unsigned))
{
    memset(vu, 0, sizeof(*vu));
    vu->words = words, vu->pairs = pairs, vu->kick = kick;
    vu->data = platform_alloc(words * 16);
    vu->code = platform_alloc(pairs * 8);
    vu->vf[0][3] = 1.0f;
    for (int m = 0; m < 16; m++)
        field_mask[m] = _mm_castsi128_ps(_mm_setr_epi32(m & 8 ? -1 : 0, m & 4 ? -1 : 0, m & 2 ? -1 : 0, m & 1 ? -1 : 0));
}

static unsigned long long pair_hash(unsigned at, const unsigned *pair)
{
    unsigned long long h = ((unsigned long long)pair[1] << 32 | pair[0]) + at * 0x9E3779B97F4A7C15ull;
    h = (h ^ h >> 32) * 0xD6E8FEB86659FD93ull;
    h = (h ^ h >> 32) * 0xD6E8FEB86659FD93ull;
    return h ^ h >> 32;
}

void vu_load(Vu *vu, unsigned at, const void *code, unsigned pairs)
{
    if (at + pairs > vu->pairs)
        platform_fail(__FILE__, __LINE__, "microprogram size");
    if (!memcmp(vu->code[at], code, pairs * 8))
        return;
    for (unsigned i = at; i < at + pairs; i++)
        vu->hash -= pair_hash(i, vu->code[i]);
    memcpy(vu->code[at], code, pairs * 8);
    for (unsigned i = at; i < at + pairs; i++)
        vu->hash += pair_hash(i, vu->code[i]);
    vu->program = NULL;
}

static void decode(const Vu *vu, unsigned pc, VuOp *o)
{
    unsigned lower = vu->code[pc][0], upper = vu->code[pc][1];
    memset(o, 0, sizeof(*o));
    decode_upper(o, upper);
    o->end = upper >> 30 & 1;
    if (upper >> 31) {
        o->lo = L_LOI;
        memcpy(&o->loi, &lower, 4);
    } else {
        decode_lower(o, lower, pc);
    }
}

enum { MAX_PAIRS = 256, MAX_STEPS = MAX_PAIRS * 6 + 8 };

/* The program in code memory. The game loads the same few again and again. */
static struct VuProgram *find_program(Vu *vu)
{
    for (struct VuProgram *p = vu->programs; p; p = p->link)
        if (p->hash == vu->hash)
            return p;
    struct VuProgram *p = calloc(1, sizeof(*p));
    p->hash = vu->hash, p->link = vu->programs, vu->programs = p;
    for (unsigned i = 0; i < vu->pairs; i++)
        p->uses_mac |= !(vu->code[i][1] >> 31) && vu->code[i][0] >> 25 == 0x1A;
    return p;
}

static float scale_up[4] = {1, 16, 4096, 32768}, scale_down[4] = {1, 1 / 16.0f, 1 / 4096.0f, 1 / 32768.0f};

static void upper_step(Vu *vu, const VuOp *o, Step *s, int dest)
{
    static const unsigned char kinds[] = {
        [U_ADD] = STEP_ADD_ONE, [U_SUB] = STEP_SUB_ONE, [U_MUL] = STEP_MUL_ONE, [U_MADD] = STEP_MADD_ONE, [U_MSUB] = STEP_MSUB_ONE,
        [U_MAX] = STEP_MAX_ONE, [U_MINI] = STEP_MINI_ONE, [U_OPMULA] = STEP_OPMULA, [U_OPMSUB] = STEP_OPMSUB, [U_ABS] = STEP_ABS,
        [U_CLIP] = STEP_CLIP, [U_ITOF] = STEP_ITOF, [U_FTOI] = STEP_FTOI
    };
    memset(s, 0, sizeof(*s));
    s->kind = kinds[o->up], s->a = vu->vf[o->us], s->d = vu->vf[dest], s->mask = &field_mask[o->umask];
    if (o->up <= U_MINI) {
        s->b = o->second == S_VEC ? vu->vf[o->ut] : o->second == S_Q ? &vu->q : o->second == S_I ? &vu->i : &vu->vf[o->ut][o->second];
        s->kind += o->second == S_VEC ? 2 : 0;
    } else if (o->up == U_ITOF || o->up == U_FTOI) {
        int k = o->shift == 0 ? 0 : o->shift == 4 ? 1 : o->shift == 12 ? 2 : 3;
        s->b = o->up == U_ITOF ? &scale_down[k] : &scale_up[k];
    } else {
        s->b = vu->vf[o->ut];
    }
    if (o->up != U_CLIP && o->umask != 15 && dest != TEMP)
        s->kind++;
}

/* The step for the lower instruction. Branches only note that they are taken. */
static void lower_step(Vu *vu, const VuOp *o, Step *s, unsigned pc)
{
    int part = o->lmask != 15, from_t = 0;
    memset(s, 0, sizeof(*s));
    s->s = o->ls & 15, s->t = o->lt & 15, s->n = o->imm, s->mask = &field_mask[o->lmask];
    s->a = vu->vf[o->ls], s->d = vu->vf[o->lt];
    switch (o->lo) {
    case L_LQ: s->kind = STEP_LOAD + part; break;
    case L_LQI: s->kind = STEP_LOAD_NEXT + part, s->n = 1; break;
    case L_LQD: s->kind = STEP_LOAD_NEXT + part, s->n = -1; break;
    case L_SQ: s->kind = STEP_STORE + part; break;
    case L_SQI: s->kind = STEP_STORE_NEXT + part, s->n = 1; break;
    case L_SQD: s->kind = STEP_STORE_NEXT + part, s->n = -1; break;
    case L_ILW: s->kind = STEP_LOAD_INT, s->lane = (o->lmask & 8 ? 0 : o->lmask & 4 ? 1 : o->lmask & 2 ? 2 : 3) * 2; break;
    case L_ISW: s->kind = STEP_STORE_INT, s->lane = o->lmask; break;
    case L_MOVE: s->kind = STEP_MOVE + part; break;
    case L_MR32: s->kind = STEP_TURN + part; break;
    case L_MTIR: s->kind = STEP_TO_INT, s->a = &vu->vf[o->ls][o->fsf]; break;
    case L_MFIR: s->kind = STEP_FROM_INT; break;
    case L_DIV: case L_SQRT: case L_RSQRT:
        s->kind = o->lo == L_DIV ? STEP_DIVIDE : o->lo == L_SQRT ? STEP_ROOT : STEP_DIVIDE_ROOT;
        s->a = &vu->vf[o->ls][o->fsf], s->b = &vu->vf[o->lt][o->ftf];
        break;
    case L_XTOP: s->kind = STEP_TOP; break;
    case L_XITOP: s->kind = STEP_ITOP; break;
    case L_XGKICK: s->kind = STEP_KICK; break;
    case L_IADD: s->kind = STEP_SUM, from_t = 1; break;
    case L_ISUB: s->kind = STEP_DIFFERENCE, from_t = 1; break;
    case L_IAND: s->kind = STEP_AND, from_t = 1; break;
    case L_IOR: s->kind = STEP_OR, from_t = 1; break;
    case L_IADDI: case L_IADDIU: s->kind = STEP_ADD_INT, s->t = o->ld; break;
    case L_FCSET: s->kind = STEP_SET_CLIP; break;
    case L_FCAND: s->kind = STEP_TEST_CLIP; break;
    case L_FMAND: s->kind = STEP_TEST_MAC; break;
    case L_LOI: s->kind = STEP_SET_I, s->f = o->loi; break;
    case L_BAL: s->kind = STEP_SET_INT, s->n = pc + 2; break;
    case L_IBEQ: s->kind = STEP_IF_EQ; break;
    case L_IBNE: s->kind = STEP_IF_NE; break;
    case L_IBLTZ: s->kind = STEP_IF_LT; break;
    case L_IBGTZ: s->kind = STEP_IF_GT; break;
    case L_IBLEZ: s->kind = STEP_IF_LE; break;
    case L_IBGEZ: s->kind = STEP_IF_GE; break;
    case L_JR: case L_JALR: s->kind = STEP_JUMP; break;
    }
    if (from_t)
        s->lane = o->ld;                /* the result; vi0 is checked below */
    int result = from_t ? o->ld : s->t;
    bool writes = from_t || (o->lo >= L_IADDI && o->lo <= L_IADDIU) || o->lo == L_ILW || o->lo == L_MTIR || o->lo == L_XTOP ||
                  o->lo == L_XITOP || o->lo == L_FMAND || o->lo == L_BAL;
    if (writes && result == 0)
        s->kind = NONE;
    if (s->kind >= STEP_LOAD && s->kind <= STEP_LOAD_NEXT_PART && !o->lt)
        s->d = vu->vf[TRASH];
    if ((o->lo == L_MOVE || o->lo == L_MR32 || o->lo == L_MFIR) && !o->lt)
        s->kind = NONE;
}

/* Whether a MAC flag from before pc may still be read. Only the last few results are within reach. */
static bool reads_mac(const Vu *vu, unsigned pc, int reach, int depth)
{
    for (int left = -1; depth < 6; pc++) {
        VuOp o;
        decode(vu, pc &= vu->pairs - 1, &o);
        if (o.lo == L_FMAND || o.lo == L_JR || o.lo == L_JALR)
            return true;
        if (o.up && o.up <= U_OPMSUB && o.up != U_MAX && o.up != U_MINI && --reach == 0)
            return false;
        if (left == 0)                  /* the pair after one with the end bit */
            return false;
        if (o.end)
            left = 1;
        left -= left > 0;
        if (o.lo >= L_B && o.lo <= L_IBGEZ) {
            VuOp next;
            decode(vu, (pc + 1) & (vu->pairs - 1), &next);
            if (next.lo == L_FMAND)
                return true;
            return reads_mac(vu, o.imm, reach, depth + 1) || (o.lo >= L_IBEQ && reads_mac(vu, pc + 1, reach, depth + 1));
        }
    }
    return true;
}

/* The steps as text, as in vu_blocks.txt */
static char *describe(const Vu *vu, const Step *steps)
{
    static const char *const names[] = {"NONE",
#define TEXT(name) #name,
        STEPS(TEXT)
    };
    static _Thread_local char text[MAX_STEPS * 64];
    char *at = text;
    for (const Step *s = steps;; s++) {
        at += sprintf(at, "%s%s,%d,%d,%d,%d", s == steps ? "" : " ", names[s->kind], s->s, s->t, s->lane, s->n);
        const float *const places[] = {s->a, s->b, s->d};
        for (int i = 0; i < 3; i++) {
            const float *p = places[i];
            if (!p) at += sprintf(at, ",-");
            else if (p == &vu->q || p == &vu->i) at += sprintf(at, p == &vu->q ? ",q" : ",i");
            else if (p >= scale_up && p < scale_up + 4) at += sprintf(at, ",u%d", (int)(p - scale_up));
            else if (p >= scale_down && p < scale_down + 4) at += sprintf(at, ",d%d", (int)(p - scale_down));
            else at += sprintf(at, ",%d", (int)(p - vu->vf[0]));
        }
        at += sprintf(at, ",%d", s->mask ? (int)(s->mask - field_mask) : 0);
        if (s->kind == STEP_END)
            return text;
    }
}

/* What some steps do, for the interpreter and the compiled ones */
static inline unsigned clip(unsigned before, __m128 v, __m128 w, int keep_all)
{
    if (keep_all)
        return before << 6 & 0xFFFFFF;
    const __m128 sign = _mm_set1_ps(-0.0f), far = _mm_andnot_ps(sign, w);
    int p = _mm_movemask_ps(_mm_cmpgt_ps(v, far)), n = _mm_movemask_ps(_mm_cmplt_ps(v, _mm_or_ps(sign, far)));
    return (before << 6 & 0xFFFFFF) | (p & 1) | (n & 1) << 1 | (p & 2) << 1 | (n & 2) << 2 | (p & 4) << 2 | (n & 4) << 3;
}

static inline float divide(float x, float y, bool root)
{
    float d = root ? sqrtf(fabsf(y)) : y, q = d == 0.0f ? (!signbit(x) == !signbit(y) || root ? FLT_MAX : -FLT_MAX) : x / d;
    return fminf(fmaxf(q, -FLT_MAX), FLT_MAX);
}

static inline unsigned flags(__m128 zero, __m128 results)
{
    static const unsigned char turn[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
    return turn[_mm_movemask_ps(zero)] | turn[_mm_movemask_ps(results)] << 4;
}
static inline unsigned old_flags(const Run *run, int back)
{
    return flags(run->mac[(run->macs - back) & 7].zero, run->mac[(run->macs - back) & 7].flags);
}

static inline float number(int bits)
{
    float f;
    memcpy(&f, &bits, 4);
    return f;
}

#define MASK(m) _mm_castsi128_ps(_mm_setr_epi32((m) & 8 ? -1 : 0, (m) & 4 ? -1 : 0, (m) & 2 ? -1 : 0, (m) & 1 ? -1 : 0))
#define PART(m, old, value) _mm_or_ps(_mm_and_ps(MASK(m), value), _mm_andnot_ps(MASK(m), old))
#define IN_RANGE(value) _mm_max_ps(_mm_min_ps(value, _mm_set1_ps(FLT_MAX)), _mm_set1_ps(-FLT_MAX))
#define DATA(at) _mm_load_ps(data[(at) & words])
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#include "vu_made.inc"                  /* the compiled ones, by the hash of their text */
#pragma GCC diagnostic pop
const char *vu_record;                  /* a file for the texts of those that are not compiled */

static Made *find_made(const Vu *vu, const Step *steps)
{
    const char *text = describe(vu, steps);
    unsigned long long hash = 0xCBF29CE484222325ull;
    for (const char *c = text; *c; c++)
        hash = (hash ^ (unsigned char)*c) * 0x100000001B3ull;
    for (const typeof(made[0]) *m = made; m->run; m++)
        if (m->hash == hash)
            return m->run;
    FILE *f = vu_record ? fopen(vu_record, "a") : NULL;
    if (f)
        fprintf(f, "%s\n", text), fclose(f);
    return NULL;
}

static Block *translate(Vu *vu, unsigned pc, const Timing *before)
{
    static _Thread_local Step steps[MAX_STEPS];
    unsigned vf[34][4] = {0}, vi[32] = {0}, clip[8] = {0}, mac[8] = {0}, cycle = 0, q = before->q, start = pc;
    int count = 0, branch = -1, stop = -1;      /* branch, stop: pairs left */
    bool conditional = false, moving = false;
    unsigned target = 0;
    for (int i = 0; i < 34; i++)
        for (int k = 0; k < 4; k++)
            vf[i][k] = before->vf[i][k] ? before->vf[i][k] + 1 : 0;
    for (int i = 0; i < 16; i++)
        vi[i] = before->vi[i] ? before->vi[i] + 1 : 0;
    for (int i = 0; i < 5; i++)
        clip[i] = before->clip[i] ? before->clip[i] + 1 : 0, mac[i] = before->mac[i] ? before->mac[i] + 1 : 0;
#define PUSH(list) do { memmove(list + 1, list, sizeof(list) - sizeof(list[0])); list[0] = cycle + 4; } while (0)
    for (int pairs = 0;; pairs++) {
        VuOp op, *o = &op;
        decode(vu, pc &= vu->pairs - 1, o);
        cycle++;
        for (int i = 0; i < o->sources; i++)
            for (int k = 0; k < 4; k++)
                if (o->src[i].mask & 8 >> k && vf[o->src[i].reg][k] > cycle)
                    cycle = vf[o->src[i].reg][k];
        for (int i = 0; i < 2; i++)
            if (vi[o->int_src[i]] > cycle)
                cycle = vi[o->int_src[i]];
        if (o->lo >= L_DIV && o->lo <= L_WAITQ && q > cycle)
            cycle = q;
        if (q && cycle >= q)
            memset(&steps[count], 0, sizeof(Step)), steps[count++].kind = STEP_SET_Q, q = 0;

        /* Both halves read the registers as they were, and the upper one writes last. */
        Step low;
        lower_step(vu, o, &low, pc);
        bool writes = o->up && o->up != U_CLIP, low_writes = o->lo == L_LQ || o->lo == L_LQI || o->lo == L_LQD || o->lo == L_MOVE || o->lo == L_MR32 || o->lo == L_MFIR;
        bool low_reads = o->lo == L_SQ || o->lo == L_SQI || o->lo == L_SQD || o->lo == L_MOVE || o->lo == L_MR32 || o->lo == L_MTIR || o->lo == L_DIV || o->lo == L_RSQRT;
        bool low_reads_t = o->lo == L_DIV || o->lo == L_SQRT || o->lo == L_RSQRT;
        bool after = writes && ((low_reads && o->ls == o->ud) || (low_reads_t && o->lt == o->ud) || (low_writes && o->lt == o->ud));
        bool before_low = o->lo == L_LOI || (low_writes && o->lt && (o->lt == o->us || o->lt == o->ut));
        bool split = after && before_low;
        if (o->up && (!after || split))
            upper_step(vu, o, &steps[count++], split ? TEMP : o->ud);
        if (o->up == U_CLIP)
            PUSH(clip);
        if (o->lo == L_FCAND)
            for (low.n = o->imm, low.lane = 1; low.lane < 7 && clip[low.lane - 1] > cycle; )
                low.lane++;
        if (o->lo == L_FMAND)
            for (low.lane = 1; low.lane < 7 && mac[low.lane - 1] > cycle; )
                low.lane++;
        if (low.kind)
            steps[count++] = low;
        if (o->lo == L_JALR && o->lt) {
            memset(&low, 0, sizeof(low));
            low.kind = STEP_SET_INT, low.t = o->lt, low.n = pc + 2;
            steps[count++] = low;
        }
        if (split) {
            memset(&low, 0, sizeof(low));
            low.kind = STEP_MOVE + (o->umask != 15), low.a = vu->vf[TEMP], low.d = vu->vf[o->ud], low.mask = &field_mask[o->umask];
            steps[count++] = low;
        } else if (o->up && after) {
            upper_step(vu, o, &steps[count++], o->ud);
        }
        if (writes && o->up != U_MAX && o->up != U_MINI && o->up != U_ABS && o->up != U_ITOF && o->up != U_FTOI) {
            PUSH(mac);
            if (vu->program->uses_mac) {
                memset(&low, 0, sizeof(low));
                low.kind = STEP_MAC, low.a = vu->vf[o->ud], low.mask = &field_mask[o->umask];
                steps[count++] = low;
            }
        }

        /* When the results are ready */
        if (low_writes && o->lt)
            for (int k = 0; k < 4; k++)
                if (o->lmask & 8 >> k)
                    vf[o->lt][k] = cycle + 4;
        if (writes)
            for (int k = 0; k < 4; k++)
                if (o->umask & 8 >> k)
                    vf[o->ud][k] = cycle + 4;
        if (o->lo == L_ILW && o->lt)
            vi[o->lt] = cycle + 4;
        if (o->lo == L_FCSET)
            PUSH(clip);
        if (o->lo >= L_DIV && o->lo <= L_RSQRT)
            q = cycle + (o->lo == L_RSQRT ? 13 : 7);

        pc++;
        bool is_branch = o->lo >= L_B && o->lo <= L_IBGEZ;
        if ((branch == 1 && (is_branch || o->end)) || (stop == 1 && is_branch))
            unknown("branch after a branch", pc - 1);
        if (is_branch) {
            branch = 2, target = o->imm;
            conditional = o->lo >= L_IBEQ, moving = o->lo == L_JR || o->lo == L_JALR;
        }
        if (o->end && stop < 0)
            stop = 2;
        stop -= stop > 0;
        if (stop == 0)
            break;
        if (branch > 0 && --branch == 0) {
            if (conditional || moving || pairs >= MAX_PAIRS - 2)
                break;
            pc = target, branch = -1;   /* goes on at the target */
        }
        if (pairs >= MAX_PAIRS - 2 && branch < 0 && stop < 0)
            break;
    }
#undef PUSH
    if (branch > 0)                     /* the pair with the end bit also jumps */
        branch--;
    unsigned next = branch == 0 && !conditional && !moving ? target : pc;
    memset(&steps[count], 0, sizeof(Step)), steps[count].kind = STEP_END;
    /* n: whether the next one needs the MAC flags */
    steps[count++].n = vu->program->uses_mac && stop != 0 &&
        (moving || reads_mac(vu, next, 5, 0) || (conditional && reads_mac(vu, target, 5, 0)));

    Block *b = calloc(1, sizeof(Block) + count * sizeof(Step));
    memcpy(b->steps, steps, count * sizeof(Step));
    b->pc = start, b->before = *before, b->stop = stop == 0, b->moving = moving;
    b->next_pc = next, b->taken_pc = target;
    b->made = find_made(vu, b->steps);
    for (int i = 0; i < 34; i++)
        for (int k = 0; k < 4; k++)
            b->after.vf[i][k] = vf[i][k] > cycle + 1 ? vf[i][k] - cycle - 1 : 0;
    for (int i = 0; i < 16; i++)
        b->after.vi[i] = vi[i] > cycle + 1 ? vi[i] - cycle - 1 : 0;
    for (int i = 0; i < 5; i++) {
        b->after.clip[i] = clip[i] > cycle + 1 ? clip[i] - cycle - 1 : 0;
        b->after.mac[i] = vu->program->uses_mac && mac[i] > cycle + 1 ? mac[i] - cycle - 1 : 0;
    }
    b->after.q = !q ? 0 : q > cycle ? q - cycle : 1;
    return b;
}

static Block *find_block(Vu *vu, unsigned pc, const Timing *timing)
{
    Block **bucket = &vu->program->blocks[pc & 255];
    pc &= vu->pairs - 1;
    for (Block *b = *bucket; b; b = b->link)
        if (b->pc == pc && !memcmp(&b->before, timing, sizeof(*timing)))
            return b;
    Block *b = translate(vu, pc, timing);
    b->link = *bucket, *bucket = b;
    return b;
}

static bool interpret(Vu *vu, const Step *s, Run *run)
{
    const __m128 signs = _mm_castsi128_ps(_mm_set1_epi32(0x80000000));
    const unsigned words = vu->words - 1;
    unsigned short *vi = vu->vi;
    bool taken = false;
    for (;; s++) {
        __m128 result;
        switch (s->kind) {
#define ONE _mm_set1_ps(*s->b)
#define VEC _mm_load_ps(s->b)
#define A _mm_load_ps(s->a)
#define STORE_PART(to, value) _mm_store_ps(to, _mm_or_ps(_mm_and_ps(*s->mask, value), _mm_andnot_ps(*s->mask, _mm_load_ps(to))))
#define BOTH(name, to, value) \
        case STEP_##name: result = value; _mm_store_ps(to, result); continue; \
        case STEP_##name##_PART: result = value; STORE_PART(to, result); continue;
#define CALCULATE(B, SUFFIX) \
        BOTH(ADD##SUFFIX, s->d, IN_RANGE(_mm_add_ps(A, B))) \
        BOTH(SUB##SUFFIX, s->d, IN_RANGE(_mm_sub_ps(A, B))) \
        BOTH(MUL##SUFFIX, s->d, IN_RANGE(_mm_mul_ps(A, B))) \
        BOTH(MADD##SUFFIX, s->d, IN_RANGE(_mm_add_ps(_mm_load_ps(vu->vf[ACC]), _mm_mul_ps(A, B)))) \
        BOTH(MSUB##SUFFIX, s->d, IN_RANGE(_mm_sub_ps(_mm_load_ps(vu->vf[ACC]), _mm_mul_ps(A, B)))) \
        BOTH(MAX##SUFFIX, s->d, _mm_max_ps(A, B)) \
        BOTH(MINI##SUFFIX, s->d, _mm_min_ps(A, B))
        CALCULATE(ONE, _ONE)
        CALCULATE(VEC, _VEC)
        BOTH(ABS, s->d, _mm_andnot_ps(signs, A))
        BOTH(ITOF, s->d, _mm_mul_ps(_mm_cvtepi32_ps(_mm_load_si128((const __m128i *)s->a)), ONE))
        BOTH(FTOI, s->d, to_int(_mm_mul_ps(A, ONE)))
#define CROSS_PRODUCT _mm_mul_ps(_mm_shuffle_ps(A, A, _MM_SHUFFLE(3, 0, 2, 1)), _mm_shuffle_ps(VEC, VEC, _MM_SHUFFLE(3, 1, 0, 2)))
        BOTH(OPMULA, s->d, IN_RANGE(CROSS_PRODUCT))
        BOTH(OPMSUB, s->d, IN_RANGE(_mm_sub_ps(_mm_load_ps(vu->vf[ACC]), CROSS_PRODUCT)))
        BOTH(LOAD, s->d, _mm_load_ps(vu->data[(vi[s->s] + s->n) & words]))
        BOTH(STORE, vu->data[(vi[s->t] + s->n) & words], A)
        BOTH(MOVE, s->d, A)
        BOTH(TURN, s->d, _mm_shuffle_ps(A, A, _MM_SHUFFLE(0, 3, 2, 1)))
        case STEP_LOAD_NEXT: case STEP_LOAD_NEXT_PART: {
            if (s->n < 0 && s->s)
                vi[s->s]--;
            result = _mm_load_ps(vu->data[vi[s->s] & words]);
            STORE_PART(s->d, result);
            if (s->n > 0 && s->s)
                vi[s->s]++;
            continue;
        }
        case STEP_STORE_NEXT: case STEP_STORE_NEXT_PART: {
            if (s->n < 0 && s->t)
                vi[s->t]--;
            STORE_PART(vu->data[vi[s->t] & words], A);
            if (s->n > 0 && s->t)
                vi[s->t]++;
            continue;
        }
        case STEP_CLIP: run->clip_now = run->clip[run->clips++ & 7] = clip(run->clip_now, A, _mm_set1_ps(s->b[3]), vu->keep_all); continue;
        case STEP_MAC:
            run->mac[run->macs & 7].flags = _mm_and_ps(*s->mask, A);
            run->mac[run->macs++ & 7].zero = _mm_and_ps(*s->mask, _mm_cmpeq_ps(A, _mm_setzero_ps()));
            continue;
        case STEP_SET_Q: vu->q = run->q_next; continue;
        case STEP_LOAD_INT: vi[s->t] = ((const unsigned short *)vu->data[(vi[s->s] + s->n) & words])[s->lane]; continue;
        case STEP_STORE_INT: {
            unsigned *p = (unsigned *)vu->data[(vi[s->s] + s->n) & words];
            for (int k = 0; k < 4; k++)
                if (s->lane & 8 >> k)
                    p[k] = vi[s->t];
            continue;
        }
        case STEP_TO_INT: memcpy(&vi[s->t], s->a, 2); continue;
        case STEP_FROM_INT: result = _mm_castsi128_ps(_mm_set1_epi32((short)vi[s->s])); STORE_PART(s->d, result); continue;
        case STEP_DIVIDE: case STEP_DIVIDE_ROOT: run->q_next = divide(*s->a, *s->b, s->kind == STEP_DIVIDE_ROOT); continue;
        case STEP_ROOT: run->q_next = sqrtf(fabsf(*s->b)); continue;
        case STEP_SET_INT: vi[s->t] = s->n; continue;
        case STEP_TOP: vi[s->t] = vu->top; continue;
        case STEP_ITOP: vi[s->t] = vu->itop; continue;
        case STEP_KICK: vu->kick(vu, vi[s->s] & words); continue;
        case STEP_ADD_INT: vi[s->t] = vi[s->s] + s->n; continue;
        case STEP_SUM: vi[s->lane] = vi[s->s] + vi[s->t]; continue;
        case STEP_DIFFERENCE: vi[s->lane] = vi[s->s] - vi[s->t]; continue;
        case STEP_AND: vi[s->lane] = vi[s->s] & vi[s->t]; continue;
        case STEP_OR: vi[s->lane] = vi[s->s] | vi[s->t]; continue;
        case STEP_SET_CLIP: run->clip_now = s->n, run->clip[run->clips++ & 7] = run->clip_now; continue;
        case STEP_TEST_CLIP: vi[1] = (run->clip[(run->clips - s->lane) & 7] & s->n) != 0; continue;
        case STEP_TEST_MAC: vi[s->t] = vi[s->s] & old_flags(run, s->lane); continue;
        case STEP_SET_I: vu->i = s->f; continue;
        case STEP_JUMP: run->target = vi[s->s], taken = true; continue;
        case STEP_IF_EQ: taken = vi[s->s] == vi[s->t]; continue;
        case STEP_IF_NE: taken = vi[s->s] != vi[s->t]; continue;
        case STEP_IF_LT: taken = (short)vi[s->s] < 0; continue;
        case STEP_IF_GT: taken = (short)vi[s->s] > 0; continue;
        case STEP_IF_LE: taken = (short)vi[s->s] <= 0; continue;
        case STEP_IF_GE: taken = (short)vi[s->s] >= 0; continue;
        }
        return taken;                   /* STEP_END */
    }
}

void vu_run(Vu *vu, unsigned at)
{
    static const Timing rested;
    Run run = {.q_next = vu->q};
    unsigned mode = _mm_getcsr();

    if (!vu->program)
        vu->program = find_program(vu);
    _mm_setcsr(0x7F80 | 0x8040);        /* round to zero, no denormals */
    Block *b = find_block(vu, at, &rested);
    for (unsigned count = 0;; count++) {
        if (count > 50000000)
            platform_fail(__FILE__, __LINE__, "microprogram without an end");
        bool taken = b->made ? b->made(vu, &run) : interpret(vu, b->steps, &run);
        unsigned pc = !taken ? b->next_pc : b->moving ? run.target : b->taken_pc;
        if (b->stop) {
            vu->pc = pc & (vu->pairs - 1);
            break;
        }
        Block **next = taken ? &b->taken : &b->next;
        if (!*next || (taken && b->moving && (*next)->pc != (pc & (vu->pairs - 1))))
            *next = find_block(vu, pc, &b->after);
        b = *next;
    }
    vu->q = run.q_next;
    _mm_setcsr(mode);
}

void vu_keep(Keep *k, Vu *vu)
{
    struct VuProgram *programs = vu->programs;      /* known ones stay known */
    keep(k, vu, sizeof(*vu));
    vu->programs = programs, vu->program = NULL;
    keep(k, vu->data, vu->words * sizeof(*vu->data));
    keep(k, vu->code, vu->pairs * sizeof(*vu->code));
}
