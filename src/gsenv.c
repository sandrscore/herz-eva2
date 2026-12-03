#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

/* GS drawing environment: one 64-bit register value per slot and a mask of the slots set.
 * The setters pack Sony's register layouts (named per slot from the packing). */
typedef unsigned long u_long;       /* EE: 64-bit */

typedef struct GsEnv {
    u_long mask;                    /* +0x00 bit per slot below */
    u_long frame;                   /* +0x08 1: FRAME */
    u_long zbuf;                    /* +0x10 2: ZBUF */
    u_long tex0;                    /* +0x18 4: TEX0 */
    u_long tex1;                    /* +0x20 8: TEX1 */
    u_long fogcol;                  /* +0x28 0x10: FOGCOL */
    u_long miptbp1;                 /* +0x30 0x20: MIPTBP1 */
    u_long miptbp2;                 /* +0x38 0x40: MIPTBP2 or TEXA */
    u_long clamp;                   /* +0x40 0x80: CLAMP or PRMODE */
    u_long test;                    /* +0x48 0x100: TEST */
    u_long alpha;                   /* +0x50 0x200: ALPHA */
    u_long xyoffset;                /* +0x58 0x400: XYOFFSET */
    u_long scissor;                 /* +0x60 0x800: SCISSOR */
    u_long r68;                     /* +0x68 0x1000 */
} GsEnv;

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F228);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F408);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F500);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F578);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F660);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F768);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F7E8);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013F8D8);

void func_0013F9C8(GsEnv *env, int a, int b, int c, int d, int fix)
{
    env->alpha = (u_long)a | ((u_long)b << 2) | ((u_long)c << 4) | ((u_long)d << 6) | ((u_long)fix << 32);
    env->mask |= 0x200;
}

void func_0013FA00(GsEnv *env, int wms, int wmt, int minu, int maxu, int minv, int maxv)
{
    env->mask |= 0x80;
    env->clamp = (u_long)wms | ((u_long)wmt << 2) | ((u_long)minu << 4) | ((u_long)maxu << 14) |
        ((u_long)minv << 24) | ((u_long)maxv << 34);
}

void func_0013FA40(GsEnv *env, u_long v)
{
    env->r68 = v;
    env->mask |= 0x1000;
}

void func_0013FA58(GsEnv *env, int tbp1, int tbw1, int tbp2, int tbw2, int tbp3, int tbw3)
{
    env->mask |= 0x20;
    env->miptbp1 = (u_long)tbp1 | ((u_long)tbw1 << 14) | ((u_long)tbp2 << 20) | ((u_long)tbw2 << 34) |
        ((u_long)tbp3 << 40) | ((u_long)tbw3 << 54);
}

void func_0013FA98(GsEnv *env, int tbp4, int tbw4, int tbp5, int tbw5, int tbp6, int tbw6)
{
    env->mask |= 0x40;
    env->miptbp2 = (u_long)tbp4 | ((u_long)tbw4 << 14) | ((u_long)tbp5 << 20) | ((u_long)tbw5 << 34) |
        ((u_long)tbp6 << 40) | ((u_long)tbw6 << 54);
}

void func_0013FAD8(GsEnv *env, int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    env->mask |= 0x100;
    env->test = (u_long)ate | ((u_long)atst << 1) | ((u_long)aref << 4) | ((u_long)afail << 12) |
        ((u_long)date << 14) | ((u_long)datm << 15) | ((u_long)zte << 16) | ((u_long)ztst << 17);
}

void func_0013FB30(GsEnv *env, int tbp0, int tbw, int psm, int tw, int th, int tcc, int tfx, int cbp,
                   int cpsm, int csm, int csa, int cld)
{
    env->mask |= 4;
    env->tex0 = (u_long)tbp0 | ((u_long)tbw << 14) | ((u_long)psm << 20) | ((u_long)tw << 26) |
        ((u_long)th << 30) | ((u_long)tcc << 34) | ((u_long)tfx << 35) | ((u_long)cbp << 37) |
        ((u_long)cpsm << 51) | ((u_long)csm << 55) | ((u_long)csa << 56) | ((u_long)cld << 61);
}

void func_0013FBB8(GsEnv *env, int lcm, int mxl, int mmag, int mmin, int mtba, int l, int k)
{
    env->tex1 = (u_long)lcm | ((u_long)mxl << 2) | ((u_long)mmag << 5) | ((u_long)mmin << 6) |
        ((u_long)mtba << 9) | ((u_long)l << 19) | ((u_long)k << 32);
    env->mask |= 8;
}

void func_0013FC00(GsEnv *env, int ofx, int ofy)
{
    env->xyoffset = (u_long)ofx | ((u_long)ofy << 32);
    env->mask |= 0x400;
}

void func_0013FC20(GsEnv *env, int zbp, int psm, int zmsk)
{
    env->zbuf = (u_long)zbp | ((u_long)psm << 24) | ((u_long)zmsk << 32);
    env->mask |= 2;
}

void func_0013FC48(GsEnv *env, u_long v)
{
    env->frame = v;
    env->mask |= 1;
}

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013FC60);

void func_0013FD30(GsEnv *env, u_long v)
{
    env->tex0 = v;
    env->mask |= 4;
}

void func_0013FD48(GsEnv *env, int v)
{
    env->tex1 = (u_long)v << 56;
    env->mask |= 8;
}

void func_0013FD68(GsEnv *env, int fcr, int fcg, int fcb)
{
    env->mask |= 0x10;
    env->fogcol = (u_long)fcr | ((u_long)fcg << 8) | ((u_long)fcb << 16);
}

void func_0013FD90(GsEnv *env, u_long v)
{
    env->miptbp1 = v;
    env->mask |= 0x20;
}

void func_0013FDA8(GsEnv *env, int iip, int tme, int fge, int abe, int aa1, int fst, int ctxt, int fix)
{
    env->mask |= 0x80;
    env->clamp = ((u_long)iip << 3) | ((u_long)tme << 4) | ((u_long)fge << 5) | ((u_long)abe << 6) |
        ((u_long)aa1 << 7) | ((u_long)fst << 8) | ((u_long)ctxt << 9) | ((u_long)fix << 10);
}

void func_0013FE00(GsEnv *env, u_long v)
{
    env->test = v;
    env->mask |= 0x100;
}

void func_0013FE18(GsEnv *env, int ta0, int aem, int ta1)
{
    env->miptbp2 = (u_long)ta0 | ((u_long)aem << 15) | ((u_long)ta1 << 32);
    env->mask |= 0x40;
}

void func_0013FE40(GsEnv *env, int scax0, int scax1, int scay0, int scay1)
{
    env->scissor = (u_long)scax0 | ((u_long)scax1 << 16) | ((u_long)scay0 << 32) | ((u_long)scay1 << 48);
    env->mask |= 0x800;
}

void func_0013FE70(GsEnv *env, int fbp, int unused, int fbw, int psm, int fbmsk)
{
    env->mask |= 1;
    env->frame = (u_long)fbp | ((u_long)fbw << 16) | ((u_long)psm << 24) | ((u_long)fbmsk << 32);
}

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013FEA0);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013FF00);

INCLUDE_ASM("asm/nonmatchings/gsenv", func_0013FFC8);
