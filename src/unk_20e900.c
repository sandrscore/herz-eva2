#include "common.h"

typedef struct SndSlot {
    int handle;                     /* -1 when free */
    int sid;
} SndSlot;

/* The scene sound manager. */
typedef struct SndMgr {
    unsigned int mode;              /* +0x00 0 free events, 1 battle, 7 angel, 8 start... */
    int scene;                      /* +0x04 */
    int handle;                     /* +0x08 bank handle */
    int bank;                       /* +0x0C sound bank, 0 when none */
    int (*sid)(unsigned int id);    /* +0x10 the scene's ID table */
    SndSlot slot[4];                /* +0x14 */
} SndMgr;

extern SndMgr D_0031E750;

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void func_0010FA30(void);
extern int func_0010FA88(void);
extern void func_0010F818(int bank);
extern void func_0010F9E8(void);
extern int func_0010FBB0(int se);                               /* play a sound effect */
extern void func_001101D0(int bank);
extern void func_001783B0(int sid, int handle);
extern void func_001783F8(int sid);
extern void func_00178478(void);
extern void func_00110600(void);
extern void func_00110708(void);
extern void func_00110780(void);
extern void func_00110848(void);
extern void func_00110A88(void);
extern void func_001109B0(int vol);
extern int func_00114A30(const char *name);
int func_00178588(unsigned int id);
int func_00178620(unsigned int id);
int func_001786B8(unsigned int id);
int func_00178750(unsigned int id);
int func_001787E8(unsigned int id);
int func_00178880(unsigned int id);
int func_00178918(unsigned int id);
int func_001789B0(unsigned int id);
int func_00178A48(unsigned int id);
int func_00178AE0(unsigned int id);
int func_00178B78(unsigned int id);
int func_00178C10(unsigned int id);
int func_00178CA8(unsigned int id);
int func_00178D40(unsigned int id);
int func_00178DD8(unsigned int id);
int func_00178E70(unsigned int id);
int func_00178F08(unsigned int id);
int func_00178FA0(unsigned int id);
int func_00179038(unsigned int id);
int func_001790D0(unsigned int id);
int func_00179168(unsigned int id);
int func_00179200(unsigned int id);
int func_00179298(unsigned int id);
int func_00179330(unsigned int id);
int func_001793C8(unsigned int id);
int func_00179460(unsigned int id);
int func_001794F8(unsigned int id);
int func_00179590(unsigned int id);
int func_00179628(unsigned int id);
int func_001796C0(unsigned int id);
int func_00179758(unsigned int id);
int func_001797F0(unsigned int id);
int func_00179888(unsigned int id);
int func_00179920(unsigned int id);
int func_001799B8(unsigned int id);
int func_00179A50(unsigned int id);
int func_00179AE8(unsigned int id);
int func_00179B80(unsigned int id);
void func_0017A448(void);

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

/* Common sound IDs 1000..1022. */
int func_00178510(int id)
{
    static const int tbl[23] = {
        -1, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x8041, 0x8042,
        0x43, 0x44, 0x45, 0x46, 0x8047, 0x8048, 0x4000, 0x49,
        0x4A, 0x4B, 0x4C, 0x4D, 0x106B, 0x4F, 0x8050,
    };
    int se = -1;

    id -= 1000;
    if ((unsigned int)id < 23)
        se = tbl[id];
    return se;
}

#ifdef NON_MATCHING /* the original tests mode < 7 and mode != 0 separately and places the lookup after the return */
/* Sound IDs 2000..2001 in modes 1..6. */
int func_00178538(int id)
{
    static const int tbl[2] = { -1, 0x9072 };
    int se;

    if (D_0031E750.mode < 7) {
        if (D_0031E750.mode != 0) {
            se = -1;
            id -= 2000;
            if ((unsigned int)id < 2)
                se = tbl[id];
            return se;
        }
    }
    return -1;
}
#else
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 8\n# EVA2-ASM-END\n");
INCLUDE_RODATA("asm/nonmatchings/unk_20e900", D_0020EA18);

INCLUDE_ASM("asm/nonmatchings/unk_20e900", func_00178538);
#endif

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

/* Free events: the table and bank for the scene. */
void func_00179C18(void)
{
    int s = D_0031E750.scene;

    if (s >= 3 && s <= 14) {
        D_0031E750.bank = 14;
        D_0031E750.sid = func_00178588;
    } else if (s >= 30 && s <= 36) {
        D_0031E750.bank = 15;
        D_0031E750.sid = func_00178620;
    } else if (s == 42) {
        func_0010FA30();
        D_0031E750.bank = 16;
        D_0031E750.sid = func_001786B8;
    } else if (s >= 44 && s <= 48) {
        D_0031E750.bank = 17;
        D_0031E750.sid = func_00178750;
    } else if (s >= 72 && s <= 94) {
        D_0031E750.bank = 18;
        D_0031E750.sid = func_001787E8;
    } else if (s == 2) {
        D_0031E750.bank = 19;
        D_0031E750.sid = func_00178880;
    } else if (s == 49) {
        D_0031E750.bank = 20;
        D_0031E750.sid = func_00178918;
    } else if (s >= 15 && s <= 29) {
        D_0031E750.bank = 21;
        D_0031E750.sid = func_001789B0;
    } else if (s >= 37 && s <= 41) {
        D_0031E750.bank = 22;
        D_0031E750.sid = func_00178A48;
    } else if (s >= 50 && s <= 71) {
        D_0031E750.bank = 23;
        D_0031E750.sid = func_00178AE0;
    }
}

/* Battles. */
void func_00179D78(void)
{
    switch (D_0031E750.scene) {
    case 3:
        D_0031E750.bank = 0x19;
        D_0031E750.sid = func_00178C10;
        break;
    case 4:
        D_0031E750.bank = 0x1A;
        D_0031E750.sid = func_00178CA8;
        break;
    case 6:
        D_0031E750.bank = 0x1B;
        D_0031E750.sid = func_00178D40;
        break;
    case 16:
    case 92:
        D_0031E750.bank = 0x1C;
        D_0031E750.sid = func_00178DD8;
        break;
    case 17:
        D_0031E750.bank = 0x1D;
        D_0031E750.sid = func_00178E70;
        break;
    case 18:
        D_0031E750.bank = 0x1E;
        D_0031E750.sid = func_00178F08;
        break;
    case 20:
        D_0031E750.bank = 0x1F;
        D_0031E750.sid = func_00178FA0;
        break;
    case 39:
        D_0031E750.bank = 0x20;
        D_0031E750.sid = func_00179038;
        break;
    case 87:
        D_0031E750.bank = 0x22;
        D_0031E750.sid = func_00179168;
        break;
    case 91:
        D_0031E750.bank = 0x23;
        D_0031E750.sid = func_00179200;
        break;
    case 94:
        D_0031E750.bank = 0x24;
        D_0031E750.sid = func_00179298;
        break;
    case 95:
        D_0031E750.bank = 0x25;
        D_0031E750.sid = func_00179330;
        break;
    }
}

/* Starts. */
void func_00179ED0(void)
{
    switch (D_0031E750.scene) {
    case 1:
        D_0031E750.bank = 0x27;
        D_0031E750.sid = func_00179460;
        break;
    case 2:
        D_0031E750.bank = 0x28;
        D_0031E750.sid = func_001794F8;
        break;
    case 3:
        D_0031E750.bank = 0x29;
        D_0031E750.sid = func_00179590;
        break;
    case 4:
        D_0031E750.bank = 0x2A;
        D_0031E750.sid = func_00179628;
        break;
    case 5:
        D_0031E750.bank = 0x2B;
        D_0031E750.sid = func_001796C0;
        break;
    case 6:
        D_0031E750.bank = 0x2C;
        D_0031E750.sid = func_00179758;
        break;
    case 9:
        D_0031E750.bank = 0x2F;
        D_0031E750.sid = func_001797F0;
        break;
    case 10:
        D_0031E750.bank = 0x30;
        D_0031E750.sid = func_00179888;
        break;
    case 11:
        D_0031E750.bank = 0x31;
        D_0031E750.sid = func_00179920;
        break;
    }
}

void func_00179FE0(void)
{
    switch (D_0031E750.scene) {
    case 1:
        D_0031E750.bank = 0x32;
        D_0031E750.sid = func_001799B8;
        break;
    case 2:
        D_0031E750.bank = 0x33;
        D_0031E750.sid = func_00179A50;
        break;
    case 3:
        D_0031E750.bank = 0x34;
        D_0031E750.sid = func_00179AE8;
        break;
    case 4:
        D_0031E750.bank = 0x35;
        D_0031E750.sid = func_00179B80;
        break;
    }
}

void func_0017A080(void)
{
    int i;

    func_001BD148(&D_0031E750, 0, sizeof(D_0031E750));
    for (i = 0; i < 4; i++)
        D_0031E750.slot[i].handle = -1;
}

void func_0017A0E0(void)
{
    int i;

    for (i = 0; i < 4; i++)
        D_0031E750.slot[i].handle = -1;
}

/* Sets up the sounds for a scene and loads its bank. */
void func_0017A120(unsigned int mode, int scene)
{
    func_0017A080();
    D_0031E750.mode = mode;
    D_0031E750.scene = scene;
    switch (mode) {
    case 0:
        func_00179C18();
        break;
    case 5:
        D_0031E750.bank = 0x18;
        D_0031E750.sid = func_00178B78;
        break;
    case 1:
        func_00179D78();
        break;
    case 6:
        D_0031E750.bank = 0x26;
        D_0031E750.sid = func_001793C8;
        break;
    case 7:
        func_00179ED0();
        break;
    case 8:
        func_00179FE0();
        break;
    case 4:
        if (D_0031E750.scene == 57) {
            D_0031E750.sid = func_001790D0;
            D_0031E750.bank = 0x21;
        }
        break;
    }
    if (D_0031E750.bank > 0) {
        D_0031E750.handle = func_0010FA88();
        func_0010F818(D_0031E750.bank);
    }
}

/* Stops the scene's sounds and frees its bank. */
void func_0017A260(void)
{
    func_0017A448();
    if (D_0031E750.bank > 0) {
        func_0010F9E8();
        func_0010F818(D_0031E750.handle);
    }
}

int func_0017A2B8(int sid)
{
    int se = func_00178510(sid);

    if (se == -1)
        se = func_00178538(sid);
    return se;
}

/* Plays script sound sid. */
void func_0017A300(int sid)
{
    int se = func_0017A2B8(sid);
    int h;

    if (se != -1) {
        h = func_0010FBB0(se);
        func_001433A8("sid = %d, se = %x, handle = %d, SE_IDGET = %x\n", sid, se, h, 0x8000);
        if (se & 0x8000)
            func_001783B0(sid, h);
    } else if (D_0031E750.bank > 0) {
        se = D_0031E750.sid(sid);
        if (se <= 0)
            func_001433A8("イベント ＳＥ再生失敗(id = %d)\n", sid);
        h = func_0010FBB0(se);
        func_001433A8("sid = %d, se = %x, handle = %d, SE_IDGET = %x\n", sid, se, h, 0x8000);
        if (se & 0x8000)
            func_001783B0(sid, h);
        do { } while (0);
    }
}

void func_0017A418(int sid)
{
    if (sid == -1) {
        func_0017A448();
        return;
    }
    func_001783F8(sid);
}

void func_0017A448(void)
{
    func_00178478();
    if (D_0031E750.bank > 0)
        func_001101D0(D_0031E750.bank);
}

void func_0017A488(void)
{
    func_00110600();
    func_001109B0(0x7F);
    func_00110780();
}

void func_0017A4B0(void)
{
    func_00110848();
    func_00110708();
    func_001109B0(0x7F);
}

void func_0017A4D8(void)
{
    func_00110A88();
    func_00110708();
    func_001109B0(0x7F);
}

/* The next character of Shift-JIS text s. */
char *func_0017A500(const char *s)
{
    if (*s == 0)
        return (char *)s;
    return (char *)(*s >= 0 ? s + 1 : s + 2);
}

/* The character code at s (two bytes for a Shift-JIS lead byte). */
unsigned short func_0017A528(const char *s)
{
    if (*s >= 0)
        return (unsigned char)s[0];
    return (unsigned char)s[1] | (unsigned char)s[0] << 8;
}

/* The first character c in s, or NULL. */
char *func_0017A550(const char *s, unsigned short c)
{
    while (*s) {
        if (func_0017A528(s) == c)
            return (char *)s;
        s = func_0017A500(s);
    }
    return 0;
}

void func_0017A5B8(short *p, short a, short b, short c, short d)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}

/* Whether a file called name exists (names of 32 bytes or more do not). */
int func_0017A5D0(const char *name)
{
    int r = 0;

    if (func_001BE7EC(name) < 32)
        r = func_00114A30(name) > 0;
    return r;
}
