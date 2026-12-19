#include "common.h"
#include "fmmap.h"

/* How people move: which motion follows the one that plays. A motion's number is its kind times
   0x10; the top byte is the part (start, loop, end...). */
#define Arraysize(t) ((int)(sizeof(t) / sizeof(t[0])))
#define KIND(motion) (((motion) & 0xFFFFFF) >> 4)

#define STAND 0x30

/* What a person holds: fvchara.c. */
typedef struct MotionSlot {
    int thing;
    char pad4[0x18];
} MotionSlot;

typedef struct CharaEnv {
    char pad0[0x574];
    MotionSlot slot[3];
    char pad5C8[0xA8];
} CharaEnv;

typedef void MotionCtrl(int cid, int motion, int now, int reason);
typedef int MotionCond(int cid, int from, int state);

typedef struct MotionParam {
    unsigned short ctrl;            /* what follows it: control[] */
    unsigned char check;            /* +0x02 control it every frame */
    unsigned char relax;            /* +0x03 blend out of it */
    unsigned char pose;             /* +0x04 sitting, lying...: blend when it changes */
    unsigned char idle;             /* +0x05 one of the idle motions */
    unsigned char speed;            /* +0x06 speedproc[] */
    unsigned char x7;
    unsigned char x8;
} MotionParam;

/* What follows when a motion has several parts. */
struct MotionTransit {
    unsigned char **next;           /* [part playing][part wanted] */
    MotionCond **cond;
    int *motion;
    unsigned short count;
    unsigned char first;            /* +0x0E when another motion plays */
    unsigned char last;             /* +0x0F when another is wanted */
};

extern float func_free_01F6D400(int cid, unsigned int kind);
extern void func_free_01F66318(int cid, int motion);
extern void func_free_01F66338(int cid, int motion, int blend);
float func_free_01F47308(int cid, int motion);
float func_free_01F47330(int cid, int motion);
void func_free_01F47458(int cid, int motion, int now, int reason);
void func_free_01F47460(int cid, int motion, int now, int reason);
void fm_motion_ctrl_once(int cid, int motion, int now, int reason);
void fm_motion_ctrl_relax(int cid, int motion, int now, int reason);
void func_free_01F47DE8(int cid, int motion, int now, int reason);
void fm_motion_ctrl_once_marker(int cid, int motion, int now, int reason);
void fm_motion_ctrl_talk(int cid, int motion, int now, int reason);
void fm_motion_ctrl_cause1(int cid, int motion, int now, int reason);
void func_free_01F47EB8(int cid, int motion, int now, int reason);
void func_free_01F480C8(int cid, int motion, int now, int reason);
void func_free_01F48198(int cid, int motion, int now, int reason);
void func_free_01F482D8(int cid, int motion, int now, int reason);
void func_free_01F48358(int cid, int motion, int now, int reason);
void func_free_01F48388(int cid, int motion, int now, int reason);
void func_free_01F48328(int cid, int motion, int now, int reason);
void fm_motion_ctrl_relaxonly(int cid, int motion, int now, int reason);
void func_free_01F483F8(int cid, int motion, int now, int reason);
void fm_motion_ctrl_satis(int cid, int motion, int now, int reason);
void func_free_01F48428(int cid, int motion, int now, int reason);
void func_free_01F484E8(int cid, int motion, int now, int reason);
void func_free_01F48458(int cid, int motion, int now, int reason);
void func_free_01F48488(int cid, int motion, int now, int reason);
void func_free_01F48278(int cid, int motion, int now, int reason);
void func_free_01F482A8(int cid, int motion, int now, int reason);
void func_free_01F484B8(int cid, int motion, int now, int reason);
void func_free_01F48518(int cid, int motion, int now, int reason);
void func_free_01F48548(int cid, int motion, int now, int reason);
void func_free_01F48578(int cid, int motion, int now, int reason);
void func_free_01F485A8(int cid, int motion, int now, int reason);
void func_free_01F485D8(int cid, int motion, int now, int reason);
void func_free_01F48608(int cid, int motion, int now, int reason);
void func_free_01F48638(int cid, int motion, int now, int reason);
void func_free_01F48668(int cid, int motion, int now, int reason);
void func_free_01F48698(int cid, int motion, int now, int reason);
int func_free_01F47BA0(int cid, int motion);
int func_free_01F481E8(int cid, int a, int b);
void func_free_01F486C8(int cid, int *list, int motion, int now, int reason);
int func_free_01F481C8(int cid, int from, int state);
int func_free_01F48308(int cid, int from, int state);
int func_free_01F488D8(int cid, int from, int state);

static MotionCtrl *control[] = {
    func_free_01F47458,    /* 0x00 */
    func_free_01F47460,
    fm_motion_ctrl_once,
    fm_motion_ctrl_relax,
    func_free_01F47DE8,
    fm_motion_ctrl_once_marker,    /* 0x05 */
    fm_motion_ctrl_talk,
    fm_motion_ctrl_cause1,
    func_free_01F47EB8,
    func_free_01F480C8,
    func_free_01F48198,    /* 0x0A */
    func_free_01F482D8,
    func_free_01F48358,
    func_free_01F48388,
    func_free_01F48328,
    func_free_01F48328,    /* 0x0F */
    fm_motion_ctrl_relaxonly,
    func_free_01F483F8,
    fm_motion_ctrl_satis,
    func_free_01F48428,
    func_free_01F484E8,    /* 0x14 */
    func_free_01F48458,
    func_free_01F48488,
    func_free_01F48278,
    func_free_01F482A8,
    func_free_01F484B8,    /* 0x19 */
    func_free_01F48518,
    func_free_01F48548,
    func_free_01F48578,
    func_free_01F485A8,
    func_free_01F485D8,    /* 0x1E */
    func_free_01F48608,
    func_free_01F48638,
    func_free_01F48668,
    func_free_01F48698,
};

static float (*speedproc[])(int cid, int motion) = { func_free_01F47308, func_free_01F47330 };

static MotionParam mtnparamlist[] = {
    { 0x00, 0, 0, 0, 0, 0, 0, 1 },   /* 0x000 */
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x03, 1, 0, 1, 0, 0, 0, 1 },
    { 0x03, 1, 0, 1, 0, 0, 0, 1 },   /* 0x040 */
    { 0x03, 1, 0, 1, 0, 0, 0, 1 },
    { 0x03, 1, 0, 2, 0, 0, 0, 1 },
    { 0x03, 1, 0, 2, 0, 0, 0, 1 },
    { 0x04, 0, 0, 0, 1, 0, 0, 0 },   /* 0x080 */
    { 0x08, 0, 0, 0, 1, 0, 0, 0 },
    { 0x04, 0, 0, 0, 1, 0, 0, 0 },
    { 0x08, 0, 0, 0, 1, 0, 0, 0 },
    { 0x01, 0, 0, 0, 2, 0, 0, 0 },   /* 0x0C0 */
    { 0x01, 0, 0, 0, 2, 0, 0, 0 },
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },   /* 0x100 */
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },   /* 0x140 */
    { 0x12, 0, 0, 0, 0, 0, 0, 1 },
    { 0x12, 0, 0, 0, 0, 0, 0, 1 },
    { 0x12, 0, 0, 0, 0, 0, 0, 1 },
    { 0x12, 0, 0, 0, 0, 0, 0, 1 },   /* 0x180 */
    { 0x12, 0, 0, 0, 0, 0, 0, 1 },
    { 0x13, 1, 0, 0, 0, 0, 0, 1 },
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },   /* 0x1C0 */
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },
    { 0x1B, 1, 0, 0, 0, 0, 0, 1 },
    { 0x1C, 1, 0, 0, 0, 0, 0, 1 },
    { 0x1D, 1, 0, 0, 0, 0, 0, 1 },   /* 0x200 */
    { 0x1E, 1, 0, 0, 0, 0, 0, 1 },
    { 0x1F, 1, 0, 0, 0, 0, 0, 1 },
    { 0x20, 1, 0, 0, 0, 0, 0, 1 },
    { 0x21, 1, 0, 0, 0, 0, 0, 1 },   /* 0x240 */
    { 0x22, 1, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },   /* 0x280 */
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },   /* 0x2C0 */
    { 0x0D, 1, 0, 0, 0, 0, 1, 1 },
    { 0x01, 0, 0, 0, 0, 0, 1, 1 },
    { 0x01, 0, 0, 0, 0, 0, 1, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },   /* 0x300 */
    { 0x0A, 1, 0, 0, 0, 0, 1, 1 },
    { 0x01, 0, 0, 0, 0, 0, 1, 1 },
    { 0x14, 1, 0, 0, 0, 0, 1, 1 },
    { 0x0A, 1, 0, 0, 0, 0, 1, 1 },   /* 0x340 */
    { 0x19, 1, 0, 0, 0, 0, 1, 1 },
    { 0x0B, 1, 0, 0, 0, 0, 1, 1 },
    { 0x07, 0, 0, 0, 0, 0, 1, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },   /* 0x380 */
    { 0x0B, 1, 0, 0, 0, 1, 1, 1 },
    { 0x0A, 1, 0, 0, 0, 1, 1, 1 },
    { 0x15, 1, 0, 0, 0, 0, 0, 1 },
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },   /* 0x3C0 */
    { 0x0E, 1, 0, 0, 0, 0, 0, 1 },
    { 0x0F, 1, 0, 0, 0, 0, 0, 1 },
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },   /* 0x400 */
    { 0x0C, 1, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },   /* 0x440 */
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },
    { 0x01, 0, 0, 0, 0, 0, 0, 1 },   /* 0x480 */
    { 0x01, 0, 0, 0, 3, 0, 0, 1 },
    { 0x01, 0, 0, 0, 3, 0, 0, 1 },
    { 0x05, 0, 0, 0, 1, 0, 0, 1 },
    { 0x05, 0, 0, 0, 1, 0, 0, 1 },   /* 0x4C0 */
    { 0x05, 0, 0, 0, 1, 0, 0, 1 },
    { 0x05, 0, 0, 0, 1, 0, 0, 1 },
    { 0x01, 0, 0, 0, 3, 0, 0, 1 },
    { 0x01, 0, 0, 0, 3, 0, 0, 1 },   /* 0x500 */
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },
    { 0x11, 1, 0, 0, 0, 0, 0, 1 },
    { 0x14, 1, 0, 0, 0, 0, 1, 1 },
    { 0x01, 0, 0, 0, 0, 0, 1, 1 },   /* 0x540 */
    { 0x0B, 1, 0, 0, 0, 1, 1, 1 },
    { 0x0A, 1, 0, 0, 0, 1, 1, 1 },
    { 0x16, 1, 0, 0, 0, 0, 0, 1 },
    { 0x17, 1, 0, 0, 0, 0, 1, 1 },   /* 0x580 */
    { 0x18, 1, 0, 0, 0, 0, 1, 1 },
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },
    { 0x00, 0, 0, 0, 0, 0, 0, 1 },
    { 0x00, 0, 0, 0, 0, 0, 0, 1 },   /* 0x5C0 */
    { 0x00, 0, 0, 0, 0, 0, 0, 1 },
    { 0x00, 0, 0, 0, 0, 0, 0, 1 },
    { 0x00, 0, 0, 0, 0, 0, 0, 1 },
    { 0x10, 0, 0, 0, 0, 0, 0, 1 },   /* 0x600 */
    { 0x17, 1, 0, 0, 0, 0, 1, 1 },
    { 0x18, 1, 0, 0, 0, 0, 1, 1 },
    { 0x00, 0, 0, 0, 0, 0, 0, 1 },
    { 0x18, 1, 0, 0, 0, 0, 1, 1 },   /* 0x640 */
    { 0x06, 0, 1, 0, 0, 0, 0, 1 },
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },
    { 0x02, 0, 0, 0, 0, 0, 0, 1 },
};

/* Idle motions: the less of something one has, the more likely. */
static int (*idlevalue[])(int cid) = {
    func_001599E8, func_00159970, func_00159880, func_001598F8, func_00159A60,
};
static short idlemotion[] = { 0x190, 0x150, 0x160, 0x180, 0x170 };
static short idlebody[] = { 0x40, 0x50 };
static unsigned char idlecount[CP_MAX] = { 0 };
static int idleblend[] = { 0, 0x5D, 0x5F, 0 };

/* Where the arms reach. */
static int asuka_motion[] = { 4, 5, 0 };
static float asuka_reach[] = { 0.0f, 0.0f, 0.45999998f, 1.0f };
static int misato_motion[] = { 4, 0, 0 };
static float misato_reach[] = { 0.0f, 0.0f, 0.61f, 1.0f };
static int maya_motion[] = { 4, 0, 0 };
static float maya_reach[] = { 0.0f, 0.0f, 0.5f, 1.0f };
static int reach_angle[] = { 0, 0x4000, -0x4000 };

static unsigned char walk1_0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned char walk1_1[] = { 1, 1, 2, 2, 4, 5, 5, 5, 5, 5, 10, 10, 10, 10, 10, 10 };
static unsigned char walk1_2[] = { 1, 1, 3, 3, 4, 5, 5, 5, 5, 5, 10, 10, 10, 10, 10, 10 };
static unsigned char walk1_3[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 5, 10, 10, 10, 10, 10, 10 };
static unsigned char walk1_4[] = { 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16 };
static unsigned char walk1_5[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9, 9, 9, 9, 9, 9, 9 };
static unsigned char walk1_6[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9, 9, 9, 9, 9, 9, 9 };
static unsigned char walk1_7[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9, 9, 9, 9, 9, 9, 9 };
static unsigned char walk1_8[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9, 9, 9, 9, 9, 9, 9 };
static unsigned char walk1_9[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 1, 10, 10, 10, 10, 10, 10 };
static unsigned char walk1_10[] = { 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 11, 11, 12, 12, 14, 11 };
static unsigned char walk1_11[] = { 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 11, 11, 12, 12, 14, 11 };
static unsigned char walk1_12[] = { 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 11, 11, 13, 13, 14, 11 };
static unsigned char walk1_13[] = { 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 11, 11, 13, 13, 14, 11 };
static unsigned char walk1_14[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 5, 10, 10, 10, 10, 1, 11 };
static unsigned char walk1_15[] = { 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 11, 11, 12, 12, 14, 11 };
static unsigned char walk1_16[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char *walk1_next[] = {
    walk1_0,
    walk1_1,
    walk1_2,
    walk1_3,
    walk1_4,
    walk1_5,
    walk1_6,
    walk1_7,
    walk1_8,
    walk1_9,
    walk1_10,
    walk1_11,
    walk1_12,
    walk1_13,
    walk1_14,
    walk1_15,
    walk1_16,
};
static int walk1_motion[] = {
    0x310,
    0x1000310,
    0x2000310,
    0x3000310,
    0x4000310,
    0x1000340,
    0x2000340,
    0x3000340,
    0x4000340,
    0x5000340,
    0x10003A0,
    0x20003A0,
    0x30003A0,
    0x40003A0,
    0x50003A0,
    0x1000560,
    0x30,
};
static MotionCond *walk1_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F481C8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F481C8,
    func_free_01F488D8,
};
MotionTransit D_free_01F883F8 = { walk1_next, walk1_cond, walk1_motion, Arraysize(walk1_motion), 16, 4 };

static unsigned char walk2_0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned char walk2_1[] = { 1, 1, 2, 2, 4, 5, 5, 5, 5, 5 };
static unsigned char walk2_2[] = { 1, 1, 3, 3, 4, 5, 5, 5, 5, 5 };
static unsigned char walk2_3[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 5 };
static unsigned char walk2_4[] = { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 };
static unsigned char walk2_5[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9 };
static unsigned char walk2_6[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9 };
static unsigned char walk2_7[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9 };
static unsigned char walk2_8[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9 };
static unsigned char walk2_9[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 1 };
static unsigned char walk2_10[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char *walk2_next[] = {
    walk2_0,
    walk2_1,
    walk2_2,
    walk2_3,
    walk2_4,
    walk2_5,
    walk2_6,
    walk2_7,
    walk2_8,
    walk2_9,
    walk2_10,
};
static int walk2_motion[] = {
    0x580,
    0x1000580,
    0x2000580,
    0x3000580,
    0x4000580,
    0x1000610,
    0x2000610,
    0x3000610,
    0x4000610,
    0x5000610,
    0x30,
};
static MotionCond *walk2_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
};
MotionTransit D_free_01F88548 = { walk2_next, walk2_cond, walk2_motion, Arraysize(walk2_motion), 10, 4 };

static unsigned char walk3_0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned char walk3_1[] = { 1, 1, 2, 2, 4, 5, 5, 5, 5, 5, 10, 10, 10 };
static unsigned char walk3_2[] = { 1, 1, 3, 3, 4, 5, 5, 5, 5, 5, 10, 10, 10 };
static unsigned char walk3_3[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 5, 10, 10, 10 };
static unsigned char walk3_4[] = { 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13 };
static unsigned char walk3_5[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9, 9, 9, 9 };
static unsigned char walk3_6[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9, 9, 9, 9 };
static unsigned char walk3_7[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9, 9, 9, 9 };
static unsigned char walk3_8[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9, 9, 9, 9 };
static unsigned char walk3_9[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 1, 10, 10, 10 };
static unsigned char walk3_10[] = { 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11 };
static unsigned char walk3_11[] = { 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 12 };
static unsigned char walk3_12[] = { 1, 1, 2, 3, 4, 5, 6, 6, 6, 6, 10, 10, 1 };
static unsigned char walk3_13[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char *walk3_next[] = {
    walk3_0,
    walk3_1,
    walk3_2,
    walk3_3,
    walk3_4,
    walk3_5,
    walk3_6,
    walk3_7,
    walk3_8,
    walk3_9,
    walk3_10,
    walk3_11,
    walk3_12,
    walk3_13,
};
static int walk3_motion[] = {
    0x590,
    0x1000590,
    0x2000590,
    0x3000590,
    0x4000590,
    0x1000620,
    0x2000620,
    0x3000620,
    0x4000620,
    0x5000620,
    0x1000640,
    0x2000640,
    0x3000640,
    0x30,
};
static MotionCond *walk3_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
};
MotionTransit D_free_01F886E0 = { walk3_next, walk3_cond, walk3_motion, Arraysize(walk3_motion), 13, 4 };

static unsigned char walk4_0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned char walk4_1[] = { 1, 1, 2, 2, 4, 5, 5, 5, 5, 1, 5 };
static unsigned char walk4_2[] = { 1, 1, 3, 3, 4, 5, 5, 5, 5, 1, 5 };
static unsigned char walk4_3[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 1, 5 };
static unsigned char walk4_4[] = { 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11 };
static unsigned char walk4_5[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9, 6 };
static unsigned char walk4_6[] = { 9, 9, 9, 9, 9, 6, 6, 7, 7, 9, 6 };
static unsigned char walk4_7[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9, 6 };
static unsigned char walk4_8[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9, 6 };
static unsigned char walk4_9[] = { 1, 1, 2, 3, 4, 6, 6, 7, 7, 1, 6 };
static unsigned char walk4_10[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9, 6 };
static unsigned char walk4_11[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char *walk4_next[] = {
    walk4_0,
    walk4_1,
    walk4_2,
    walk4_3,
    walk4_4,
    walk4_5,
    walk4_6,
    walk4_7,
    walk4_8,
    walk4_9,
    walk4_10,
    walk4_11,
};
static int walk4_motion[] = {
    0x360,
    0x1000360,
    0x2000360,
    0x3000360,
    0x4000360,
    0x1000390,
    0x2000390,
    0x3000390,
    0x4000390,
    0x5000390,
    0x1000550,
    0x30,
};
static MotionCond *walk4_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F48308,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F48308,
    func_free_01F488D8,
};
MotionTransit D_free_01F88840 = { walk4_next, walk4_cond, walk4_motion, Arraysize(walk4_motion), 11, 4 };

static unsigned char pose1_0[] = { 1, 1, 2, 3, 1 };
static unsigned char pose1_1[] = { 1, 1, 2, 3, 4 };
static unsigned char pose1_2[] = { 4, 4, 4, 4, 4 };
static unsigned char pose1_3[] = { 4, 4, 4, 4, 4 };
static unsigned char pose1_4[] = { 0, 0, 0, 0, 0 };
static unsigned char *pose1_next[] = {
    pose1_0,
    pose1_1,
    pose1_2,
    pose1_3,
    pose1_4,
};
static int pose1_motion[] = {
    0x3E0,
    0x10003E0,
    0x20003E0,
    0x20003D0,
    0x30,
};
static MotionCond *pose1_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
};
MotionTransit D_free_01F888C0 = { pose1_next, pose1_cond, pose1_motion, Arraysize(pose1_motion), 4, 3 };

static unsigned char pose2_0[] = { 1, 1, 1, 1, 1 };
static unsigned char pose2_1[] = { 1, 1, 2, 2, 4 };
static unsigned char pose2_2[] = { 1, 1, 3, 3, 4 };
static unsigned char pose2_3[] = { 1, 1, 2, 3, 4 };
static unsigned char pose2_4[] = { 5, 5, 5, 5, 5 };
static unsigned char pose2_5[] = { 0, 0, 0, 0, 0 };
static unsigned char *pose2_next[] = {
    pose2_0,
    pose2_1,
    pose2_2,
    pose2_3,
    pose2_4,
    pose2_5,
};
static int pose2_motion[] = {
    0x410,
    0x1000410,
    0x2000410,
    0x3000410,
    0x4000410,
    0x30,
};
static MotionCond *pose2_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
};
MotionTransit D_free_01F88948 = { pose2_next, pose2_cond, pose2_motion, Arraysize(pose2_motion), 5, 4 };

static unsigned char turn_0[] = { 1, 1, 1, 1 };
static unsigned char turn_1[] = { 2, 2, 2, 2 };
static unsigned char turn_2[] = { 2, 2, 2, 3 };
static unsigned char turn_3[] = { 4, 4, 4, 4 };
static unsigned char turn_4[] = { 0, 0, 0, 0 };
static unsigned char *turn_next[] = {
    turn_0,
    turn_1,
    turn_2,
    turn_3,
    turn_4,
};
static MotionCond *turn_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
};
static int turn_motion[] = { 0x2D0, 0x10002D0, 0x20002D0, 0x30002D0, 0x30 };

int D_free_01F889C8[] = { 0x520, 0x1000520, 0x2000520, 0x30 };
int D_free_01F889D8[] = { 0x1A0, 0x10001A0, 0x20001A0, 0x30 };
int D_free_01F889E8[] = { 0x3B0, 0x10003B0, 0x20003B0, 0x30 };
int D_free_01F889F8[] = { 0x570, 0x1000570, 0x2000570, 0x30 };
int D_free_01F88A08[] = { 0x350, 0x1000350, 0x2000350, 0x30 };

static unsigned char walk5_0[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned char walk5_1[] = { 1, 1, 2, 2, 4, 5, 5, 5, 5, 5 };
static unsigned char walk5_2[] = { 1, 1, 3, 3, 4, 5, 5, 5, 5, 5 };
static unsigned char walk5_3[] = { 1, 1, 2, 3, 4, 5, 5, 5, 5, 5 };
static unsigned char walk5_4[] = { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 };
static unsigned char walk5_5[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9 };
static unsigned char walk5_6[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9 };
static unsigned char walk5_7[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9 };
static unsigned char walk5_8[] = { 9, 9, 9, 9, 9, 6, 6, 8, 8, 9 };
static unsigned char walk5_9[] = { 1, 1, 2, 3, 4, 6, 6, 6, 6, 1 };
static unsigned char walk5_10[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char *walk5_next[] = {
    walk5_0,
    walk5_1,
    walk5_2,
    walk5_3,
    walk5_4,
    walk5_5,
    walk5_6,
    walk5_7,
    walk5_8,
    walk5_9,
    walk5_10,
};
static int walk5_motion[] = {
    0x330,
    0x1000330,
    0x2000330,
    0x3000330,
    0x4000330,
    0x1000530,
    0x2000530,
    0x3000530,
    0x4000530,
    0x5000530,
    0x30,
};
static MotionCond *walk5_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
};
MotionTransit D_free_01F88B58 = { walk5_next, walk5_cond, walk5_motion, Arraysize(walk5_motion), 10, 4 };

int D_free_01F88B68[] = { 0x5A0, 0x10005A0, 0x20005A0, 0x30 };
int D_free_01F88B78[] = { 0x1E0, 0x10001E0, 0x20001E0, 0x30 };
int D_free_01F88B88[] = { 0x1F0, 0x10001F0, 0x20001F0, 0x30 };
int D_free_01F88B98[] = { 0x200, 0x1000200, 0x2000200, 0x30 };
int D_free_01F88BA8[] = { 0x210, 0x1000210, 0x2000210, 0x30 };
int D_free_01F88BB8[] = { 0x220, 0x1000220, 0x2000220, 0x30 };
int D_free_01F88BC8[] = { 0x230, 0x1000230, 0x2000230, 0x30 };
int D_free_01F88BD8[] = { 0x240, 0x1000240, 0x2000240, 0x30 };
int D_free_01F88BE8[] = { 0x250, 0x1000250, 0x2000250, 0x30 };

static unsigned char once_0[] = { 1, 1, 1 };
static unsigned char once_1[] = { 1, 1, 2 };
static unsigned char once_2[] = { 3, 3, 3 };
static unsigned char once_3[] = { 0, 0, 0 };
static unsigned char *once_next[] = {
    once_0,
    once_1,
    once_2,
    once_3,
};
static MotionCond *once_cond[] = {
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
    func_free_01F488D8,
};

void fmCharaMotionControl(int cid, int now, int reason)
{
    GeomEnv *env;
    int index, motion;

    if (func_free_01F62730(cid)) {
        env = func_free_01F30240(cid, __FUNCTION__);
        if (reason)
            env->loops++;
        motion = env->motion;
        index = KIND(motion);
        ASSERT_AT("fmmotion.c", 337, index >= 0 && index < Arraysize(mtnparamlist));
        if (control[mtnparamlist[index].ctrl])
            control[mtnparamlist[index].ctrl](cid, motion, now, reason);
    }
}

/* Each frame, for the motions that cannot wait for their end. */
int func_free_01F47120(int cid, int now)
{
    int index = KIND(now);

    if (index >= 0 && index < Arraysize(mtnparamlist) && mtnparamlist[index].check)
        fmCharaMotionControl(cid, now, 4);
}

int func_free_01F47178(int cid)
{
    int kind = KIND(func_free_01F4BA40(cid));

    return mtnparamlist[kind].x7;
}

int func_free_01F471C0(int motion)
{
    return mtnparamlist[KIND(motion)].x8;
}

int fm_motion_play(int cid, int motion)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int part = (unsigned int)motion >> 24;
    int kind = KIND(motion);
    int blend = 0;
    float speed;

    if (env->blend > 0)
        blend = env->blend;
    else if (part == 0 && env->x6C == 0)
        blend = func_free_01F6D3C0(cid, kind);
    if (blend > 0)
        func_free_01F66338(cid, motion, blend);
    else
        func_free_01F66318(cid, motion);
    speed = speedproc[mtnparamlist[kind].speed](cid, motion);
    func_free_01F66848(cid, speed);
    env->speed = speed;
    env->blend = 0;
    env->loops = 0;
    return 0;
}

float func_free_01F47308(int cid, int motion)
{
    return func_free_01F6D400(cid, KIND(motion));
}

/* The same, but uneven: the more so the calmer one is not. */
float func_free_01F47330(int cid, int motion)
{
    float speed = func_free_01F6D400(cid, KIND(motion));
    float wild;

    switch (motion) {
    case 0x3000390:
    case 0x4000390:
    case 0x5000390:
    case 0x30003A0:
    case 0x40003A0:
    case 0x50003A0:
        return speed;
    }
    wild = func_free_01F5F148(7) / 1000.0f;
    return (wild - speed) * (100 - func_00159880(cid)) / 100.0f + speed;
}

/* EE GCC emits a normal call when an explicit return follows the inline helper.
   Direct calls at the end of a controller become tail jumps. */
static inline void play_motion(int cid, int motion)
{
    fm_motion_play(cid, motion);
}

void func_free_01F47458(int cid, int motion, int now, int reason)
{
}

void func_free_01F47460(int cid, int motion, int now, int reason)
{
    if (motion != now)
        play_motion(cid, motion);
    return;
}

/* Play it once, then stand. */
void fm_motion_ctrl_once(int cid, int motion, int now, int reason)
{
    if (motion == now) {
        func_free_01F4B708(cid, STAND, __FUNCTION__);
        return;
    }
    play_motion(cid, motion);
    return;
}

/* Standing about: shift one's weight, look around, yawn... */
void fm_motion_ctrl_relax(int cid, int motion, int now, int reason)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int well = !func_free_01F4D2A8(cid);
    int to, next, i, n, kind;

    func_free_01F4A840(cid);
    to = well ? STAND : 0x60;
    kind = KIND(now);
    if ((unsigned)(mtnparamlist[kind].idle - 1) < 3) {
        if (env->blend == 0)
            env->blend = func_free_01F6D3C0(cid, idleblend[mtnparamlist[kind].idle]);
        fm_motion_play(cid, to);
        return;
    }
    if (func_free_01F62730(cid))
        now = func_free_01F66720(cid);
    switch (now) {
    case 0x80:
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xC0:
    case 0xD0:
    case 0xE0:
    case 0xF0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
    case 0x140:
    case 0x4B0:
    case 0x4C0:
    case 0x4D0:
    case 0x4E0:
    case 0x4F0:
    case 0x1004B0:
    case 0x1004C0:
    case 0x1004D0:
    case 0x10004E0:
    case 0x3000080:
    case 0x3000090:
    case 0x5000080:
    case 0x5000090:
        kind = KIND(now);
        if (mtnparamlist[kind].relax)
            env->blend = func_free_01F6D3C0(cid, 0x5B);
        fm_motion_play(cid, to);
        return;
    case 0x1000030:
        if (env->loops < 2)
            break;
        if (func_0010CC00(5 - env->loops))
            break;
        fm_motion_play(cid, 0x2000030);
        return;
    case 0x1000070:
        if (env->loops < 2)
            break;
        if (func_0010CC00(4 - env->loops))
            break;
        fm_motion_play(cid, 0x2000070);
        return;
    case 0x60:
        if (env->loops > 0 && func_0010CC00(3 - env->loops) == 0)
            break;
    case 0x2000030:
    case 0x2000070:
        next = now & 0xFFFFFF;
        if (well) {
            i = idlecount[cid] & 1;
            if (func_free_01F47BA0(cid, idlebody[i]))
                next = idlebody[i];
            idlecount[cid]++;
        }
        for (i = 0, n = 1; i < Arraysize(idlemotion); i++) {
            if (idlevalue[i](cid) < 10) {
                n++;
                if (func_0010CC00(n) == 0)
                    next = idlemotion[i];
            }
        }
        kind = KIND(now);
        if (mtnparamlist[kind].pose && mtnparamlist[KIND(next)].pose
            && mtnparamlist[kind].pose != mtnparamlist[KIND(next)].pose)
            env->blend = func_free_01F6D3C0(cid, 0x5C);
        fm_motion_play(cid, next);
        return;
    default:
        kind = KIND(now);
        if (mtnparamlist[kind].relax)
            env->blend = func_free_01F6D3C0(cid, 0x5B);
        if (mtnparamlist[kind].pose && mtnparamlist[kind].pose != mtnparamlist[KIND(to)].pose)
            env->blend = func_free_01F6D3C0(cid, 0x5C);
        play_motion(cid, to);
        break;
    case STAND:
    case 0x70:
        break;
    }
}

/* Is there room for it? */
int func_free_01F47BA0(int cid, int motion)
{
    switch (cid) {
    case CP_ASUKA:
        return func_free_01F47C10(cid, motion);
    case CP_MISATO:
        return func_free_01F47C38(cid, motion);
    case CP_MAYA:
        return func_free_01F47C60(cid, motion);
    }
    return 1;
}

int func_free_01F47C10(int cid, int motion)
{
    return func_free_01F47C88(cid, motion, asuka_motion, asuka_reach);
}

int func_free_01F47C38(int cid, int motion)
{
    return func_free_01F47C88(cid, motion, misato_motion, misato_reach);
}

int func_free_01F47C60(int cid, int motion)
{
    return func_free_01F47C88(cid, motion, maya_motion, maya_reach);
}

int func_free_01F47C88(int cid, int motion, int *list, float *reach)
{
    Vec4 to, pos, d;
    int i, map, rot;
    int other = 1;

    while (*list) {
        if (*list == KIND(motion)) {
            other = 0;
            break;
        }
        list++;
    }
    if (other)
        return 1;
    map = func_free_01F4D128(cid);
    fmCharaPosGet(cid, &pos);
    rot = fmCharaRotGet(cid);
    for (i = 0; i < Arraysize(reach_angle); i++) {
        __builtin_memcpy(&d, reach, sizeof(d));
        func_free_01F58870(&d, rot + reach_angle[i]);
        to.x = pos.x + d.x;
        to.y = pos.y + d.y;
        to.z = pos.z + d.z;
        to.w = pos.w + d.w;
        if (func_free_01F6C938(map, &to) < 0)
            return 0;
    }
    return 1;
}

void func_free_01F47DE8(int cid, int motion, int now, int reason)
{
    switch (now & 0xFFFFFF) {
    case 0x80:
    case 0xA0:
        if (reason == 0 && (motion & 0xFF000000)) {
            fm_motion_play(cid, motion);
            return;
        }
        break;
    case 0x10:
    case 0x20:
        fm_motion_play(cid, func_free_01F4D2A8(cid) ? 0xA0 : 0x80);
        return;
    default:
        play_motion(cid, func_free_01F4D2A8(cid) ? 0xA0 : 0x80);
        break;
    }
}

void func_free_01F47EB8(int cid, int motion, int now, int reason)
{
    switch (now & 0xFFFFFF) {
    case 0x90:
    case 0xB0:
        if (reason == 0 && (motion & 0xFF000000)) {
            fm_motion_play(cid, motion);
            return;
        }
        break;
    case 0x10:
    case 0x20:
        fm_motion_play(cid, func_free_01F4D2A8(cid) ? 0xB0 : 0x90);
        return;
    default:
        play_motion(cid, func_free_01F4D2A8(cid) ? 0xB0 : 0x90);
        break;
    }
}

void fm_motion_ctrl_once_marker(int cid, int motion, int now, int reason)
{
    if (motion == now) {
        func_free_01F4B708(cid, STAND, __FUNCTION__);
        return;
    }
    play_motion(cid, motion);
    return;
}

void fm_motion_ctrl_talk(int cid, int motion, int now, int reason)
{
    int kind = KIND(now);

    if (kind == KIND(motion))
        return;
    if (cid == func_00159D20() && mtnparamlist[kind].idle)
        func_free_01F30240(cid, __FUNCTION__)->blend = func_free_01F6D3C0(cid, 0x5D);
    play_motion(cid, motion);
    return;
}

void fm_motion_ctrl_cause1(int cid, int motion, int now, int reason)
{
    switch (reason) {
    case 0:
        fm_motion_play(cid, motion);
        return;
    case 1:
        func_free_01F4B708(cid, STAND, __FUNCTION__);
        break;
    }
}

void func_free_01F480C8(int cid, int motion, int now, int reason)
{
    if (reason == 0)
        play_motion(cid, motion);
    return;
}

void fm_motion_ctrl_satis(int cid, int motion, int now, int reason)
{
    if (KIND(motion) == KIND(now)) {
        func_free_01F4B708(cid, STAND, __FUNCTION__);
        return;
    }
    play_motion(cid, motion);
    return;
}

void fm_motion_ctrl_relaxonly(int cid, int motion, int now, int reason)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);

    env->blend = func_free_01F6D3C0(cid, 0x60);
    play_motion(cid, STAND);
    return;
}

/* Bind a transition table or a one-shot sequence to the four controller arguments. */
static inline void play_transition(int cid, int motion, int now, int reason, MotionTransit *table)
{
    fm_motion_ctrl_state_transit(cid, table, motion, now, reason);
}

static inline void play_once(int cid, int motion, int now, int reason, int *sequence)
{
    func_free_01F486C8(cid, sequence, motion, now, reason);
}

void func_free_01F48198(int cid, int motion, int now, int reason)
{
    play_transition(cid, motion, now, reason, &D_free_01F883F8);
    return;
}

int func_free_01F481C8(int cid, int from, int state)
{
    return func_free_01F481E8(cid, 11, 15);
}

/* Who holds something may put it down. */
int func_free_01F481E8(int cid, int a, int b)
{
    MotionSlot *slot;
    int i, motion;
    int found = 0;

    slot = ((CharaEnv *)func_free_01F62A88(cid))->slot;
    for (i = 0; i < 3;) {
        i++;
        if (func_free_01F4ABF0((slot++)->thing)) {
            found = 1;
            break;
        }
    }
    motion = a;
    if (found) {
        if (func_0010CC00(2) == 0)
            motion = b;
    }
    return motion;
}

void func_free_01F48278(int cid, int motion, int now, int reason)
{
    play_transition(cid, motion, now, reason, &D_free_01F88548);
    return;
}

void func_free_01F482A8(int cid, int motion, int now, int reason)
{
    play_transition(cid, motion, now, reason, &D_free_01F886E0);
    return;
}

void func_free_01F482D8(int cid, int motion, int now, int reason)
{
    play_transition(cid, motion, now, reason, &D_free_01F88840);
    return;
}

int func_free_01F48308(int cid, int from, int state)
{
    return func_free_01F481E8(cid, 6, 10);
}

void func_free_01F48328(int cid, int motion, int now, int reason)
{
    play_transition(cid, motion, now, reason, &D_free_01F888C0);
    return;
}

void func_free_01F48358(int cid, int motion, int now, int reason)
{
    play_transition(cid, motion, now, reason, &D_free_01F88948);
    return;
}

void func_free_01F48388(int cid, int motion, int now, int reason)
{
    MotionTransit t;

    t.next = turn_next;
    t.cond = turn_cond;
    t.motion = turn_motion;
    t.count = Arraysize(turn_motion);
    t.first = 4;
    t.last = 3;
    fm_motion_ctrl_state_transit(cid, &t, motion, now, reason);
}

void func_free_01F483F8(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F889C8);
    return;
}

void func_free_01F48428(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F889D8);
    return;
}

void func_free_01F48458(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F889E8);
    return;
}

void func_free_01F48488(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F889F8);
    return;
}

void func_free_01F484B8(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88A08);
    return;
}

void func_free_01F484E8(int cid, int motion, int now, int reason)
{
    play_transition(cid, motion, now, reason, &D_free_01F88B58);
    return;
}

void func_free_01F48518(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88B68);
    return;
}

void func_free_01F48548(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88B78);
    return;
}

void func_free_01F48578(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88B88);
    return;
}

void func_free_01F485A8(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88B98);
    return;
}

void func_free_01F485D8(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88BA8);
    return;
}

void func_free_01F48608(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88BB8);
    return;
}

void func_free_01F48638(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88BC8);
    return;
}

void func_free_01F48668(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88BD8);
    return;
}

void func_free_01F48698(int cid, int motion, int now, int reason)
{
    play_once(cid, motion, now, reason, D_free_01F88BE8);
    return;
}

/* Start, loop, end, stand. */
void func_free_01F486C8(int cid, int *list, int motion, int now, int reason)
{
    MotionTransit t = { once_next, once_cond, list, 4, 3, 2 };

    fm_motion_ctrl_state_transit(cid, &t, motion, now, reason);
}

void fm_motion_ctrl_state_transit(int cid, MotionTransit *t, int motion, int now, int reason)
{
    int i, from, to, state, part, next;

    from = t->first;
    for (i = 0; i < t->count; i++) {
        if (t->motion[i] == now) {
            from = i;
            break;
        }
    }
    to = t->last;
    for (i = 0; i < t->count; i++) {
        if (t->motion[i] == motion) {
            to = i;
            break;
        }
    }
    state = t->next[from][to];
    part = t->cond[state](cid, from, state);
    next = t->motion[part];
    if (state == t->next[state][to])
        func_free_01F30240(cid, __FUNCTION__)->motion = next;
    if (part == 0 || reason != 0) {
        if (next != STAND) {
            fm_motion_play(cid, next);
            return;
        }
        func_free_01F4B708(cid, STAND, __FUNCTION__);
    }
}

int func_free_01F488D8(int cid, int from, int state)
{
    return state;
}
