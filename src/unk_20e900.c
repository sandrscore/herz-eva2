#include "common.h"

/* Sound-effect ID tables: each scene's script sound numbers map to sound-effect IDs (-1 none).
 * An index out of range opens a debug window when the 0x4000 debug flag is set. */

extern int D_001D3910;                                          /* debug flags */
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C7A0(int win);                             /* wait for a key */
extern void func_0014C610(int win);                             /* window delete */

#define SID_ERROR(msg, id)                                          \
    if (D_001D3910 & 0x4000) {                                      \
        int win_ = func_0014C5D0(0x4000, 0x4000, 0x14, 1, -1);      \
        func_0014C6B0(win_, msg, id);                               \
        func_0014C7A0(win_);                                        \
        func_0014C610(win_);                                        \
    }

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_00178510);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_00178538);

INCLUDE_RODATA("asm/nonmatchings/unk_20e900", D_0020E9B8);

INCLUDE_RODATA("asm/nonmatchings/unk_20e900", D_0020EA18);

/* _SidToSeFree1 */
int func_00178588(unsigned int id)
{
    static const int tbl[34] = {
        0x0, -1, -1, -1, 0x303F, 0xB040, 0x3041, -1,
        0x3043, 0x3044, 0x3045, 0x3046, 0xB047, 0x3048, 0x3049, -1,
        -1, -1, -1, -1, 0x304F, 0x3050, 0x3051, -1,
        -1, -1, -1, 0x3056, 0x3057, 0x3058, 0x3059, 0xB05A,
        0x305B, 0x0,
    };

    if (id >= 34) {
        SID_ERROR("_SidToSeFree1(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree2 */
int func_00178620(unsigned int id)
{
    static const int tbl[14] = {
        0x0, 0x303C, 0x303D, 0x303E, 0xB03F, 0xB040, 0x3041, -1,
        -1, -1, -1, 0xB046, 0x3047, 0x0,
    };

    if (id >= 14) {
        SID_ERROR("_SidToSeFree2(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree3 */
int func_001786B8(unsigned int id)
{
    static const int tbl[28] = {
        0x0, 0x303C, -1, 0x303E, -1, 0x3040, 0x3041, 0x3042,
        0x3043, 0x3044, -1, 0x3046, -1, 0x3048, 0x3049, 0x304A,
        0x304B, 0x304C, 0xB04D, 0x304E, 0x304F, 0xB050, 0x3051, 0x3052,
        0x3053, 0x3054, 0xB055, 0x0,
    };

    if (id >= 28) {
        SID_ERROR("_SidToSeFree3(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree4 */
int func_00178750(unsigned int id)
{
    static const int tbl[20] = {
        0x0, 0xB03C, 0x303D, 0x303E, 0xB03F, 0x3040, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1,
        0x304B, 0x304C, 0x304D, 0x0,
    };

    if (id >= 20) {
        SID_ERROR("_SidToSeFree4(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree5 */
int func_001787E8(unsigned int id)
{
    static const int tbl[16] = {
        0x0, 0xB03C, 0xB03D, 0xB03E, 0xB03F, 0xB040, 0x3041, 0x3042,
        0x3043, 0x3044, 0x3045, 0x3046, 0x3047, 0x3048, 0x3049, 0x0,
    };

    if (id >= 16) {
        SID_ERROR("_SidToSeFree5(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree6 */
int func_00178880(unsigned int id)
{
    static const int tbl[8] = {   /* the bound below is one past the end */
        0x0, 0x303C, 0x303D, 0x303E, 0x303F, 0x3040, 0x3041, 0x3042,
    };

    if (id >= 9) {
        SID_ERROR("_SidToSeFree6(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree7 */
int func_00178918(unsigned int id)
{
    static const int tbl[6] = {   /* the bound below is one past the end */
        0x0, 0x303C, 0x303D, 0x303E, 0x303F, 0xB040,
    };

    if (id >= 7) {
        SID_ERROR("_SidToSeFree7(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree8 */
int func_001789B0(unsigned int id)
{
    static const int tbl[30] = {   /* the bound below is one past the end */
        0x0, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, 0x304A,
        0x304B, 0xB04C, 0x304D, 0x304E, -1, -1, -1, 0x3052,
        0x3053, 0x3054, 0xB055, 0x3056, 0x3057, 0x3058,
    };

    if (id >= 31) {
        SID_ERROR("_SidToSeFree8(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree9 */
int func_00178A48(unsigned int id)
{
    static const int tbl[12] = {
        0x0, -1, -1, -1, -1, -1, -1, 0x3042,
        0x3043, 0xB044, 0x3045, 0x0,
    };

    if (id >= 12) {
        SID_ERROR("_SidToSeFree9(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeFree10 */
int func_00178AE0(unsigned int id)
{
    static const int tbl[26] = {   /* the bound below is one past the end */
        0x0, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, 0x3045, 0x3046, 0x3047, 0x3048, 0x3049, 0x304A,
        -1, -1, -1, 0x304E, 0x304F, 0x3050, 0x3051, 0x3052,
        0x3053, 0x3054,
    };

    if (id >= 27) {
        SID_ERROR("_SidToSeFree10(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle01 */
int func_00178B78(unsigned int id)
{
    static const int tbl[10] = {   /* the bound below is one past the end */
        0x0, -1, -1, 0x303E, -1, -1, -1, 0x3042,
        -1, -1,
    };

    if (id >= 11) {
        SID_ERROR("_SidToSeBattle01(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle03 */
int func_00178C10(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0x303C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeBattle03(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle04 */
int func_00178CA8(unsigned int id)
{
    static const int tbl[4] = {   /* the bound below is one past the end */
        0x0, 0x303C, 0xB03D, 0xB03E,
    };

    if (id >= 5) {
        SID_ERROR("_SidToSeBattle04(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle06 */
int func_00178D40(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0xB03C, 0x303D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeBattle06(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle16 */
int func_00178DD8(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0x303C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeBattle16(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle17 */
int func_00178E70(unsigned int id)
{
    static const int tbl[4] = {   /* the bound below is one past the end */
        0x0, 0x303C, 0x303D, 0x303E,
    };

    if (id >= 5) {
        SID_ERROR("_SidToSeBattle17(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle18 */
int func_00178F08(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0x303C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeBattle18(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle20 */
int func_00178FA0(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0x303C, 0x303D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeBattle20(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle39 */
int func_00179038(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0xB03C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeBattle39(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle57 */
int func_001790D0(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0x303C, 0x303D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeBattle57(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle87 */
int func_00179168(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0x303C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeBattle87(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle91 */
int func_00179200(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0x303C, 0xB03D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeBattle91(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle94 */
int func_00179298(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0x303C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeBattle94(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeBattle95 */
int func_00179330(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0x303C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeBattle95(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeAngel */
int func_001793C8(unsigned int id)
{
    static const int tbl[32] = {
        0x0, 0x303C, 0x303D, 0x303E, 0x303F, 0x3040, 0x3041, 0x3042,
        0x3043, 0x3044, 0x3045, 0x3046, 0x3047, 0x3048, 0x3049, 0x304A,
        0x304B, 0x304C, 0x304D, 0x304E, 0x304F, 0x3050, 0x3051, 0x3052,
        0x3053, 0x3054, 0x3055, 0x3056, 0x3057, 0x3058, 0x3059, 0x0,
    };

    if (id >= 32) {
        SID_ERROR("_SidToSeAngel(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart01 */
int func_00179460(unsigned int id)
{
    static const int tbl[6] = {   /* the bound below is one past the end */
        0x0, 0x303C, 0x303D, 0x303E, 0x303F, 0x3040,
    };

    if (id >= 7) {
        SID_ERROR("_SidToSeStart01(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart02 */
int func_001794F8(unsigned int id)
{
    static const int tbl[10] = {
        0x0, 0x303C, 0x303D, 0x303E, 0xB03F, 0x3040, 0x3041, 0x3042,
        0x3043, 0x0,
    };

    if (id >= 10) {
        SID_ERROR("_SidToSeStart02(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart03 */
int func_00179590(unsigned int id)
{
    static const int tbl[6] = {   /* the bound below is one past the end */
        0x0, 0xB03C, 0x303D, 0xB03E, 0xB03F, 0x3040,
    };

    if (id >= 7) {
        SID_ERROR("_SidToSeStart03(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart04 */
int func_00179628(unsigned int id)
{
    static const int tbl[6] = {
        0x0, 0x303C, 0xB03D, 0xB03E, 0xB03F, 0x0,
    };

    if (id >= 6) {
        SID_ERROR("_SidToSeStart04(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart05 */
int func_001796C0(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0x303C, 0x303D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeStart05(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart06 */
int func_00179758(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0x303C, 0x303D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeStart06(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart09 */
int func_001797F0(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0x303C, 0x303D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeStart09(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart10 */
int func_00179888(unsigned int id)
{
    static const int tbl[2] = {   /* the bound below is one past the end */
        0x0, 0x303C,
    };

    if (id >= 3) {
        SID_ERROR("_SidToSeStart10(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeStart11 */
int func_00179920(unsigned int id)
{
    static const int tbl[4] = {
        0x0, 0xB03C, 0x303D, 0x0,
    };

    if (id >= 4) {
        SID_ERROR("_SidToSeStart11(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeEnd1 */
int func_001799B8(unsigned int id)
{
    static const int tbl[16] = {   /* the bound below is one past the end */
        0x0, 0x903C, 0x103D, 0x103E, 0x103F, 0x1040, 0x1041, 0x1042,
        0x1043, 0x9044, 0x1045, 0x1046, 0x1047, 0x9048, 0x1049, 0x104A,
    };

    if (id >= 17) {
        SID_ERROR("_SidToSeEnd1(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeEnd2 */
int func_00179A50(unsigned int id)
{
    static const int tbl[14] = {
        0x0, 0x103C, 0x903D, 0x903E, 0x103F, 0x9040, 0x1041, 0x1042,
        0x1043, 0x1044, 0x1045, 0x1046, 0x1047, 0x0,
    };

    if (id >= 14) {
        SID_ERROR("_SidToSeEnd2(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeEnd3 */
int func_00179AE8(unsigned int id)
{
    static const int tbl[4] = {   /* the bound below is one past the end */
        0x0, 0x903C, 0x103D, 0x103E,
    };

    if (id >= 5) {
        SID_ERROR("_SidToSeEnd3(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

/* _SidToSeEnd4 */
int func_00179B80(unsigned int id)
{
    static const int tbl[14] = {   /* the bound below is one past the end */
        0x0, 0x103C, 0x103D, 0x903E, 0x103F, 0x1040, 0x1041, 0x1042,
        0x1043, 0x1044, 0x1045, 0x1046, 0x1047, 0x9048,
    };

    if (id >= 15) {
        SID_ERROR("_SidToSeEnd4(%d)インデックスエラー\n", id);
        return -1;
    }
    return tbl[id];
}

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_00179C18);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_00179D78);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_00179ED0);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_00179FE0);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A080);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A0E0);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A120);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A260);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A2B8);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A300);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A418);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A448);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A488);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A4B0);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A4D8);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A500);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A528);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A550);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A5B8);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_0017A5D0);
