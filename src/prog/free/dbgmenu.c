#include "common.h"
#include "fmmap.h"
#include "gmgame.h"
#include "fcevent.h"
#include "fm3dpath.h"
#include "spim.h"
#include "hahig/hhmem.h"
extern const char *D_free_01F80340[];
extern void (*D_free_01F80360[])(int);
extern int (*D_free_01F80378[])(void);
extern int D_free_01F80390;

extern const char *D_free_01F80258[];
struct DebugMemory {
    int time;
    unsigned int first, second;
    unsigned char id, rank;
    unsigned short event;
    unsigned char kind, source;
    unsigned short value;
};
extern char D_free_01FA36D0[], D_free_01FA3B00[];
extern int D_free_01F80FF8[], D_free_01F80FDC;
extern const char *D_free_01F80FC0[];
extern char D_free_01FA36D8[], D_free_01FA2408[], D_free_01FA2428[], D_free_01FA0168[], D_free_01FA0188[];
extern const char *D_free_01F80AD8[];
extern char D_free_01F9F840[], D_free_01FA3678[], D_free_01FA3688[], D_free_01FA36B8[], D_free_01FA36C0[], D_free_01FA36C8[];
extern const char *D_free_01F7FFA8[];
extern void (*D_free_01F7FFC0[])(int, int);
extern HHObject *D_free_01F7EE30;
extern int D_free_01F7EE40, D_free_01F7EE44, D_free_01F7EE48;
extern short D_free_01F7FF58[];
extern char D_free_01F9E5E8[], D_free_01FA17F8[], D_free_01FA0BC0[];
extern int D_free_01F806D0, D_free_01F806D4;
extern struct {
    const char *label;
    void (*apply)(int, int);
} D_free_01F80558[];
extern const char *D_free_01F7EE54[];
extern WorldPos D_free_01F80200, D_free_01F80520;
extern float func_001B5360(float x);                                 /* asinf */
extern int D_free_01F80CE4, D_free_01F7FF4C, D_free_01F7FF50, D_free_01F803A8, D_free_01F803AC;
extern const char *D_free_01F7FF40[], *D_free_01F80398[];
extern char D_free_01FA0BC8[];
extern const char *D_free_01F7EFF8[], *D_free_01F80CD0[];
extern int D_free_01F7FF00[][4];
extern int D_free_01F80F88[], D_free_01F80100;
extern const char *D_free_01F7F260[], *D_free_01F7FF60[];
extern int (*D_free_01F7FF90[])(int);
extern void (*D_free_01F7FF78[])(int, int);
extern struct DebugSound { int id, loop; const char *name; } D_free_01F806E8[];
extern HHObject *D_free_01FB6274;
extern char D_free_01FA06B8[];
extern int D_free_01F80270[];
extern const char *D_free_01F80288[];

extern char D_free_01FB6230[], D_free_01FA2CB0[];
extern int D_free_01F80E20[];
extern const char *D_free_01F80298[];

struct CpHead {
    int total, sum, count, n, pct, x14[3];
};

struct JudgeStats {
    int tried[32], passed[32], count, total;
};

extern const char *D_free_01F801E8[], *D_free_01F80408[], *D_free_01F80FE0[];
extern char D_free_01FA0A38[], D_free_01FA0A40[], D_free_01FA0A48[];
extern char D_free_01F9FC40[], D_free_01F9FDA0[], D_free_01FA07F0[], D_free_01FA36F8[], D_free_01FA3AF8[], D_free_01F9EF28[];
extern int D_free_01F81130[];

struct RelOut {
    int n;                          /* memories found */
    int total[17][3];               /* +0x004 naming each person, by relation */
    int counted[17][3];             /* +0x0D0 */
};

/* The part of a camera's work that limits its angles. */
struct CameraLimit {
    char pad0[0x1D0];
    unsigned short x, z;
    unsigned short width, depth;    /* +0x1D4 */
};

struct DebugIm {
    char pad0[2];
    unsigned char face, intercept;
    char pad4[2];
    unsigned char feeling, power;
    struct { unsigned short number, next; } list[4]; /* +0x08 */
    unsigned char flags, x19;
    unsigned char active_kind, passive_kind;
    char active[8], passive[8];     /* +0x1C */
};

extern const char *D_free_01F80018[], *D_free_01F80040[], *D_free_01F80060[], *D_free_01F80080[];
extern int D_free_01F806E4;
extern struct DebugFace { int id; const char *name; } D_free_01F80D30[30];

struct Chara {
    char pad[0x23C];
    DebugMemory *mem;
};

/* A door between two maps, as the attribute archive lists them. */
struct DebugDoor {
    short line[4];
    short from, from_x, from_z;     /* +0x08 */
    short to, to_x, to_z;           /* +0x0E */
    char pad14[12];
};

typedef struct ColorPoint {
    short x, z;
    unsigned char r, g, b, a;
} ColorPoint;

extern int D_free_01FB6228;

/* The light that follows a person, by map and time of day. */
struct DebugCharaLight {
    float color[4];
    float direction[3];             /* +0x10 */
    int mode;                       /* 1: turns with the person, 2: with the camera */
};

extern const char *D_free_01F80220[], *D_free_01F800A0[], *D_free_01F800B8[], *D_free_01F800D8[], *D_free_01F800F0[];
extern int D_free_01F8024C, D_free_01F80250;
extern int D_free_01F80D24, D_free_01F80D28;
extern const char *D_free_01F80CE8[], *D_free_01F80D18[];
extern short D_free_01F7FE28[];

static inline float ang2rad(int a)
{
    return (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}
extern WorldPos D_free_01F801F0;
extern short D_free_01F809E0[];

struct MemStat {
    int used, free, total, maxfree, large, count;
};

struct MemClock {
    int mode, rate;
};

struct DebugLine {
    short *points;
    HHObject *prim;
};

extern const char *D_free_01F7FED8[], *D_free_01F7F010[], *D_free_01F802D0[], *D_free_01F802E8[], *D_free_01F803F8[];
extern const char *D_free_01F80460[], *D_free_01F80500[], *D_free_01F7EE50[], *D_free_01F80A08[], *D_free_01F80AE8[], *D_free_01F81070[];
extern int D_free_01F7FEF0[], D_free_01F804FC, D_free_01F80514, D_free_01F80518, D_free_01F8051C;
extern const char *D_free_01F80550[1];
extern Vec4 D_free_01F80330;

extern char D_free_01FA0670[], D_free_01FA23D0[];
extern Vec4 D_free_01F80450;
extern int D_001DC368;
extern short D_0038C084;
extern const char *D_free_01F7F0D8[];
extern GmMenuItem D_free_01F809E8;
extern int D_free_01F80A00, D_free_01F7EE3C;
extern HHObject *D_free_01F7EE34, *D_free_01F7EE38;

extern const char *D_free_01F7FE38[], *D_free_01F7FE80[], *D_free_01F7FEC8[], *D_free_01F7FFD8[];
extern const char *D_free_01F80108[], *D_free_01F803B0[], *D_free_01F80438[], *D_free_01F80530[], *D_free_01F806D8[];
extern const char *D_free_01F80A18[], *D_free_01F80AF8[], *D_free_01F80C40[], *D_free_01F80C90[], *D_free_01F80F68[], *D_free_01F80F78[];
extern int D_free_01F80178[], D_free_01F817D4, D_free_01F8A2A0;
extern void (*D_free_01FB6278)(int, float);
extern int D_free_01FB627C;
extern char D_free_01FA0980[];
extern Vec4 D_free_01F81080;
#include "dbgmenu.h"

static inline void object_note_set(HHObject *object, void (*callback)())
{
    if (object->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    object->note_func = callback;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B408);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B418);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B428);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B438);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B458);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B460);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B488);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B4B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B4C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B4E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B500);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B518);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B530);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B548);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B558);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B580);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B5A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B5B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B5C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B5E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B5F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B618);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B628);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B680);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B6A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B6C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B6E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B6F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B710);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B730);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B740);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B750);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B760);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B770);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B788);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B7A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B7B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B7C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B7D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B7E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B800);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B820);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B840);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B848);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B850);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B860);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B870);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B888);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B8A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B8C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B8E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B908);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B928);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B930);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B948);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B960);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B978);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B990);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B9A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B9B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B9C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B9D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9B9F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BA90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BAA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BAC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BAE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BB08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BB30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BB50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BB60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BB70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BB80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BB90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BBA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BBB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BBC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BBD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BBD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BBF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BC08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BC18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BC28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BC48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BC68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BC80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BC98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BCB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BCC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BCD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BCE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BCF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BCF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BD90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BDA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BDB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BDC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BDE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BE90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BEA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BEB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BED0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BEE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BEF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BF90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BFA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BFC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BFD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BFE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9BFF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C010);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C020);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C038);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C050);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C068);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C080);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C098);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C0B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C0C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C0D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C0E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C100);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C118);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C130);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C158);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C180);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C190);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C1A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C1C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C1D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C1F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C208);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C220);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C238);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C250);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C268);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C280);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C298);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C2B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C2C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C2E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C2F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C330);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C340);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C350);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C360);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C380);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C398);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C3B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C3C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C3E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C3F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C408);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C428);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C448);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C468);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C478);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C480);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C488);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C490);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C498);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C4E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C508);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C528);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C538);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C540);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C558);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C570);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C580);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C590);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C598);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C5A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C5B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C5D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C5E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C610);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C628);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C670);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C688);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C698);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C6B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C6C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C6E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C6F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C710);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C720);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C738);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C740);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C750);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C760);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C778);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C788);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C798);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C7B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C7C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C7D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C7F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C800);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C808);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C828);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C838);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C848);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C858);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C868);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C878);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C888);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C898);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C8A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C8B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C8C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C8E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C908);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C928);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C940);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C960);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C978);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C990);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C9B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C9C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C9D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9C9F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CA18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CA30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CA48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CA68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CA80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CA98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CAB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CAC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CAE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CAF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CB10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CB28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CB40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CB58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CB70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CB88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CBA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CBB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CBD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CBE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CC00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CC18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CC30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CC48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CC60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CC78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CC90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CCA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CCC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CCD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CCF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CD08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CD20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CD38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CD50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CD68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CD80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CD98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CDB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CDC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CDE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CDF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CE10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CE28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CE40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CE58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CE70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CE88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CEA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CEB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CEC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CED8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CEE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CEF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CF98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CFB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CFC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CFE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9CFF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D010);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D028);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D058);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D070);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D088);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D0A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D0B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D0D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D0E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D100);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D118);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D130);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D148);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D160);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D178);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D190);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D1A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D1C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D1D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D1F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D208);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D220);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D238);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D250);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D268);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D280);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D298);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D2B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D2C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D2E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D2F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D310);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D328);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D340);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D358);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D388);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D3A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D3B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D3D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D3E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D400);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D418);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D430);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D448);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D460);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D478);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D490);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D4A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D4C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D4D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D4F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D508);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D520);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D538);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D550);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D568);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D580);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D598);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D5B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D5C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D5E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D5F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D610);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D628);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D670);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D688);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D6A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D6B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D6D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D6E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D700);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D718);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D730);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D748);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D760);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D778);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D790);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D7A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D7C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D7D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D7F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D808);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D820);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D838);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D850);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D868);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D880);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D898);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D8B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D8C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D8E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D8F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D910);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D928);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D940);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D958);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D970);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D988);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D9A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D9B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D9D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9D9E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DA00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DA18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DA30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DA48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DA60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DA78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DA90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DAA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DAC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DAD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DAF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DB08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DB20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DB38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DB50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DB68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DB80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DB98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DBB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DBC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DBE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DBF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DC10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DC28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DC40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DC58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DC70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DC88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DCA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DCB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DCC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DCE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DD00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DD18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DD28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DD40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DD58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DD70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DD88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DDA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DDB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DDD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DDE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DE90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DEA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DEB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DEC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DED8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DEF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DF90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DFA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DFB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DFC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DFD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DFE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9DFF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E000);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E010);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E020);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E030);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E050);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E060);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E070);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E080);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E090);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E0A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E0B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E0C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E0D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E0E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E0F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E100);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E110);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E120);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E130);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E140);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E150);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E160);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E170);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E180);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E190);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E1A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E1C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E1E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E200);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E218);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E230);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E240);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E250);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E260);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E270);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E288);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E2A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E2B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E2C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E2D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E2E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E310);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E320);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E330);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E340);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E350);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E360);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E378);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E380);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E388);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E398);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E3B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E3C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E3E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E3F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E400);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E410);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E420);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E430);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E440);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E450);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E460);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E478);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E490);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E4A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E4B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E4D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E4E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E4F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E508);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E518);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E530);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E548);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E560);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E578);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E588);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E598);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E5B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E5C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E5D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E5E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E5F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E620);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E630);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E668);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E680);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E690);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E6A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E6B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E6C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E6D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E6E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E6F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E708);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E718);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E728);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E738);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E748);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E760);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E778);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E7A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E7B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E7D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E7E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E7F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E808);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E820);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E838);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E850);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E860);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E878);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E898);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E8A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E8B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E8D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E8E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E8F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E908);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E918);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E928);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E938);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E948);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E968);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E978);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E998);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E9A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E9D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E9E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9E9F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EA08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EA20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EA30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EA58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EA80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EA90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EAA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EAB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EAC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EAD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EAE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EAF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EB18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EB38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EB48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EB60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EB80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EBA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EBC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EBD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EBF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EC08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EC30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EC40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EC58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EC78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EC98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ECB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ECD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ECF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ED18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ED38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ED58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ED80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9ED98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EDB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EDD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EDF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EE10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EE30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EE50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EE68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EE80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EEA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EEC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EED8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EF00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EF28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EF50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EF70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EF88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EFB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EFC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EFD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9EFF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F010);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F028);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F068);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F090);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F0B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F0C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F0E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F100);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F118);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F130);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F148);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F158);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F168);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F180);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F190);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F1A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F1C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F1D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F1E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F200);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F228);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F240);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F250);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F268);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F278);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F2A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F2B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F2C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F2E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F330);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F340);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F350);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F390);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F3A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F3B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F3D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F3F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F410);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F428);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F448);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F460);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F478);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F488);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F4A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F4B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F4E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F508);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F518);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F530);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F540);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F550);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F560);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F578);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F588);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F5A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F5B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F5B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F5D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F5F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F618);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F638);

void func_free_01F20770(int *x, int *z, void (*changed)(int x, int z, void *arg), void *arg)
{
    Vec4 pos, eye;
    char text[32];
    int turn = 0;
    int win = func_0014C5D0(10, 10, 12, 1, -1);
    int map = func_free_01F4D128(func_00159D20());
    HHObject *marker;
    pos.x = *x / 100.0f;
    pos.y = 0;
    pos.z = *z / 100.0f;
    marker = hhPrimCreate(10);
    func_0012B458(marker);
    func_0012B7A0(marker);
    hhPrimAddFTri(marker, D_free_01F7FE28, 0x800000FF);
    func_0012B4A8(marker);
    func_00122A40(marker, 0);
    func_001213D8(marker, 1);
    *(WorldPos *)marker->pos = *(WorldPos *)&pos;
    marker->flags |= 0x440000;
    hhObjectEulerSet(marker, 0, 0, 0);
    marker->scale[0] = marker->scale[1] = marker->scale[2] = 0.01f;
    marker->flags |= 0x440000;
    marker->flags = (marker->flags & ~0x200000) |
        ((marker->scale[0] != 1.0f || marker->scale[1] != 1.0f || marker->scale[2] != 1.0f) << 21);
    func_free_01F5A2F8(marker);
    do {
        int radius, angle, buttons, area;
        unsigned int color;
        hhTaskTrans();
        radius = func_0012A3C8(0, 0);
        angle = func_0012A3F8(0, 0);
        buttons = func_0012A390(0);
        if (buttons & 2)
            buttons = func_0012A358(0);
        if (buttons & 0x1000) {
            angle = -0x4000;
            radius = 51;
        }
        if (buttons & 0x2000) {
            angle = 0;
            radius = 51;
        }
        if (buttons & 0x4000) {
            angle = 0x4000;
            radius = 51;
        }
        if (buttons & 0x8000) {
            angle = 0x8000;
            radius = 51;
        }
        if (radius > 50) {
            int heading;
            func_free_01F5A480(&eye);
            heading = angle;
            heading += rad2ang(func_001B5378(pos.z - eye.z, pos.x - eye.x));
            pos.x += func_001B51E8(ang2rad(-heading)) * 0.01f;
            pos.y = 0;
            pos.z += cosf(ang2rad(heading)) * 0.01f;
        }
        func_0012A390(0);
        area = func_free_01F6C938(map, &pos);
        color = area < 0 ? 0xFF0000FF : 0xFFFF0000;
        func_0012B458(marker);
        func_0012B7A0(marker);
        hhPrimAddFTri(marker, D_free_01F7FE28, color);
        func_0012B4A8(marker);
        *(WorldPos *)marker->pos = *(WorldPos *)&pos;
        marker->flags |= 0x440000;
        hhObjectEulerSet(marker, 0, turn, 0);
        turn += 182;
        func_001BE248(text, "[%3d] %6.2f, %6.2f", area, pos.x, pos.z);
        func_0014C760(win);
        func_0014C6B0(win, text);
        if (changed)
            changed(pos.x * 100.0f, pos.z * 100.0f, arg);
    } while (!(func_0012A358(0) & 0x20));
    func_free_01F627C8(func_00159D20());
    hhObjectDestroy(marker);
    *x = pos.x * 100.0f;
    *z = pos.z * 100.0f;
    func_0014C610(win);
}

int func_free_01F20C48(int x, int y)
{
    return func_free_01F20C60(x, y, 0);
}

int func_free_01F20C60(int x, int y, int cid)
{
    int choice = func_0015B628(D_free_01F7FE38, x, y, cid ? cid - 1 : 0);
    if (choice < 0)
        return choice;
    return choice + 1;
}

int func_free_01F20CA8(int x, int y, int start)
{
    return func_0015B628(D_free_01F7FE80, x, y, start);
}

int func_free_01F20CD8(int x, int y)
{
    return func_0015B610(D_free_01F7FEC8, x, y);
}

void func_free_01F20D00(int value, void *arg)
{
    float *scale = arg;
    D_free_01FB6278(D_free_01FB627C, value / *scale);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F678);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F688);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F690);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F698);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F6A0);

void func_free_01F20D40(float (*get)(int), void (*set)(int, float), const char *label, float scale)
{
    int cid = 0;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "%sの変更", label);
    while ((cid = func_free_01F20C60(100, 100, cid)) >= 0)
        func_free_01F20E10(get, set, label, cid, scale);
    func_0014C610(win);
}

void func_free_01F20E10(float (*get)(int), void (*set)(int, float), const char *label, int cid, float scale)
{
    D_free_01FB6278 = set;
    D_free_01FB627C = cid;
    if (cid >= 0) {
        float current = get(cid);
        int field = func_0014F398(100, 100);
        int value;
        func_0014F5E8(field, 1);
        func_0014F610(field, 100000);
        func_0014F638(field, -floorf(-(current * scale)));
        func_0014F730(field, func_free_01F20D00, &scale);
        value = func_0014F758(field);
        func_0014F500(field);
        if (value > 0)
            set(cid, value / scale);
    }
}

void func_free_01F20F20(float (*get)(int), void (*set)(int, float), const char *label)
{
    func_free_01F20D40(get, set, label, 1000.0f);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F6B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F6C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F6D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F6E8);

int func_free_01F20F40(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "次のモードを指定して下さい");
    choice = func_0015B610(D_free_01F7FED8, 100, 100);
    func_0014C610(win);
    if (choice < 0)
        return 0;
    if (D_free_01F7FEF0[choice] == 3)
        func_free_01F1E5D8(6, 0);
    func_free_01F1E570(D_free_01F7FEF0[choice]);
    return 1;
}

void func_free_01F20FF8(void)
{
    do {
        hhTaskTrans();
    } while (!func_0012A358(0));
}

#ifdef NON_MATCHING /* Angle conversion order and register allocation differ. */
int *func_free_01F21020(int yaw, int pitch, int distance)
{
    Vec4 pos, target;
    float r, y, p;
    int angle;
    fmCharaPosGet(func_00159D20(), &target);
    r = distance / 100.0f;
    y = yaw * PI / 180.0f;
    p = pitch * PI / 180.0f;
    pos.x = target.x + r * func_001B51E8(y) * cosf(p);
    pos.z = target.z + r * cosf(y) * cosf(p);
    angle = rad2ang(func_001B5378(target.x - pos.x, target.z - pos.z));
    return D_free_01F7FF00[(angle * 360 / 65536 + 45) % 360 / 90];
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F21020);
#endif

#ifdef NON_MATCHING /* Floating point register allocation differs. */
void func_free_01F211D8(int yaw, int pitch, int distance)
{
    Vec4 pos, target;
    float r, y, p;
    int rot[3];
    fmCharaPosGet(func_00159D20(), &target);
    r = distance / 100.0f;
    y = yaw * PI / 180.0f;
    p = pitch * PI / 180.0f;
    pos.x = target.x + r * func_001B51E8(y) * cosf(p);
    pos.y = target.y + r * func_001B51E8(p) + 1.2f;
    pos.z = target.z + r * cosf(y) * cosf(p);
    rot[0] = pitch * 182;
    rot[1] = rad2ang(func_001B5378(target.x - pos.x, target.z - pos.z));
    rot[2] = 0;
    func_free_01F5A6B8(&pos, rot);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F211D8);
#endif

void func_free_01F21378(void)
{
    Vec4 pos;
    int yaw = 0, distance = 200;
    for (;;) {
        int step, *keys;
        hhTaskTrans();
        step = D_00215808 & 0x10 ? 1 : 5;
        keys = func_free_01F21020(yaw, 89, distance);
        fmCharaPosGet(func_00159D20(), &pos);
        if (D_00215808 & keys[0])
            pos.x += step * 0.002f;
        if (D_00215808 & keys[1])
            pos.x -= step * 0.002f;
        if (D_00215808 & keys[2])
            pos.z -= step * 0.002f;
        if (D_00215808 & keys[3])
            pos.z += step * 0.002f;
        fmCharaPosSet(func_00159D20(), &pos);
        if (D_00215808 & 0x20)
            yaw--;
        if (D_00215808 & 0x80)
            yaw++;
        if (D_00215804 & 4)
            yaw = (yaw - 90) / 90 * 90;
        if (D_00215804 & 8)
            yaw = (yaw + 90) / 90 * 90;
        if (D_00215808 & 1)
            distance--;
        if (D_00215808 & 2)
            distance++;
        if (D_00215804 & 0x40)
            return;
        func_free_01F211D8(yaw, 89, distance);
        fmCharaRotSet(func_00159D20(), yaw * 182 - 0x8000);
    }
}

void func_free_01F215B0(void)
{
}

static inline void reset_debug_camera(void)
{
    func_free_01F5B318();
}

void func_free_01F215B8(void)
{
    reset_debug_camera();
    return;
}

static inline void edit_character_position(int cid, Vec4 *pos)
{
    int x, z;
    fmCharaPosGet(cid, pos);
    x = pos->x * 100.0f;
    z = pos->z * 100.0f;
    func_free_01F20750(&x, &z);
    pos->x = x / 100.0f;
    pos->z = z / 100.0f;
}

void func_free_01F215D8(int sync)
{
    Vec4 pos;
    int cid = func_free_01F20C48(40, 40);
    if (cid >= 0) {
        edit_character_position(cid, &pos);
        func_free_01F4C4C8(cid, func_free_01F4D128(cid), &pos, 0);
        if (sync)
            fmCharaMoveSync(cid);
    }
}

void func_free_01F216C0(void)
{
    func_free_01F215D8(0);
}

void func_free_01F216D8(void)
{
    func_free_01F215D8(1);
}

extern HHObject *D_free_01FB6270;

void func_free_01F216F0(void)
{
    if (!D_free_01FB6270) {
        D_free_01FB6270 = hhPrimCreate(10);
        func_free_01F41B40(D_free_01FB6270);
        func_00122A40(D_free_01FB6270, 0);
        func_001213D8(D_free_01FB6270, 1);
        D_free_01FB6270->pos[0] = 0;
        D_free_01FB6270->pos[1] = 0;
        D_free_01FB6270->pos[2] = 0;
        D_free_01FB6270->flags |= 0x440000;
        hhObjectEulerSet(D_free_01FB6270, 0x4000, 0, 0);
        D_free_01FB6270->scale[2] = 0.01f;
        D_free_01FB6270->scale[1] = 0.01f;
        D_free_01FB6270->scale[0] = 0.01f;
        D_free_01FB6270->flags |= 0x440000;
        D_free_01FB6270->flags = (D_free_01FB6270->flags & ~0x200000) |
            ((D_free_01FB6270->scale[0] != 1.0f || D_free_01FB6270->scale[1] != 1.0f ||
              D_free_01FB6270->scale[2] != 1.0f) << 21);
        func_001229B8(D_free_01FB6270, 2, 2);
    } else {
        hhObjectDestroy(D_free_01FB6270);
        D_free_01FB6270 = NULL;
    }
}

void func_free_01F217F0(int value, float *out)
{
    *out = value / 1000.0f;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F718);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F720);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F728);

void func_free_01F21818(void)
{
    for (;;) {
        int map = func_0015B628(D_free_01F7F010, 50, 50, D_free_01F7FF4C);
        int i, win;
        float *values;
        if (map <= 0)
            break;
        D_free_01F7FF4C = map;
        map = func_0015B628(D_free_01F7EFF8, 50, 50, D_free_01F7FF50);
        if (map < 0)
            continue;
        D_free_01F7FF50 = map;
        values = func_free_01F6D570(D_free_01F7FF4C, map);
        win = func_0014C5D0(50, 50, 15, 1, -1);
        for (i = 0; i < 3; i++) {
            int editor, value;
            func_0014C760(win);
            func_0014C6B0(win, "%sの設定(%d,%d,%d)", D_free_01F7FF40[i],
                      (int)-floorf(-(values[0] * 1000.0f)), (int)-floorf(-(values[1] * 1000.0f)),
                      (int)-floorf(-(values[2] * 1000.0f)));
            editor = func_0014F398(100, 100);
            func_0014F5E8(editor, 0);
            func_0014F610(editor, 1000);
            func_0014F638(editor, -floorf(-(values[i] * 1000.0f)));
            func_0014F730(editor, (void (*)(int, void *))func_free_01F217F0, &values[i]);
            value = func_0014F758(editor);
            func_0014F500(editor);
            if (value < 0)
                break;
        }
        func_0014C610(win);
    }
}

void func_free_01F21A38(void)
{
    if (D_free_01F7EE30)
        return;
    D_free_01F7EE40 = 0;
    D_free_01F7EE48 = 0;
    D_free_01F7EE44 = 0;
    D_free_01F7EE30 = func_001171F8(func_free_01F2D498, NULL, NULL);
    D_free_01F7EE34 = func_00132968(func_00113968(), 40, 22, 5);
    func_00132BC8(D_free_01F7EE34, -1);
    func_001213D8(D_free_01F7EE34, 1);
    D_free_01F7EE34->pos[0] = -400.0f;
    D_free_01F7EE34->pos[1] = 60.0f;
    D_free_01F7EE34->flags |= 0x440000;
    D_free_01F7EE38 = hhPrimCreate(6);
    func_0012B7A0(D_free_01F7EE38);
    hhPrimAddFRect(D_free_01F7EE38, D_free_01F7FF58, 0x50202020);
    func_0012B4A8(D_free_01F7EE38);
    func_001213D8(D_free_01F7EE38, 1);
    D_free_01F7EE38->pos[0] = -403.0f;
    D_free_01F7EE38->pos[1] = 57.0f;
    D_free_01F7EE38->flags |= 0x440000;
}

static inline void advance_clock(void)
{
    int hm[2];
    int win = func_0014C5D0(50, 50, 16, 2, -1);
    for (;;) {
        int buttons;
        func_0015ABE8(hm);
        func_0014C760(win);
        func_0014C6B0(win, "現在時刻　%02d：%02d\n□押し続け：時間が進む。\n", hm[0], hm[1]);
        buttons = func_0012A390(0);
        if (buttons & 0x80)
            func_0015AB40(10);
        if (buttons & 0x40)
            break;
        hhTaskTrans();
    }
    func_0014C610(win);
}

void func_free_01F21B80(void)
{
    advance_clock();
    return;
}

void func_free_01F21C30(void)
{
    func_free_01F20D40(fmCharaWalkNormalSpeedGet, fmCharaWalkNormalSpeedSet, "通常歩き速度", 10000.0f);
}

void func_free_01F21C68(void)
{
    func_free_01F20D40(fmCharaWalkHekomiSpeedGet, fmCharaWalkHekomiSpeedSet, "へこみ歩き速度", 10000.0f);
}

void func_free_01F21CA0(void)
{
    func_free_01F20D40(fmCharaRunspeedGet, fmCharaRunspeedSet, "走り速度", 10000.0f);
}

void func_free_01F21CD8(void)
{
    func_free_01F20D40(fmCharaBackspeedGet, fmCharaBackspeedSet, "後ろ速度", 10000.0f);
}

void func_free_01F21D10(void)
{
    func_free_01F20D40(fmCharaSidespeedGet, fmCharaSidespeedSet, "横速度", 10000.0f);
}

__asm__(".align 3");

void func_free_01F21D48(void)
{
    func_free_01F20F20(fmCharaMotionSpeedGet, fmCharaMotionSpeedSet, "モーション速度");
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F7D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F7E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F7F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F800);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F810);

static inline void edit_fullness(void)
{
    int cid = 0, kind = 0;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    for (;;) {
        func_0014C760(win);
        func_0014C6B0(win, "誰の充足度をいぢりますか？");
        cid = func_free_01F20C60(100, 100, cid);
        if (cid <= 0)
            break;
        for (;;) {
            int input, value;
            func_0014C760(win);
            func_0014C6B0(win, "どの充足度をいぢりますか？");
            kind = func_0015B628(D_free_01F7FF60, 100, 100, kind);
            if (kind < 0)
                break;
            func_0014C760(win);
            func_0014C6B0(win, "どれだけいぢりますか(元の値 = %d)", D_free_01F7FF90[kind](cid));
            input = func_0014F398(100, 100);
            func_0014F5E8(input, 0);
            func_0014F610(input, 100);
            func_0014F638(input, D_free_01F7FF90[kind](cid));
            value = func_0014F758(input);
            func_0014F500(input);
            if (value < 0)
                continue;
            {
                if (cid) {
                    D_free_01F7FF78[kind](cid, value);
                } else {
                    int i;
                    for (i = 1; i < 17; i++)
                        D_free_01F7FF78[kind](i, value);
                }
            }
        }
    }
    func_0014C610(win);
}

void func_free_01F21D78(void)
{
    edit_fullness();
    return;
}

static inline void set_group_satisfaction(void)
{
    int kind = 0;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    for (;;) {
        int field, value, cid;
        func_0014C760(win);
        func_0014C6B0(win, D_free_01F9F840);
        kind = func_0015B628(D_free_01F7FFA8, 100, 100, kind);
        if (kind < 0)
            break;
        func_0014C760(win);
        func_0014C6B0(win, "どれだけいぢりますか");
        field = func_0014F398(100, 100);
        func_0014F5E8(field, 0);
        func_0014F610(field, 100);
        func_0014F638(field, 100);
        value = func_0014F758(field);
        func_0014F500(field);
        if (value >= 0) {
            for (cid = 1; cid <= 16; cid++)
                D_free_01F7FFC0[kind](cid, value);
        }
    }
    func_0014C610(win);
}

void func_free_01F21F58(void)
{
    set_group_satisfaction();
    return;
}

void free_debug_player_change(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "誰になりますか？");
    choice = func_free_01F20C48(100, 100);
    if (choice > 0)
        func_00159D30(choice, __FUNCTION__);
    func_0014C610(win);
}

#ifdef NON_MATCHING /* Grid line color constants use different registers. */
void func_free_01F22118(void)
{
    if (!D_free_01FB6274) {
        int x, y;
        D_free_01FB6274 = hhPrimCreate(5);
        func_0012B7A0(D_free_01FB6274);
        for (x = 0; x < 512; x += 20) {
            int color;
            if (x % 100)
                color = 0x20FF0000;
            else
                color = 0x40FF0000;
            hhPrimAddFLine(D_free_01FB6274, x, 0, x, 448, color);
        }
        for (y = 0; y < 480; y += 20) {
            int color;
            if (y % 100)
                color = 0x20FF0000;
            else
                color = 0x40FF0000;
            hhPrimAddFLine(D_free_01FB6274, 0, y, 512, y, color);
        }
        hhPrimAddFLine(D_free_01FB6274, 0, 224, 512, 224, 0x400000FF);
        hhPrimAddFLine(D_free_01FB6274, 256, 0, 256, 448, 0x400000FF);
        hhPrimAddFLine(D_free_01FB6274, 16, 16, 16, 432, 0x400000FF);
        hhPrimAddFLine(D_free_01FB6274, 16, 432, 496, 432, 0x400000FF);
        hhPrimAddFLine(D_free_01FB6274, 496, 432, 496, 16, 0x400000FF);
        hhPrimAddFLine(D_free_01FB6274, 496, 16, 16, 16, 0x400000FF);
        func_0012B4A8(D_free_01FB6274);
        func_001213D8(D_free_01FB6274, 1);
    } else {
        hhObjectDestroy(D_free_01FB6274);
        D_free_01FB6274 = NULL;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F22118);
#endif

void func_free_01F22310(void)
{
    func_free_01F6F3C8(func_free_01F4D128(func_00159D20()));
}

void func_free_01F22338(void)
{
    func_free_01F6F7F8(func_free_01F4D128(func_00159D20()));
}

void func_free_01F22360(void)
{
    Vec4 pos;
    int x, z;
    fmCharaPosGet(func_00159D20(), &pos);
    x = pos.x * 100.0f;
    z = pos.z * 100.0f;
    func_free_01F20750(&x, &z);
}

static inline void edit_minute_length(void)
{
    int rate = func_0015AB90();
    int field;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "１分経過のフレーム数設定：現在＝%d", rate);
    field = func_0014F398(100, 100);
    func_0014F5E8(field, 1);
    func_0014F610(field, 10000);
    func_0014F638(field, rate);
    rate = func_0014F758(field);
    func_0014F500(field);
    if (rate > 0)
        func_0015ABA0(rate);
    func_0014C610(win);
}

void func_free_01F223C0(void)
{
    edit_minute_length();
    return;
}

void func_free_01F22488(int value, void *arg)
{
    func_free_01F72F20(4, value);
    func_free_01F72F20(1, value);
}

static inline void edit_at(void)
{
    int field;
    func_0014C6B0(func_0014C5D0(0x4000, 50, 20, 1, -1), "ＡＴを変える");
    field = func_0014F398(100, 100);
    func_0014F730(field, func_free_01F22488, NULL);
    func_0014F5E8(field, 0);
    func_0014F610(field, 100);
    func_0014F638(field, 50);
    func_0014F758(field);
    func_0014F500(field);
    func_0014C610(field);
}

void func_free_01F224C0(void)
{
    edit_at();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F910);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F930);

static inline void choose_look_mode(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "相手の方を見るシス");
    choice = func_0015B610(D_free_01F7FFD8, 100, 100);
    if (choice >= 0)
        func_free_01F63F90(choice);
    func_0014C610(win);
}

void func_free_01F22568(void)
{
    choose_look_mode();
    return;
}

void func_free_01F225E0(void)
{
    func_free_01F20F20(func_free_01F62B98, func_free_01F62C10, "キャラ追従光");
}

static inline void choose_player_model(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "誰のモデルを使用しますか。");
    choice = func_free_01F20C48(100, 100);
    func_0014C610(win);
    if (choice >= 0) {
        fvCharaDisperse(func_00159D20());
        func_free_01F61D18(func_00159D20(), choice, 0);
        func_free_01F66158(func_00159D20(), 1);
    }
}

void func_free_01F22610(void)
{
    choose_player_model();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F990);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F9A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F9B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F9C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9F9D0);

extern const char *D_free_01F7FFE8[], *D_free_01F80000[];

#ifdef NON_MATCHING /* The second label table uses a folded address. */
void func_free_01F226C0(int win, int kind, void *data)
{
    struct Effect { unsigned char id, impression; short value, sex, family; } *effect = data;
    switch (kind) {
    case 0:
        func_0014C6B0(win, "無効値\n");
        return;
    case 1:
        func_0014C6B0(win, "無し\n");
        return;
    case 2:
        func_0014C6B0(win, "感想 %3d, 強度 %5d\n", effect->id, (unsigned short)effect->value);
        return;
    case 3:
        func_0014C6B0(win, "友 %5d 性 %5d, 親 %5d 感想 %3d/%3d\n",
                      effect->value, effect->sex, effect->family, effect->id, effect->impression);
        return;
    case 4:
        func_0014C6B0(win, "%s 感想 %3d, 倍率 %5d\n", D_free_01F7FFE8[effect->id], effect->impression, effect->value);
        return;
    case 5: {
        const char *label = D_free_01F80000[effect->id];
        func_0014C6B0(win, "%s 感想 %2d, 倍率 %5d\n", label, effect->impression, effect->value);
        return;
    }
    case 6:
        func_0014C6B0(win, "特殊処理\n");
        break;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F226C0);
#endif

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FA90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FA98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FAF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FB78);

void func_free_01F227E8(unsigned int number, int *win)
{
    char title[33];
    struct DebugIm *im;
    int i;
    const char *name = func_free_01F3AAC8(number);
    if (!name)
        name = "？？？";
    func_001BED68(title, name, 32);
    title[32] = 0;
    im = (struct DebugIm *)func_00168FB8(number);
    func_0014C760(*win);
    func_0014C6B0(*win, "● %s\n表情：%-6s　インタラプト：%s\n感情：%s×%d フラグ %02x%s%s\n", title,
                  D_free_01F80018[im->face], D_free_01F80040[im->intercept], D_free_01F80060[im->feeling], im->power, im->flags,
                  im->flags & 1 ? "(起点)" : D_free_01F9E5E8, im->flags & 2 ? "(システム)" : D_free_01F9E5E8);
    func_0014C6B0(*win, "＜能動者側記憶＞%s\n", D_free_01F80080[im->active_kind]);
    func_free_01F226C0(*win, im->active_kind, im->active);
    func_0014C6B0(*win, "＜受動者側記憶＞%s\n", D_free_01F80080[im->passive_kind]);
    func_free_01F226C0(*win, im->passive_kind, im->passive);
    func_0014C6B0(*win, "＜次のＩＭ＞%04x/%04x/%04x/%04x\n", im->list[0].next, im->list[1].next,
                  im->list[2].next, im->list[3].next);
    for (i = 0; i < 4; i++) {
        if (im->list[i].number == 0) {
            func_0014C6B0(*win, "\n");
        } else {
            func_001BED68(title, func_free_01F3AAC8(im->list[i].number), 32);
            title[32] = 0;
            func_0014C6B0(*win, "%4d：%s\n", im->list[i].number, title);
        }
    }
}

void func_free_01F22A20(int n)
{
    int body, editor;
    int count = (int)func_00168FE8(n);
    int title = func_0014C5D0(30, 20, 20, 1, -1);
    func_0014C6B0(title, "ＩＭパラメータを見る");
    body = func_0014C5D0(30, 110, 20, 12, -1);
    editor = func_0014F398(30, 65);
    func_0014F5E8(editor, 0);
    func_0014F610(editor, count - 1);
    func_0014F638(editor, 1);
    func_0014F730(editor, func_free_01F227E8, &body);
    func_0014F758(editor);
    func_0014F500(editor);
    func_0014C610(body);
    func_0014C610(title);
}

static inline void test_look_at(void)
{
    int cid;
    int win = func_0014C5D0(30, 20, 20, 1, -1);
    func_0014C6B0(win, "誰が見ますか。");
    cid = func_free_01F20C48(30, 65);
    if (cid >= 0) {
        int other;
        func_0014C760(win);
        func_0014C6B0(win, "誰を見ますか。");
        other = func_free_01F20C48(30, 65);
        if (other >= 0) {
            func_0014C610(win);
            func_free_01F4EA18(cid, other, 0, 0, 0);
            func_free_01F4ED08(cid, 0);
            func_0015B740("振り向き終了。\n");
            func_free_01F4ECE0(cid, 0);
            func_free_01F4ED08(cid, 0);
            hhTaskSleep(30);
            return;
        }
    }
    func_0014C610(win);
}

void func_free_01F22B08(void)
{
    test_look_at();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FCF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01F9FD90);

void func_free_01F22C20(int index, int *window)
{
    char title[33];
    SpIm *spim = func_free_01F31E78() + index;
    int win = *window;
    func_001BED68(title, func_free_01F3AAC8(spim->number), 32);
    title[32] = 0;
    spim->player < 6 ? (void)0 : func_001051D0("freedbg.c", 0xB3D, "spim->player < Arraysize(playerstr)");
    spim->range < 7 ? (void)0 : func_001051D0("freedbg.c", 0xB3E, "spim->range < Arraysize(rangestr )");
    spim->mode < 4 ? (void)0 : func_001051D0("freedbg.c", 0xB3F, "spim->mode < Arraysize(movemode )");
    spim->mapcond < 6 ? (void)0 : func_001051D0("freedbg.c", 0xB40, "spim->mapcond < Arraysize(mapcondstr)");
    func_0014C760(win);
    func_0014C6B0(win,
        "IM%03d:%-s\nＰＣ%-12s　%-6s　%-8s\n%-10s　%02x %4d %02x [%02x] %02x %02x\n能動　%04x　受動　%04x　%02d：%02d〜%02d：%02d\n能動者１：%2d %3d：%5d 〜 %5d\n能動者２：%2d %3d：%5d 〜 %5d\n受動者１：%2d %3d：%5d 〜 %5d\n受動者２：%2d %3d：%5d 〜 %5d\n能動→受：%2d    ：%5d 〜 %5d\n受動→能：%2d    ：%5d 〜 %5d\n体 %3d〜%3d　水 %3d〜%3d　睡 %3d〜%3d\n生 %3d〜%3d　清 %3d〜%3d\n[%08x:%08x] [%3d,%3d/%3d,%3d]\n[%1d %1d %1d %1d %1d %1d %1d %1d %1d %1d %1d]\n[%2d][%2d,%2d]\n",
        spim->number, title, D_free_01F800A0[spim->player], D_free_01F800B8[spim->range], D_free_01F800F0[spim->mode], D_free_01F800D8[spim->mapcond],
        spim->intercept, spim->x5, spim->locate, spim->flags, spim->gameflag, spim->special, spim->act, spim->psv,
        spim->begin / 60 % 24, spim->begin % 60, spim->end / 60 % 24, spim->end % 60,
        spim->actparam[0].type, spim->actparam[0].bits, spim->actparam[0].min, spim->actparam[0].max,
        spim->actparam[1].type, spim->actparam[1].bits, spim->actparam[1].min, spim->actparam[1].max,
        spim->psvparam[0].type, spim->psvparam[0].bits, spim->psvparam[0].min, spim->psvparam[0].max,
        spim->psvparam[1].type, spim->psvparam[1].bits, spim->psvparam[1].min, spim->psvparam[1].max,
        spim->rel[0].type, spim->rel[0].min, spim->rel[0].max, spim->rel[1].type, spim->rel[1].min, spim->rel[1].max,
        spim->satis[0].min, spim->satis[0].max, spim->satis[1].min, spim->satis[1].max,
        spim->satis[2].min, spim->satis[2].max, spim->satis[3].min, spim->satis[3].max,
        spim->satis[4].min, spim->satis[4].max, spim->nomap[0], spim->nomap[1],
        spim->notyet[0], spim->notyet[1], spim->done[0], spim->done[1],
        spim->scenario[1], spim->scenario[2], spim->scenario[3], spim->scenario[4], spim->scenario[5], spim->scenario[6],
        spim->scenario[7], spim->scenario[8], spim->scenario[9], spim->scenario[10], spim->scenario[11],
        spim->third, spim->third1, spim->third2);
}

static inline void show_start_parameters(void)
{
    int window, field;
    int count = func_free_01F31E68();
    int title = func_0014C5D0(30, 20, 13, 1, -1);
    func_0014C6B0(title, " 起点選択パラメータを見る ");
    window = func_0014C5D0(30, 65, 20, 15, -1);
    field = func_0014F398(380, 20);
    func_0014F5E8(field, 0);
    func_0014F610(field, count - 1);
    func_0014F638(field, 0);
    func_0014F730(field, func_free_01F22C20, &window);
    func_0014F758(field);
    func_0014F500(field);
    func_0014C610(window);
    func_0014C610(title);
}

void func_free_01F22FF0(void)
{
    show_start_parameters();
    return;
}

static inline void set_high_tension(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "誰をハイテンションにしますか");
    choice = func_free_01F20C48(100, 100);
    func_0014C610(win);
    if (choice > 0)
        func_001579A8(choice, -1, 0, 1 << choice, 0x1FFFE, 0, 58, 50000);
}

void func_free_01F230D8(void)
{
    set_high_tension();
    return;
}

static inline void set_low_tension(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "誰をヘコましますか");
    choice = func_free_01F20C48(100, 100);
    func_0014C610(win);
    if (choice > 0)
        func_001579A8(choice, -1, 0, 1 << choice, 0, 0, 59, 50000);
}

void func_free_01F23178(void)
{
    set_low_tension();
    return;
}

static inline void set_trap_ignore(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "プレイヤーへの割り込みを禁止にしますか。");
    choice = func_free_01F20CD8(100, 100);
    func_0014C610(win);
    switch (choice) {
    case 0:
        fcAIStateTrapIgnore(func_00159D20(), -1);
        break;
    case 1:
        fcAIStateTrapIgnore(func_00159D20(), 0);
        break;
    }
    func_free_01F31688(choice);
}

void func_free_01F23210(void)
{
    set_trap_ignore();
    return;
}

static inline void choose_camera_fade(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "カメラに近づくと半透明シスを切りますか");
    choice = func_free_01F20CD8(100, 100);
    func_0014C610(win);
    if (choice >= 0)
        func_free_01F63FA0(choice);
}

void func_free_01F232D0(void)
{
    choose_camera_fade();
    return;
}

static inline void dump_character_memory(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "誰の記憶を吐き出しマスか。");
    choice = func_free_01F20C48(100, 100);
    func_0014C610(win);
    if (choice > 0)
        func_001597E0(choice);
}

void func_free_01F23348(void)
{
    dump_character_memory();
    return;
}

void func_free_01F233C0(void)
{
    for (;;) {
        int id = func_0015B628(D_free_01F7F260, 50, 50, D_free_01F80100);
        int menu, action;
        if (id < 0)
            break;
        D_free_01F80100 = id;
        menu = func_0014DAB0(0x4000, 50, 19, 8, -1);
        func_0014DD50(menu, "モーション速度設定\n");
        func_0014DD50(menu, "Action 0\n");
        func_0014DD50(menu, "Action 1\n");
        func_0014DD50(menu, "Action 2\n");
        func_0014DD50(menu, "Action 3\n");
        action = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (action < 0)
            continue;
        if (!action) {
            float speed = func_free_01F6A938(id);
            int editor = func_0014F398(100, 100);
            int value;
            func_0014F5E8(editor, 1);
            func_0014F610(editor, 100000);
            func_0014F638(editor, -floorf(-(speed * 1000.0f)));
            value = func_0014F758(editor);
            func_0014F500(editor);
            if (value >= 0)
                func_free_01F6A908(id, value / 1000.0f);
        } else {
            hhTaskSleep(30);
            func_free_01F4A2A8(id, action, 0);
            hhTaskSleep(180);
        }
    }
}

static inline void edit_motion_blend(void)
{
    int cid = 0;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    for (;;) {
        int motion;
        func_0014C760(win);
        func_0014C6B0(win, "誰のモーション補間時間を設定しますか。");
        cid = func_free_01F20C60(100, 100, cid);
        if (cid < 0)
            break;
        motion = 0;
        for (;;) {
            int field, frames;
            func_0014C760(win);
            func_0014C6B0(win, D_free_01FA0168);
            motion = func_0015B628(D_free_01F7EE50, 0x4000, 100, motion);
            if (motion < 0)
                break;
            frames = func_free_01F6D3C0(cid, motion);
            func_0014C760(win);
            func_0014C6B0(win, D_free_01FA0188, frames);
            field = func_0014F398(100, 100);
            func_0014F5E8(field, 1);
            func_0014F610(field, 100000);
            func_0014F638(field, frames);
            frames = func_0014F758(field);
            func_0014F500(field);
            if (frames >= 0)
                func_free_01F6D3E0(cid, motion, frames);
        }
    }
    func_0014C610(win);
}

void func_free_01F23598(void)
{
    edit_motion_blend();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0168);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0188);

static inline void edit_motion_speed(void)
{
    int cid = 0;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    for (;;) {
        int motion;
        func_0014C760(win);
        func_0014C6B0(win, "誰のモーション速度を設定しますか。");
        cid = func_free_01F20C60(100, 100, cid);
        if (cid < 0)
            break;
        motion = 0;
        for (;;) {
            int id, field, value;
            func_0014C760(win);
            func_0014C6B0(win, D_free_01FA0168);
            motion = func_0015B628(D_free_01F7EE54, 0x4000, 100, motion);
            id = motion + 1;
            if (motion < 0)
                break;
            value = -floorf(-(func_free_01F6D400(cid, id) * 1000.0f));
            func_0014C760(win);
            func_0014C6B0(win, "速度倍率を指定して下さい(前の値=%d)", value);
            field = func_0014F398(100, 100);
            func_0014F5E8(field, 1);
            func_0014F610(field, 100000);
            func_0014F638(field, value);
            value = func_0014F758(field);
            func_0014F500(field);
            if (value >= 0)
                func_free_01F6D440(cid, id, value);
        }
    }
    func_0014C610(win);
}

void func_free_01F23720(void)
{
    edit_motion_speed();
    return;
}

static inline void teleport_player(void)
{
    Vec4 pos;
    int win, map;
    for (;;) {
        win = func_0014C5D0(0x4000, 50, 20, 1, -1);
        func_0014C6B0(win, "どこに行きますか？");
        map = func_0015B610(D_free_01F7F010, 0x4000, 100);
        func_0014C610(win);
        if (map < 0)
            return;
        if (func_free_01F42CC0(map, func_00159D20()))
            break;
        win = func_0014C5D0(0x4000, 50, 20, 1, -1);
        func_0014C6B0(win, "そのマップには行けません。");
        func_0014C7A0(win);
        func_0014C610(win);
    }
    if (map > 0) {
        win = func_0014C5D0(0x4000, 50, 20, 1, -1);
        func_0014C760(win);
        func_0014C6B0(win, "テレポーテーション！");
        func_free_01F43E30(func_00159D20(), map);
        func_free_01F415C8(map, &pos);
        fmCharaPosSet(func_00159D20(), &pos);
        func_00138580(100, 10);
        func_free_01F43598(map);
        func_00138648(100, 10);
        func_0014C610(win);
    }
}

void func_free_01F238D0(void)
{
    teleport_player();
    return;
}

static inline void edit_calendar(void)
{
    GmDate date;
    int win, field, value;
    func_0015AE90(&date);
    win = func_0014C5D0(0x4000, 50, 20, 1, -1);
year:
    func_0014C760(win);
    func_0014C6B0(win, "年を設定して下さい。%4d年%2d月%2d日", date.year, date.month, date.day);
    field = func_0014F398(100, 100);
    func_0014F5E8(field, 1600);
    func_0014F610(field, 2500);
    func_0014F638(field, date.year);
    value = func_0014F758(field);
    func_0014F500(field);
    if (value < 0)
        goto done;
    date.year = value;
month:
    func_0014C760(win);
    func_0014C6B0(win, "月を設定して下さい。%4d年%2d月%2d日", date.year, date.month, date.day);
    field = func_0014F398(100, 100);
    func_0014F5E8(field, 1);
    func_0014F610(field, 12);
    func_0014F638(field, date.month);
    value = func_0014F758(field);
    func_0014F500(field);
    if (value < 0)
        goto year;
    date.month = value;
    func_0014C760(win);
    func_0014C6B0(win, "日を設定して下さい。%4d年%2d月%2d日", date.year, date.month, date.day);
    field = func_0014F398(100, 100);
    func_0014F5E8(field, 1);
    func_0014F610(field, 31);
    func_0014F638(field, date.day);
    value = func_0014F758(field);
    func_0014F500(field);
    if (value < 0)
        goto month;
    date.day = value;
    func_0015AEC0(&date);
    func_0015AE90(&date);
    func_0014C760(win);
    func_0014C6B0(win, "%4d年%2d月%2d日に設定しました。", date.year, date.month, date.day);
    func_0014C7A0(win);
done:
    func_0014C610(win);
}

void func_free_01F23A48(void)
{
    edit_calendar();
    return;
}

static inline void edit_pair_value(void)
{
    int cid, other, field, value;
    cid = func_free_01F20C48(30, 65);
    if (cid < 0)
        return;
    other = func_free_01F20C48(30, 65);
    if (other < 0)
        return;
    field = func_0014F398(30, 65);
    func_0014F5E8(field, 0);
    func_0014F610(field, 1000);
    func_0014F638(field, 36);
    value = func_0014F758(field);
    func_0014F500(field);
    if (value >= 0)
        func_free_01F4E468(cid, other, value);
}

void func_free_01F23C50(void)
{
    edit_pair_value();
    return;
}

void func_free_01F23D18(void)
{
    int i;
    while ((i = func_0015B610(D_free_01F80108, 0x4000, 0x4000)) >= 0)
        func_free_01F40D00(D_free_01F80178[i]);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA02E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA02F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0308);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0328);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0338);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0348);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0360);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0388);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA03A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA03B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA03C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA03E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0400);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0420);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0448);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0468);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0490);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA04B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA04D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA04F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0520);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0540);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0570);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0598);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA05B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA05E0);

static inline void select_debug_camera(void)
{
    int current = func_free_01F5A328();
    int count = func_free_01F5A348();
    int win, keys;
    if (count < 2)
        return;
    func_free_01F5A4C8(0);
    win = func_0014C5D0(10, 10, 10, 1, -1);
    for (;;) {
        func_0014C760(win);
        func_0014C6B0(win, "Camera %2d/%2d", current + 1, count);
        keys = func_0012A358(0);
        if (keys & 1) {
            current = (current + 1) % count;
            func_free_01F5A378(current);
        }
        if (keys & 2) {
            current = (current + count - 1) % count;
            func_free_01F5A378(current);
        }
        if (keys & 0x40)
            break;
        hhTaskTrans();
    }
    func_free_01F5A4C8(1);
    func_0014C610(win);
}

void func_free_01F23D70(void)
{
    select_debug_camera();
    return;
}

void func_free_01F23EA8(int cid)
{
    func_0015DB88(cid);
}

void func_free_01F23EC0(int x, int z, int *cid)
{
    Vec4 pos;
    pos.x = x / 100.0f;
    pos.y = 0;
    pos.z = z / 100.0f;
    fmCharaPosSet(*cid, &pos);
}

void func_free_01F23F20(void)
{
    Vec4 pos;
    int x, z, cid, map;
    int selected = func_free_01F20C48(10, 10);
    cid = selected;
    if (selected < 0)
        return;
    fcAIStateAbort(selected);
    map = func_free_01F4D128(func_00159D20());
    fmCharaPosGet(func_00159D20(), &pos);
    x = -floorf(-(pos.x * 100.0f));
    z = -floorf(-(pos.z * 100.0f));
    func_free_01F43E30(cid, map);
    func_free_01F20770(&x, &z, func_free_01F23EC0, &cid);
}

void func_free_01F23FF0(void)
{
    int joint = 0;
    while ((joint = func_0015B628(D_free_01F801E8, 100, 100, joint)) >= 0) {
        int field, angle;
        field = func_0014F398(100, 100);
        func_0014F5E8(field, 0);
        func_0014F610(field, 180);
        func_0014F638(field, 0);
        angle = func_0014F758(field);
        func_0014F500(field);
        if (angle < 0)
            break;
        func_free_01F67208(func_00159D20(), joint, -angle * 65536 / 360);
        while (func_free_01F67118(func_00159D20(), joint))
            hhTaskTrans();
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0618);

static inline void set_npc_move_only(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "ＮＰＣは移動しかできないようにしますか。");
    choice = func_free_01F20CD8(100, 100);
    func_0014C610(win);
    if (choice >= 0)
        func_free_01F35698(choice == 0);
}

void func_free_01F24108(void)
{
    set_npc_move_only();
    return;
}

static inline void choose_autoplay(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "オートプレイモードにしますか？");
    choice = func_free_01F20CD8(100, 100);
    func_0014C610(win);
    if (choice >= 0) {
        func_free_01F39AA8(choice);
        func_0012A4B8(0, 32, choice == 0);
    }
}

void func_free_01F24180(void)
{
    choose_autoplay();
    return;
}

static inline void attach_to_head(int cid)
{
    func_free_01F4BF60(cid, 4, D_free_01FA0670, 0);
}

void func_free_01F24208(void)
{
    attach_to_head(func_00159D20());
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0670);

INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", free_debug_actionbooking);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA06B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA06C8);

#define DEGREE (PI / 180.0f)

void func_free_01F24640(void *arg, void (*changed)(void *arg, Vec4 *direction), Vec4 *direction)
{
    char text[128];
    HHObject *base = func_free_01F24A80((HHCamera *)*(HHObject **)func_00139138());
    HHObject *marker = func_free_01F24D30(base);
    HHObject *turn = func_free_01F24B40(base);
    HHObject *ring = func_free_01F24B40(base);
    float size, pitch, yaw, level;
    int win, buttons;
    hhObjectEulerSet(ring, 0x4000, 0, 0);
    size = ring->scale[0];
    win = func_0014C5D0(392, 360, 5, 3, -1);
    direction->w = 0;
    sceVu0Normalize((float *)direction, (float *)direction);
    pitch = func_001B5360(direction->y);
    yaw = func_001B5378(direction->z, direction->x);
    goto show;
    do {
        float scale;
        WorldPos *pos;
        buttons = func_0012A390(0);
        if (buttons & 0x4000) {
            pitch += DEGREE;
            if (pitch > PI / 2)
                pitch = PI / 2;
        } else if (buttons & 0x1000) {
            pitch -= DEGREE;
            if (pitch < -PI / 2)
                pitch = -PI / 2;
        }
        if (buttons & 0x2000) {
            yaw += DEGREE;
            while (yaw >= PI * 2)
                yaw -= PI * 2;
        } else if (buttons & 0x8000) {
            yaw -= DEGREE;
            while (yaw <= -PI * 2)
                yaw += PI * 2;
        }
        hhObjectEulerSet(turn, 0, rad2ang(-yaw), 0);
        pos = &D_free_01F801F0;
        pos->y = func_001B51E8(-pitch);
        ring->flags |= 0x440000;
        *(WorldPos *)ring->pos = *pos;
        scale = size * cosf(pitch);
        ring->scale[0] = ring->scale[1] = ring->scale[2] = scale;
        ring->flags |= 0x440000;
        ring->flags = (ring->flags & ~0x200000) |
            ((ring->scale[0] != 1.0f || ring->scale[1] != 1.0f || ring->scale[2] != 1.0f) << 21);
        if (buttons & 0xF000) {
        show:
            direction->y = func_001B51E8(pitch);
            direction->x = cosf(pitch) * cosf(yaw);
            level = cosf(pitch);
            level *= func_001B51E8(yaw);
            direction->z = level;
            direction->w = 0;
            func_free_01F24E28(marker, direction);
            if (changed)
                changed(arg, direction);
            func_0014C760(win);
            func_001BE248(text, "x:%8.5f\ny:%8.5f\nz:%8.5f", direction->x, direction->y, direction->z);
            func_0014C670(win, text);
        }
        hhTaskTrans();
    } while (!(func_0012A358(0) & 0xF0));
    func_0014C610(win);
    func_free_01F24D18(turn);
    func_free_01F24D18(ring);
    func_free_01F24E10(marker);
    hhObjectDestroy(base);
}

static inline void set_marker_position(HHObject *obj, GimmickPos *pos)
{
    *(GimmickPos *)obj->pos = *pos;
    obj->flags |= 0x440000;
}

extern float (*func_00111B68(HHCamera *self))[4];

HHObject *func_free_01F24A80(HHCamera *camera)
{
    Vec4 direction, pos;
    sceVu0FMATRIX matrix;
    HHObject *obj;

    func_001339E0(matrix, func_00111B68(camera));
    direction.x = direction.y = 0.0f;
    direction.w = 1.0f;
    direction.z = func_00112FF8(camera) / 100.0f;
    sceVu0ApplyMatrix(&pos.x, matrix, &direction.x);
    obj = hhObjectCreate();
    set_marker_position(obj, (GimmickPos *)&pos);
    return obj;
}

HHObject *func_free_01F24B40(HHObject *parent)
{
    HHObject *marker;
    short *points = func_0014A420(30 * 2 * sizeof(short));
    int i;
    for (i = 0; i < 30; i++) {
        float angle = i * (PI * 2) / 29.0f;
        points[2 * i] = cosf(angle) * 1000.0f;
        points[2 * i + 1] = func_001B51E8(angle) * 1000.0f;
    }
    marker = hhPrimCreate(10);
    func_0012B458(marker);
    func_0012B7A0(marker);
    hhPrimAddFLines(marker, points, 0x8000FF00, 30);
    func_0012B4A8(marker);
    func_00122A40(marker, 0);
    *(WorldPos *)marker->pos = D_free_01F80200;
    marker->flags |= 0x440000;
    hhObjectEulerSet(marker, 0, 0, 0);
    marker->scale[0] = marker->scale[1] = marker->scale[2] = 0.001f;
    marker->flags |= 0x440000;
    marker->flags = (marker->flags & ~0x200000) |
        ((marker->scale[0] != 1.0f || marker->scale[1] != 1.0f || marker->scale[2] != 1.0f) << 21);
    func_001213D8(marker, 1);
    func_0014A530(points);
    func_001214E0(marker, parent);
    return marker;
}

void func_free_01F24D18(HHObject *object)
{
    hhObjectDestroy(object);
}

extern short D_free_01F80210[];

HHObject *func_free_01F24D30(HHObject *parent)
{
    HHObject *marker = hhPrimCreate(10);
    func_0012B458(marker);
    func_0012B7A0(marker);
    hhPrimAddFTri(marker, D_free_01F80210, 0x800000FF);
    func_0012B4A8(marker);
    func_00122A40(marker, 0);
    hhObjectEulerSet(marker, 0, 0, 0);
    marker->scale[2] = 0.005f;
    marker->scale[1] = 0.005f;
    marker->scale[0] = 0.005f;
    marker->flags |= 0x440000;
    marker->flags = (marker->flags & ~0x200000) |
        ((marker->scale[0] != 1.0f || marker->scale[1] != 1.0f || marker->scale[2] != 1.0f) << 21);
    func_001213D8(marker, 1);
    func_001214E0(marker, parent);
    return marker;
}

void func_free_01F24E10(HHObject *object)
{
    hhObjectDestroy(object);
}

void func_free_01F24E28(HHObject *object, Vec4 *offset)
{
    Vec4 pos;
    pos.x = -offset->x;
    pos.y = -offset->y;
    pos.z = -offset->z;
    object->flags |= 0x440000;
    *(WorldPos *)object->pos = *(WorldPos *)&pos;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA06F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0700);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0708);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0718);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0720);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0728);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0730);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0740);

static inline int light_level(float value)
{
    return -floorf(-(value * 1000.0f));
}

void func_free_01F24E88(void)
{
    char text[288];
    Vec4 angles;
    int choice;
    while ((choice = func_free_01F20C60(50, 50, D_free_01F8024C)) >= 0) {
        struct DebugCharaLight *light;
        CharaEnv *env;
        int win;
        D_free_01F8024C = choice;
        choice = func_0015B628(D_free_01F7EFF8, 50, 50, D_free_01F80250);
        if (choice < 0)
            continue;
        D_free_01F80250 = choice;
        light = func_free_01F6D630(D_free_01F8024C, func_free_01F4D128(D_free_01F8024C), D_free_01F80250);
        choice = func_0015B628(D_free_01F80220, 50, 50, light->mode);
        if (choice < 0)
            continue;
        light->mode = choice;
        env = func_free_01F62A88(D_free_01F8024C);
        env->fixed_light = 1;
        env->color.x = light->color[0];
        env->color.y = light->color[1];
        env->color.z = light->color[2];
        func_free_01F5D350(env->directional, &env->color);
        env->direction.x = light->direction[0];
        env->direction.y = light->direction[1];
        env->direction.z = light->direction[2];
        switch (light->mode) {
        case 1:
            func_free_01F58870(&env->direction, -fmCharaRotGet(D_free_01F8024C));
            break;
        case 2:
            if (func_free_01F5A790(&angles, NULL)) {
                func_free_01F58910(&env->direction, -rad2ang(angles.x));
                func_free_01F58870(&env->direction, -rad2ang(angles.y));
            }
            break;
        }
        func_free_01F24640(env, NULL, &env->direction);
        switch (light->mode) {
        case 1:
            func_free_01F58870(&env->direction, fmCharaRotGet(D_free_01F8024C));
            break;
        case 2:
            if (func_free_01F5A790(&angles, NULL)) {
                func_free_01F58870(&env->direction, rad2ang(angles.y));
                func_free_01F58910(&env->direction, rad2ang(angles.x));
            }
            break;
        }
        light->color[0] = env->color.x;
        light->color[1] = env->color.y;
        light->color[2] = env->color.z;
        light->direction[0] = env->direction.x;
        light->direction[1] = env->direction.y;
        light->direction[2] = env->direction.z;
        hhTaskTrans();
        env->fixed_light = 0;
        win = func_0014C5D0(100, 100, 16, 8, -1);
        func_001BE248(text, "色   - Ｒ：%d\n       Ｇ：%d\n       Ｂ：%d\n位置 - Ｘ：%f\n       Ｙ：%f\n       Ｚ：%f\n属性     ：%s\n",
                      light_level(light->color[0]), light_level(light->color[1]), light_level(light->color[2]),
                      light->direction[0], light->direction[1], light->direction[2], D_free_01F80220[light->mode]);
        func_0014C6B0(win, text);
        func_0014C7A0(win);
        func_0014C610(win);
    }
}

void func_free_01F252A8(void)
{
    func_free_01F63FA0(0);
    func_free_01F21378();
    func_free_01F63FA0(1);
}

void func_free_01F252D0(void)
{
    int cid, kind, field, interval;
    while ((cid = func_free_01F20C48(30, 65)) >= 0) {
        kind = func_0015B628(D_free_01F80258, 30, 65, 0);
        if (kind < 0)
            break;
        kind++;
        field = func_0014F398(30, 65);
        func_0014F5E8(field, 1);
        func_0014F610(field, 1000);
        func_0014F638(field, 1);
        interval = func_0014F758(field);
        func_0014F500(field);
        if (interval < 0)
            break;
        fcAIStateSufUpdateIntervalSet(cid, kind, interval);
    }
}

void func_free_01F253B0(void)
{
    Vec4 pos;
    int cid;
    for (;;) {
        cid = func_free_01F20C48(40, 40);
        if (cid < 0)
            return;
        edit_character_position(cid, &pos);
        func_free_01F4EEC8(cid, &pos, 0);
        func_free_01F4EF60(cid);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA07F0);

static inline void edit_unit_status(void)
{
    char buf[80];
    int index = 0;
    int menu = func_0014DAB0(64, 64, 7, 5, -1);
    for (;;) {
        int i, unit, state;
        func_0014E3C0(menu);
        for (i = 0; i < 5; i++) {
            unit = D_free_01F80270[i];
            if (func_0015CFC8(unit))
                func_001507C8(buf, (const unsigned char *)"%s…ロスト\n", func_0015D7F8(unit));
            else if (func_0015CFF0(unit)) {
                int current = func_0015D170(unit);
                func_001507C8(buf, (const unsigned char *)"%s…%3D\n", func_0015D7F8(unit), current);
            } else
                func_001507C8(buf, (const unsigned char *)"%s…未登場\n", func_0015D7F8(unit));
            func_0014DCB0(menu, buf);
        }
        index = func_0014DDF8(menu, index);
        if (index < 0)
            break;
        unit = D_free_01F80270[index];
        state = 2;
        if (!func_0015CFC8(unit))
            state = func_0015CFF0(unit) != 0;
        switch (func_0015B628(D_free_01F80288, 0x4000, 100, state)) {
        case 0:
            if (state)
                func_0014FC38("未登場には戻せません");
            break;
        case 1: {
            int current = func_0015D170(unit);
            int value = func_0014F9D8(0x4000, 0x4000, current, 0, func_0015D150(unit), 1, NULL, NULL);
            if (value >= 0) {
                func_0015CFA0(unit);
                func_0015D190(unit, value);
            }
            break;
        }
        case 2:
            func_0015CF78(unit);
            break;
        }
    }
    func_0014DC50(menu);
}

void func_free_01F25488(void)
{
    edit_unit_status();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0840);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0850);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0860);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0880);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0890);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA08A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA08B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA08D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA08E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA08F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0908);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0918);

static inline void run_scenario_events(void)
{
    int event = 0;
    int music;
    func_0014FC38("シナリオ開始イベントはメモリ制限がきついです\nマップ番号４４での実行を推奨します。");
    func_0014FC38(D_free_01FA0980);
    func_free_01F748D0();
    func_free_01F58178(0);
    music = func_free_01F410A8();
    if (music)
        func_00110848();
    while ((event = func_0015B628(D_free_01F80298, 0x4000, 100, event)) >= 0) {
        hhTaskSleep(10);
        func_0014A910();
        func_free_01F3E370(event + 1);
        hhTaskSleep(10);
        func_0014A910();
    }
    func_free_01F40D00(music);
    func_free_01F58178(1);
    func_free_01F74830();
}

void func_free_01F256F8(void)
{
    run_scenario_events();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0980);

static inline void test_battle_event(const char *warning, void (*event)(void))
{
    int music;
    func_0014FC38(warning);
    func_free_01F748D0();
    func_free_01F58178(0);
    music = func_free_01F410A8();
    if (music)
        func_00110848();
    event();
    func_free_01F40D00(music);
    func_free_01F58178(1);
    func_free_01F74830();
}

void func_free_01F257D8(void)
{
    test_battle_event("これ以降\nフリーモードの動作は保証されません\n戦闘イベントの動作もあんまり保証されません",
                      func_00103888);
    return;
}

void func_free_01F25850(void)
{
    test_battle_event(D_free_01FA0980, func_00103460);
    return;
}

void func_free_01F258C8(void)
{
    test_battle_event(D_free_01FA0980, func_00102FF0);
    return;
}

void func_free_01F25940(void)
{
    test_battle_event(D_free_01FA0980, func_001026C8);
    return;
}

void func_free_01F259B8(void)
{
    test_battle_event(D_free_01FA0980, func_00102B80);
    return;
}

void func_free_01F25A30(void)
{
    int choice = 0;
    while ((choice = func_0015B628(D_free_01F7F0D8, 0x4000, 0x4000, choice)) > 0) {
        func_free_01F748D0();
        func_free_01F58178(0);
        func_free_01F3E098(choice);
        func_free_01F58178(1);
        func_free_01F74830();
    }
}

void func_free_01F25AA8(void)
{
    int i, j;
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    func_0014C670(win, "　　　　　シアレミゲ冬リマ日青加ヒトケカペ");
    for (i = 1; i <= 16; i++) {
        func_0014C6B0(win, D_free_01FA0A38, func_001695D8(0, i));
        for (j = 1; j <= 16; j++)
            func_0014C670(win, func_001682D0(i, j) ? D_free_01FA0A40 : D_free_01FA0A48);
        func_0014C670(win, D_free_01F9FC40);
    }
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F25BB0(void)
{
    int choice, index = 0;
    while ((choice = func_0015B628(D_free_01F802E8, 100, 100, index)) >= 0) {
        int cid;
        index = choice;
        cid = index + 1;
        choice = func_0015B628(D_free_01F802D0, 100, 100, func_00166B80(cid));
        if (choice < 0)
            break;
        func_00166BA0(cid, choice);
        fcAIStateAbort(cid);
        fcAIStateDebugTaskRestart(cid);
        if (choice != 1)
            fmCharaWarp(cid, 31, &D_free_01F80330, 0);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0A98);

static inline void print_angle(int rotation, int *window)
{
    int angle = (rotation * 3600 + 0x7E90) / 65536;
    int degrees = angle / 10;
    int tenths = angle % 10;
    int win = *window;
    func_0014C760(win);
    func_0014C6B0(win, "角度 %3d.%d 度", degrees, tenths);
}

void func_free_01F25C88(int rotation, int *window)
{
    print_angle(rotation, window);
    return;
}

void func_free_01F25D28(void)
{
    int index, win, field, value;
    while ((index = func_0015B628(D_free_01F80340, 50, 100, D_free_01F80390)) >= 0) {
        D_free_01F80390 = index;
        win = func_0014C5D0(100, 160, 12, 1, -1);
        value = D_free_01F80378[index]();
        field = func_0014F398(100, 100);
        func_0014F5E8(field, 1);
        func_0014F610(field, 0x8000);
        func_0014F638(field, value);
        func_0014F730(field, func_free_01F25C88, &win);
        value = func_0014F758(field);
        func_0014F500(field);
        func_0014C610(win);
        if (value < 0)
            break;
        D_free_01F80360[index](value);
    }
}

#ifdef NON_MATCHING /* Stack frame and spot lookup registers differ. */
void func_free_01F25E48(void)
{
    MovePlan plan;
    struct SpotMatch list[64];
    for (;;) {
        int cid = func_free_01F20C48(50, 50);
        int map, count, menu, i, index;
        GimmickSpot *spot;
        if (cid < 0)
            break;
        map = func_0015C140(50, 50);
        if (map < 0)
            continue;
        count = func_free_01F703A8(map, cid, list, 64);
        menu = func_0014DAB0(0x4000, 50, 20, 8, -1);
        for (i = 0; i < count; i++) {
            int number = list[i].number;
            const char *name = func_free_01F3AC18(number);
            spot = list[i].spot;
            func_0014DD50(menu, D_free_01FA06B8, number, name, spot->pos[cid].x, spot->pos[cid].z);
        }
        index = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (index < 0)
            continue;
        spot = list[index].spot;
        func_001BD148(&plan, 0, sizeof(plan));
        plan.kind = MOVE_SPOT;
        plan.x4 = MOVE_MODE_1;
        plan.x8 = 0;
        plan.map = map;
        plan.pos.x = spot->pos[cid].x / 100.0f;
        plan.pos.z = spot->pos[cid].z / 100.0f;
        plan.count = spot->count;
        if (spot->attr & 1) {
            plan.flags = 1;
            plan.rot = spot->rot;
        }
        for (i = 0; i < spot->count; i++) {
            plan.path[i].x = spot->path[i].x / 100.0f;
            plan.path[i].z = spot->path[i].z / 100.0f;
        }
        fmCharaMoveAuto(cid, &plan);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F25E48);
#endif

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0AB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0AE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0B00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0B20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0B40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0B60);

void free_debug_whattodo(void)
{
    char buf[48];
    int cid;
    int win = func_0014C5D0(0x4000, 0x4000, 22, 16, -1);
    for (cid = 1; cid < CP_MAX; cid++) {
        int number = fcAIStateLastIMGet(cid);
        int target = fcAIStateLastTargetGet(cid);
        const char *name;
        int action;
        buf[0] = 0;
        if (number >= 0) {
            func_free_01F3AAF0(number, target, buf);
            buf[28] = 0;
        }
        func_free_01F3AC30(number, target, buf);
        buf[24] = 0;
        if (number == 1) {
            char *end = buf + func_001BE7EC(buf);
            Im *im = _fcAIStateIMArgGet(cid, __FUNCTION__);
            func_001BE248(end, ":%2d,%4d", im->go.map, im->go.arg);
        }
        name = func_0015C110(cid);
        action = fcAIStateActionGet(cid);
        func_0014C6B0(win, "%8s：%04d %s：%s\n", name, action, fcAIStateTrapIgnoreCheck(cid) ? D_free_01FA0A48 : D_free_01FA0A40, buf);
    }
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F26258(void)
{
    for (;;) {
        int cid = func_free_01F20C60(50, 50, D_free_01F803A8);
        if (cid < 0)
            break;
        D_free_01F803A8 = cid;
        for (;;) {
            int kind = func_0015B628(D_free_01F7EFF8, 50, 50, D_free_01F803AC);
            int win, i, map;
            Vec4 pos;
            struct DebugLightRow { float x0, x4, values[4], x18, x1C; } *table;
            float *values;
            if (kind < 0)
                break;
            D_free_01F803AC = kind;
            table = func_free_01F6D5E8(D_free_01F803A8, kind);
            fmCharaPosGet(D_free_01F803A8, &pos);
            map = func_free_01F6FAE8(func_free_01F648B8(func_free_01F4D128(D_free_01F803A8), &pos)) - 1;
            values = table[map].values;
            win = func_0014C5D0(30, 50, 20, 1, -1);
            for (i = 0; i < 4; i++) {
                int editor, value;
                func_0014C760(win);
                func_0014C6B0(win, D_free_01FA0BC8, D_free_01F80398[i], map,
                          (int)-floorf(-(values[0] * 1000.0f)), (int)-floorf(-(values[1] * 1000.0f)),
                          (int)-floorf(-(values[2] * 1000.0f)), (int)-floorf(-(values[3] * 1000.0f)));
                editor = func_0014F398(100, 100);
                func_0014F5E8(editor, 0);
                func_0014F610(editor, 1000);
                func_0014F638(editor, -floorf(-(values[i] * 1000.0f)));
                func_0014F730(editor, (void (*)(int, void *))func_free_01F217F0, &values[i]);
                value = func_0014F758(editor);
                func_0014F500(editor);
                if (value < 0)
                    break;
            }
            func_0014C610(win);
        }
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0BC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0BC8);

void func_free_01F264C8(void)
{
    int choice;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "カメラの自動切り替えを有効にしますか。");
    choice = func_free_01F20CD8(100, 100);
    func_0014C610(win);
    if (choice >= 0)
        func_free_01F5A4C8(choice);
}

void func_free_01F26550(void)
{
    int choice = func_0015B610(D_free_01F803B0, 100, 100);
    if (choice >= 0) {
        Vec4 pos;
        int map;
        choice++;
        map = func_free_01F4D128(func_00159D20());
        fmCharaPosGet(func_00159D20(), &pos);
        func_free_01F4C4C8(choice, map, &pos, 0);
    }
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0C18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0C20);

#ifdef NON_MATCHING /* Matches once an unused 16 byte local fills the frame. */
static inline void edit_map_lighting(void)
{
    int map;
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "どこの電気をいぢりますか");
    map = func_0015B610(D_free_01F7F010, 0x4000, 100);
    if (map > 0) {
        int light = func_0015B628(D_free_01F803F8, 100, 100, func_free_01F413A8(map));
        if (light >= 0)
            func_free_01F41388(map, light);
    }
    func_0014C610(win);
}

void func_free_01F265D0(void)
{
    edit_map_lighting();
    return;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F265D0);
#endif

void func_free_01F26680(void)
{
    struct DebugLine line;
    struct { int value; } x, z;     /* plain ints get an unset alias set here (notes/BUILD.md) */
    for (;;) {
        struct DebugDoor *doors = func_free_01F6E0A8();
        struct DebugDoor *door;
        int menu = func_0014DAB0(0x4000, 50, 21, 8, -1);
        int choice, win;
        for (door = doors; door->from; door++)
            func_0014DD50(menu, "%s−%s\n", D_free_01F7F010[door->from], D_free_01F7F010[door->to]);
        choice = func_0014DDF8(menu, D_free_01FB6228);
        func_0014DC50(menu);
        if (choice < 0)
            break;
        D_free_01FB6228 = choice;
        door = &doors[choice];
        line.points = door->line;
        line.prim = hhPrimCreate(10);
        func_00122A40(line.prim, 0);
        func_001213D8(line.prim, 1);
        line.prim->pos[0] = 0;
        line.prim->pos[1] = 0;
        line.prim->flags |= 0x440000;
        line.prim->pos[2] = 0;
        hhObjectEulerSet(line.prim, 0x4000, 0, 0);
        line.prim->scale[0] = line.prim->scale[1] = line.prim->scale[2] = 0.01f;
        line.prim->flags |= 0x440000;
        line.prim->flags = (line.prim->flags & ~0x200000) |
            ((line.prim->scale[0] != 1.0f || line.prim->scale[1] != 1.0f || line.prim->scale[2] != 1.0f) << 21);
        func_001229B8(line.prim, 2, 2);
        win = func_0014C5D0(10, 40, 20, 1, -1);
        func_0014C760(win);
        func_0014C6B0(win, "基準ラインの設定");
        x.value = door->line[0];
        z.value = door->line[1];
        func_free_01F20770(&x.value, &z.value, func_free_01F269B0, &line);
        x.value = door->line[2];
        z.value = door->line[3];
        func_free_01F20770(&x.value, &z.value, func_free_01F26A30, &line);
        func_0014C760(win);
        func_0014C6B0(win, "%sのポイント設定", D_free_01F7F010[door->from]);
        x.value = door->from_x;
        z.value = door->from_z;
        func_free_01F20770(&x.value, &z.value, func_free_01F26AB0, &line);
        door->from_x = *(short *)&x.value;
        door->from_z = *(short *)&z.value;
        func_0014C760(win);
        func_0014C6B0(win, "%sのポイント設定", D_free_01F7F010[door->to]);
        x.value = door->to_x;
        z.value = door->to_z;
        func_free_01F20770(&x.value, &z.value, func_free_01F26AC0, &line);
        door->to_x = *(short *)&x.value;
        door->to_z = *(short *)&z.value;
        func_0014C610(win);
        hhObjectDestroy(line.prim);
    }
}

void func_free_01F269B0(int x, int y, struct DebugLine *line)
{
    func_0012B458(line->prim);
    func_0012B7A0(line->prim);
    hhPrimAddFLine(line->prim, x, y, line->points[2], line->points[3], 0x8000FF00);
    func_0012B4A8(line->prim);
    line->points[0] = x;
    line->points[1] = y;
}

void func_free_01F26A30(int x, int y, struct DebugLine *line)
{
    func_0012B458(line->prim);
    func_0012B7A0(line->prim);
    hhPrimAddFLine(line->prim, line->points[0], line->points[1], x, y, 0x8000FF00);
    func_0012B4A8(line->prim);
    line->points[2] = x;
    line->points[3] = y;
}

void func_free_01F26AB0(int x, int y, short **data)
{
    (*data)[5] = x;
    (*data)[6] = y;
}

void func_free_01F26AC0(int x, int y, short **data)
{
    (*data)[8] = x;
    (*data)[9] = y;
}

static inline void start_debug_motion(int cid, const char *caller)
{
    func_free_01F4B708(cid, 0x600, caller);
}

void free_debug_extmove(void)
{
    start_debug_motion(func_00159D20(), __FUNCTION__);
    return;
}

void func_free_01F26B00(void)
{
    int cid, need;
    int win = func_0014C5D0(0x4000, 0x4000, 9, 1, -1);
    func_0014C6B0(win, "充足度を回復します。");
    func_0014C7A0(win);
    func_0014C610(win);
    for (cid = 1; cid <= 16; cid++)
        for (need = 1; need <= 5; need++)
            func_00180330(cid, need, 100);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0CB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0CC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0CD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0CE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0CF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0D08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0D10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0D18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0D28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0D38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0D48);

void func_free_01F26BA0(void)
{
    int i;
    int win = func_0014C5D0(0x4000, 0x4000, 13, 9, -1);
    func_0014C6B0(win, "＜%sモード＞\n", D_free_01F80408[func_00167EE0()]);
    func_0014C6B0(win, "モード名　　　　　[ 得点 ]\n");
    for (i = 1; i < 8; i++)
        func_0014C6B0(win, "%-16s　[%6d]\n", D_free_01F80408[i], func_00167F28(i));
    func_001433A8("%s:(%d)\n", D_free_01F9FDA0, 0x1524);
    do {
        hhTaskTrans();
    } while (!(D_00215804 & 0xFF));
    func_0014C610(win);
}

static inline void configure_display(void)
{
    int mode = func_001421E8();
    if (func_0015B628(D_free_01F80438, 100, 100, mode) >= 0)
        func_001421D8(mode);
}

void func_free_01F26C98(void)
{
    configure_display();
    return;
}

void func_free_01F26CE8(void)
{
    int cid;
    while ((cid = func_free_01F20C48(100, 100)) >= 0) {
        int field, money;
        field = func_0014F398(100, 100);
        func_0014F5E8(field, 0);
        func_0014F610(field, 1000000);
        func_0014F638(field, func_001657F0(cid));
        money = func_0014F758(field);
        func_0014F500(field);
        if (money >= 0)
            func_00165810(cid, money);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0DA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0DC0);

static inline void advance_shopping_time(Im *im)
{
    if (im->number == 1)
        func_free_01F3B170(im, 10);
}

void free_debug_timeslipshoppingdance(void)
{
    advance_shopping_time(_fcAIStateIMArgGet(func_00159D20(), __FUNCTION__));
    return;
}

static inline void reload_map_points(void)
{
    int win = func_0014C5D0(0x4000, 0x4000, 20, 1, -1);
    func_0014C6B0(win, "マップポイントリロード中");
    func_free_01F6F718();
    func_0014C760(win);
    func_0014C6B0(win, "マップポイントを読み込みました");
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F26DE0(void)
{
    reload_map_points();
    return;
}

static inline void warp_selected(int cid)
{
    if (cid >= 0)
        fmCharaWarp(cid, 39, &D_free_01F80450, 0);
}

void func_free_01F26E58(void)
{
    warp_selected(func_free_01F20C48(100, 100));
    return;
}

static inline void set_map_effect_value(int value, int *index)
{
    func_free_01F5F160(*index, value);
}

void func_free_01F26E98(int value, void *index)
{
    set_map_effect_value(value, index);
    return;
}

void func_free_01F26EC0(void)
{
    int choice;
    while ((choice = func_0015B628(D_free_01F80460, 0x4000, 100, D_free_01F804FC)) >= 0) {
        int field;
        D_free_01F804FC = choice;
        field = func_0014F398(100, 100);
        func_0014F5E8(field, 0);
        func_0014F610(field, 100000);
        func_0014F638(field, func_free_01F5F148(D_free_01F804FC));
        func_0014F730(field, func_free_01F26E98, &D_free_01F804FC);
        func_0014F758(field);
        func_0014F500(field);
    }
}

static inline void set_report_value(int value, int *index)
{
    func_00167A90(*index, value);
}

void func_free_01F26F88(int value, void *index)
{
    set_report_value(value, index);
    return;
}

void func_free_01F26FB0(void)
{
    int choice;
    while ((choice = func_0015B628(D_free_01F80500, 0x4000, 100, D_free_01F80514)) >= 0) {
        int field;
        D_free_01F80514 = choice;
        field = func_0014F398(100, 100);
        func_0014F5E8(field, func_00167B58(D_free_01F80514));
        func_0014F610(field, func_00167B28(D_free_01F80514));
        func_0014F638(field, func_00167AF8(D_free_01F80514));
        func_0014F730(field, func_free_01F26F88, &D_free_01F80514);
        func_0014F758(field);
        func_0014F500(field);
    }
}

void func_free_01F27088(void)
{
    switch (func_free_01F20CD8(100, 100)) {
    case 0:
        func_free_01F49328();
        return;
    case 1:
        func_free_01F49340();
        break;
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0E40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0E58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0E78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0E98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0EB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0ED8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0EF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0F18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0F40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0F68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0F90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0FB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA0FE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1008);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1030);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1058);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1080);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA10A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA10D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA10F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1110);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1128);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1140);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1160);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1188);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA11A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA11B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA11D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA11F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1218);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1240);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1268);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1288);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA12B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA12D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA12F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1338);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1350);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1370);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1390);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA13B8);

#ifdef NON_MATCHING /* The remainder is copied once more and the call arguments are scheduled differently. */
void func_free_01F270E0(void)
{
    char text[128];
    Chara *chara;
    int count, index, win, shown;
    int cid = func_free_01F20C48(100, 100);
    if (cid < 0)
        return;
    index = 0;
    chara = func_001596F8(cid);
    count = func_00158108(cid);
    while (index < count) {
        if (chara->mem[index].id)
            break;
        index++;
    }
    if (index == count)
        return;
    win = func_0014C5D0(0x4000, 0x4000, 20, 10, -1);
    shown = -1;
    for (;;) {
        int buttons, i;
        if (shown != index) {
            shown = index;
            func_0015DDE8(cid, (Mem *)&chara->mem[index], 0, text, sizeof(text));
            func_0014C760(win);
            func_0014C6B0(win, "[%4d/%4d] type %d\n%4d <%3d %4d> %6d\n[%08x %08x] %3d\n%s\n",
                          index, count, chara->mem[index].id, chara->mem[index].event,
                          chara->mem[index].kind, chara->mem[index].value, chara->mem[index].time,
                          chara->mem[index].first, chara->mem[index].second, chara->mem[index].rank, text);
        }
        buttons = func_0012A358(0);
        if (buttons & 0x1000) {
            for (i = 1; i < count; i++) {
                int next = (index + i) % count;
                if (chara->mem[next].id) {
                    index = next;
                    break;
                }
            }
            if (i == count)
                return;
        }
        if (buttons & 0x4000) {
            for (i = 1; i < count; i++) {
                int next = (index + count - i) % count;
                if (chara->mem[next].id) {
                    index = next;
                    break;
                }
            }
            if (i == count)
                return;
        }
        if (buttons & 0x40)
            break;
        hhTaskTrans();
    }
    func_0014C610(win);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F270E0);
#endif

static inline void show_stages(void)
{
    int i;
    int win = func_0014C5D0(0x4000, 0x4000, 20, 10, -1);
    func_0014C6B0(win, "回数 Ev 戦闘  Fg\n");
    for (i = 0; i < 16; i++) {
        func_0014C6B0(win, "[%2d] %2d %2d/%2d %02x\n", i,
                      D_00333A30.free.stage[i].events, D_00333A30.free.stage[i].battles,
                      D_00333A30.free.stage[i].total, D_00333A30.free.stage[i].flags);
    }
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F273C8(void)
{
    show_stages();
    return;
}

void free_debug_motion_play(void)
{
    int selection;
    while ((selection = func_free_01F20C60(100, 100, D_free_01F80518)) >= 0) {
        D_free_01F80518 = selection;
        selection = func_0015B628(D_free_01F7EE50, 0x4000, 0x4000, D_free_01F8051C);
        if (selection >= 0) {
            D_free_01F8051C = selection;
            hhTaskSleep(30);
            func_free_01F4B708(D_free_01F80518, D_free_01F8051C * 16, __FUNCTION__);
        }
    }
}

void func_free_01F27538(int value, void *arg)
{
    func_free_01F5AAB0(value / 100.0f);
}

static inline void edit_camera_scale(void)
{
    float scale = func_free_01F5AAE0();
    int field = func_0014F398(100, 100);
    func_0014F5E8(field, 1);
    func_0014F610(field, 1000);
    func_0014F638(field, (int)-floorf(-(scale * 100.0f)));
    func_0014F730(field, func_free_01F27538, NULL);
    func_0014F758(field);
    func_0014F500(field);
}

void func_free_01F27568(void)
{
    edit_camera_scale();
    return;
}

static inline void test_labyrinth(const char *who)
{
    Vec4 pos;
    int map = func_free_01F59880();
    int menu = func_free_01F755E0();
    int enabled = func_free_01F74AF8();
    int previous = func_free_01F4D128(func_00159D20());
    int rot;
    fmCharaPosGet(func_00159D20(), &pos);
    rot = fmCharaRotGet(func_00159D20());
    fcAIStateSuspend(func_00159D20());
    func_00169C48(95, 20);
    func_free_01F749A0();
    func_free_01F74AE8(0);
    func_free_01F755D0(0);
    func_free_01F43E30(func_00159D20(), 25);
    fmCharaPosSet(func_00159D20(), &D_free_01F80520);
    fmCharaRotSet(func_00159D20(), 0);
    func_free_01F435B8(25, 0);
    func_free_01F4B748(func_00159D20(), 800, 1, who);
    hhTaskSleep(10);
    func_free_01F627F0(func_00159D20(), (const unsigned char *)D_free_01FA0670);
    func_free_01F5AAB0(0.0f);
    func_free_01F5A378(2);
    func_00169BE0(who, 95, 20);
    free_debug_motion_play();
    func_00169C48(95, 20);
    func_free_01F43E30(func_00159D20(), previous);
    fmCharaPosSet(func_00159D20(), &pos);
    fmCharaRotSet(func_00159D20(), rot);
    func_free_01F435B8(map, 0);
    func_00169BE0(who, 95, 20);
    fcAIStateResume(func_00159D20());
    func_free_01F74968();
    func_free_01F755D0(menu);
    func_free_01F74AE8(enabled);
}

void free_debug_kokoro_labyrinth_test(void)
{
    test_labyrinth(__FUNCTION__);
    return;
}

void func_free_01F27810(void)
{
    int id;
    while ((id = func_0015B610(D_free_01F80530, 0x4000, 0x4000)) > 0) {
        enum { archive_count = sizeof(D_free_01F80550) / sizeof(D_free_01F80550[0]) };
        int i, archives[archive_count];
        func_free_01F748D0();
        func_free_01F58178(0);
        for (i = 0; i < archive_count; i++)
            archives[i] = hhFileArchiveLoad(D_free_01F80550[i]);
        func_free_01F710B8(id);
        for (i = 0; i < archive_count; i++)
            func_00114F88(archives[i]);
        func_free_01F58178(1);
        func_free_01F5A4D8();
        func_free_01F74830();
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1488);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1498);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA14A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA14B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA14C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA14D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA14E0);

void func_free_01F278A0(void)
{
    fcAIStateAbortAll();
    func_0015B740("思考をリスタートしました。");
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1518);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1528);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1538);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1548);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1558);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1568);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1578);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1588);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1598);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA15A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA15B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA15C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA15D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA15E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA15F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1618);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1628);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1638);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1648);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1668);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1678);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1688);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1698);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA16A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA16B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA16C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA16D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA16E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA16F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1708);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1718);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1728);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1738);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1748);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1758);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1768);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1778);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1788);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1798);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA17A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA17B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA17C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA17D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA17E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA17F8);

static inline void test_character_parts(void)
{
    int selection;
    func_free_01F68038();
    while ((selection = func_free_01F20C60(50, 50, D_free_01F806D4)) > 0) {
        D_free_01F806D4 = selection;
        for (;;) {
            int i;
            int menu = func_0014DAB0(0x4000, 0x4000, 10, 8, -1);
            for (i = 0; i < 47; i++)
                func_0014DD50(menu, D_free_01FA17F8, D_free_01F80558[i].label);
            selection = func_0014DDF8(menu, D_free_01F806D0);
            func_0014DC50(menu);
            if (selection < 0)
                break;
            if (!selection) {
                func_free_01F5B318();
                break;
            }
            D_free_01F806D0 = selection;
            func_00105160("%s:%d\n", D_free_01F9FDA0, 0x1808);
            D_free_01F80558[D_free_01F806D0].apply(D_free_01F806D4, D_free_01F806D0);
            func_00105160("%s:%d\n", D_free_01F9FDA0, 0x180A);
        }
    }
    func_free_01F68048();
}

void func_free_01F278C8(void)
{
    test_character_parts();
    return;
}

void func_free_01F27A50(void)
{
    HHObject *object;
    while ((object = func_free_01F59BD0()) != NULL) {
        int on = func_0015B610(D_free_01F806D8, 100, 100);
        if (on >= 0)
            func_00123280(object, on);
    }
}

void func_free_01F27AB8(void)
{
    func_free_01F27A50();
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1808);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1818);

void func_free_01F27AD0(void)
{
    int rate[3];
    int cid;
    while ((cid = func_free_01F20C60(100, 100, D_free_01F806E4)) > 0) {
        RelOut *rel;
        int win, i, j;
        D_free_01F806E4 = cid;
        func_00153D80(D_free_01F806E4);
        rel = func_00155A78(D_free_01F806E4);
        win = func_0014C5D0(10, 25, 21, 16, -1);
        for (i = 1; i < 17; i++) {
            for (j = 0; j < 3; j++) {
                rate[j] = 0;
                if (rel->total[i][j]) {
                    rate[j] = rel->counted[i][j] * 100 / rel->total[i][j];
                    rate[j] = func_001523D8(rate[j], 0, 99);
                }
            }
            func_0014C6B0(win, "%5d:%3d/%3d %5d:%3d/%3d %5d:%3d/%3d\n",
                          func_00152C08(D_free_01F806E4, i), rel->counted[i][0], rel->total[i][0],
                          func_00152C40(D_free_01F806E4, i), rel->counted[i][1], rel->total[i][1],
                          func_00152C78(D_free_01F806E4, i), rel->counted[i][2], rel->total[i][2]);
        }
        func_0014C7A0(win);
        func_0014C610(win);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1850);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1868);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1888);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA18B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA18D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA18E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA18F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1900);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1910);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1920);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1930);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1948);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1958);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1970);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1990);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA19B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA19C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA19D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA19E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA19F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1A98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1AA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1AB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1AC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1AE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1B08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1B28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1B40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1B58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1B70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1B90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1BA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1BB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1BC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1BD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1BE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1BF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1C98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1CB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1CC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1CD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1CE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1CF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1D00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1D10);

static inline void test_sound_effects(void)
{
    int index = 0;
    func_00110A88(30);
    for (;;) {
        int menu = func_0014DAB0(0x4000, 50, 19, 8, -1);
        int i, handle;
        func_0014C268(menu, 32, 0);
        func_0014E258(menu, 8, 0);
        func_0014E258(menu, 16, 0);
        for (i = 0; i < 63; i++)
            func_0014DD50(menu, D_free_01FA17F8, D_free_01F806E8[i].name);
        index = func_0014DDF8(menu, index);
        func_0014DC50(menu);
        if (index <= 0)
            break;
        hhTaskSleep(30);
        handle = func_0010FBB0(D_free_01F806E8[index].id | 0x8000);
        hhTaskSleep(30);
        if (D_free_01F806E8[index].loop) {
            int win = func_0014C5D0(10, 10, 12, 1, -1);
            func_0014C268(win, 32, 0);
            func_0014C6B0(win, "○で止まります。[%d]", handle);
            do {
                hhTaskTrans();
            } while (!(func_0012A358(0) & 0x20));
            func_0010FEE0(handle);
            func_0014C610(win);
        }
    }
    func_00110A30(30);
}

void func_free_01F27CC8(void)
{
    test_sound_effects();
    return;
}

void func_free_01F27E88(void)
{
    func_00110A88(30);
}

static inline int motion_file_id(int motion)
{
    return ((func_00159D20() << 8) + motion) << 4;
}

void func_free_01F27EA0(void)
{
    int window[1];
    HHObject *body, *panel, *task;
    float speed;
    int i, shown, id;
    func_free_01F748D0();
    func_free_01F58178(0);
    func_free_01F66158(func_00159D20(), 1);
    func_free_01F63FA0(0);
    speed = fmCharaMotionSpeedGet(func_00159D20());
    func_free_01F66848(func_00159D20(), speed);
    body = func_free_01F62948(func_00159D20());
    object_note_set(body, func_free_01F28320);
    panel = hhPrimCreate(0x92);
    func_0012B7A0(panel);
    hhPrimAddFRect(panel, D_free_01F809E0, 0x80808080);
    func_0012B4A8(panel);
    func_001213D8(panel, 1);
    window[0] = func_0014C5D0(0x4000, 400, 20, 1, -1);
    task = func_001171F8((void *)func_free_01F28200, NULL, window);
    for (i = 0; i < 105; i++) {
        id = motion_file_id(i);
        if (func_00114AF0(id | 0x12000000) > 0) {
            int slot = (int)func_free_01F6D460(i);
            func_001433A8("Index %3d(%08x) - %2d/%2d\n", i, id, slot, slot + 16);
        }
    }
    shown = 0;
    i = 0;
    for (;;) {
        int buttons = func_0012A358(0);
        if (buttons & 0x20)
            func_free_01F281B8();
        if (buttons & 0x10)
            func_free_01F282E0();
        if (buttons & 2) {
            do {
                i++;
                if (i >= 105)
                    i = 0;
                id = motion_file_id(i);
            } while (func_00114AF0(id | 0x12000000) <= 0);
        }
        if (buttons & 1) {
            do {
                i--;
                if (i < 0)
                    i = 104;
                id = motion_file_id(i);
            } while (func_00114AF0(id | 0x12000000) <= 0);
        }
        if (buttons & 0x40)
            break;
        if (shown != i) {
            CharaEnv *env;
            shown = i;
            id = i << 4;
            env = func_free_01F62A88(func_00159D20());
            env->query[0] = 0;
            env->query[1] = 0;
            func_free_01F66318(func_00159D20(), id);
        }
        hhTaskTrans();
    }
    hhObjectDestroy(panel);
    func_001172A0(task);
    func_0014C610(window[0]);
    object_note_set(body, func_free_01F66A78);
    func_free_01F63FA0(1);
    func_free_01F58178(1);
    func_free_01F74830();
}

static inline void advance_motion_marker(void)
{
    HHObject *body = func_free_01F62948(func_00159D20());
    if (hhObjectMotionMarkerCurrentIndexGet(body) > 0)
        func_00127630(body);
}

void func_free_01F281B8(void)
{
    advance_motion_marker();
    return;
}

void func_free_01F28200(int value, int *window)
{
    char name[32];
    int win = *window;
    int motion = ((func_free_01F66720(func_00159D20()) & 0xFFFFFF) >> 4) & 0xFFF;
    int frame = func_free_01F667B0(func_00159D20());
    int blend = func_free_01F66778(func_00159D20());
    const char *status = "再生中";
    if (blend) {
        frame = blend;
        status = "補間中";
    }
    func_001BED68(name, D_free_01F7EE50[motion], 20);
    name[20] = 0;
    func_0014C760(win);
    func_0014C6B0(win, "%2d(%-20s) %s %d", motion, name, status, frame);
}

void func_free_01F282E0(void)
{
    D_free_01F80A00 = func_free_01F206C0(&D_free_01F809E8, 3, D_free_01F80A00);
}

void func_free_01F28320(HHObject *self, void *work, int flags, short *note)
{
    if (flags & 8) {
        func_001433A8("NOTETRACK opcode=%08x\n", *note);
    } else if (flags & 5) {
        unsigned int marker = hhObjectMotionMarkerCurrentIndexGet(func_free_01F62948(func_00159D20()));
        CharaEnv *env = func_free_01F62A88(func_00159D20());
        env->current_motion = (env->current_motion & 0xFFFFFF) | (marker << 24);
        func_free_01F67B30(func_00159D20(), env->current_motion);
    }
    return;
}

static inline void edit_memory_decay(void)
{
    MemClock clock;
    int selection;
    func_00152370(&clock);
    selection = func_0015B628(D_free_01F80A08, 0x4000, 100, clock.mode);
    if (selection >= 0) {
        clock.mode = selection;
        if (!selection) {
            int field;
            field = func_0014F398(100, 100);
            func_0014F5E8(field, 1);
            func_0014F610(field, 99);
            func_0014F638(field, clock.rate);
            selection = func_0014F758(field);
            func_0014F500(field);
            if (selection < 0)
                return;
            clock.rate = selection;
        }
        func_00152390(&clock);
    }
}

void func_free_01F283D8(void)
{
    edit_memory_decay();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1DA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1DC0);

#ifdef NON_MATCHING /* The compiler allocates different registers for the event loop. */
static inline void show_event_list(void)
{
    int queue[3];
    int *events;
    int i, n, count;
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    n = func_free_01F3DF80(queue, 3);
    func_0014C6B0(win, "待機イベント：[");
    for (i = 0; i < n; i++)
        func_0014C6B0(win, " %02d", queue[i]);
    func_0014C6B0(win, "]\n");
    n = func_free_01F3E630(-1);
    events = func_0014A420(n * sizeof(int));
    count = func_free_01F3E708(events, n);
    func_0014C6B0(win, "状態一覧\n");
    for (i = 0; i < count; i++) {
        int event = events[i];
        const char *state;
        if (func_free_01F3DF40(event))
            state = "可";
        else
            state = func_free_01F3DF60(event) ? "−" : D_free_01F9E5E8;
        func_0014C6B0(win, "%02d%2s%2s ", event, func_001655D8(event) ? "済" : D_free_01F9E5E8, state);
        if ((i + 1) % 6 == 0)
            func_0014C6B0(win, D_free_01F9FC40);
    }
    func_0014C7A0(win);
    func_0014C610(win);
    func_0014A530(events);
}

void func_free_01F28490(void)
{
    show_event_list();
    return;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F28490);
#endif

static inline void preview_setting(void)
{
    int old = func_00167EE0();
    int choice;
    func_0017AE18(1);
    choice = func_0015B628(D_free_01F80A18, 100, 100, old);
    if (choice >= 0) {
        func_00167F00(choice);
        func_free_01F3DA10();
        func_free_01F3DAA0();
    }
    func_00167F00(old);
}

void func_free_01F28688(void)
{
    preview_setting();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1E48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1E60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1E78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1E90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1EB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1EC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1EE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1EF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F38);

static inline void show_basket_counts(void)
{
    int cid;
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    for (cid = 1; cid <= 16; cid++)
        func_0014C6B0(win, "%2d：%2d\n", cid, func_free_01F789E8(cid));
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F286F8(void)
{
    show_basket_counts();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1F98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1FA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1FB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1FC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1FE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1FE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1FF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA1FF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2000);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2008);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2028);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2030);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2058);

INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", free_debug_chara_param);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA23D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", jtbl_free_01FA23E0);

#ifdef NON_MATCHING /* Register allocation and scheduling differ. */
static inline void show_angel_list(void)
{
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    AngelEntry *entry = func_free_01F6D808();
    func_0014C6B0(win, "話数：%d\n", func_0015C948());
    for (; entry->uid; entry++)
        func_0014C6B0(win, "%-14s：%s\n", func_0015D7F8(entry->uid), func_00165630(entry->uid) ? "殲滅" : D_free_01FA07F0);
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F28FB0(void)
{
    show_angel_list();
    return;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F28FB0);
#endif

void func_free_01F290A8(void)
{
    int choice = 0, selection;
    AngelEntry *list = func_free_01F6D808();
    for (;;) {
        AngelEntry *p;
        int menu = func_0014DAB0(0x4000, 0x4000, 19, 8, -1);
        for (p = list; p->uid; p++) {
            const char *name = func_0015D7F8(p->uid);
            const char *flag = D_free_01FA07F0;
            if (func_00165630(p->uid))
                flag = D_free_01FA2408;
            func_0014DD50(menu, D_free_01FA2428, name, flag);
        }
        selection = func_0014DDF8(menu, choice);
        func_0014DC50(menu);
        if (selection < 0)
            break;
        choice = selection;
        p = &list[selection];
        selection = func_0015B628(D_free_01F80AD8, 0x4000, 0x4000, func_00165630(p->uid) != 0);
        switch (selection) {
        case 0:
            func_001656A8(p->uid);
            break;
        case 1:
            func_00165670(p->uid);
            break;
        }
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2408);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2410);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2420);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2428);

#ifdef NON_MATCHING /* The reservation menu compiles with different branches and saved registers. */
void func_free_01F29218(void)
{
    int menu, choice, n = 0;
    AngelEntry *list = func_free_01F6D808();
    AngelEntry *entry;
    menu = func_0014DAB0(0x4000, 0x4000, 19, 8, -1);
    for (entry = list; entry->uid; entry++) {
        const char *name = func_0015D7F8(entry->uid);
        const char *status = func_00165630(entry->uid) ? D_free_01FA2408 : D_free_01FA07F0;
        if (entry->uid == D_00333A30.free.next_angel)
            status = "予約中";
        func_0014DD50(menu, D_free_01FA2428, name, status);
        n++;
    }
    func_0014DD50(menu, "解除\n");
    choice = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    if (choice < 0)
        return;
    if (choice == n) {
        func_free_01F3EB48(0);
        func_0015B740("登場予約を解除しました。");
        return;
    }
    entry = &list[choice];
    if (func_00165630(entry->uid)) {
        func_0015B740("もう登場済みです。");
    } else {
        func_0015B740("登場予約を設定しました。");
        func_free_01F3EB48(entry->uid);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F29218);
#endif

void func_free_01F293C0(void)
{
    int item = 0, selection;
    while ((selection = item = func_0015B628(D_free_01F7F0D8, 0x4000, 0x4000, item)) >= 0) {
        selection = func_0015B628(D_free_01F80AE8, 0x4000, 0x4000, func_001655D8(item) != 0);
        switch (selection) {
        case 0:
            func_00165610(item);
            break;
        case 1:
            func_001655F0(item);
            break;
        }
    }
}

extern unsigned short D_0038D170[];

void func_free_01F29468(void)
{
    int i, j;
    D_0038D170[221] = 0xFFFF;
    for (i = 1; i <= 16; i++)
        for (j = 1; j <= 16; j++)
            func_001677E8(i, j, 1);
}

static inline void draw_sight_lines(void)
{
    HHObject *marker = hhPrimCreate(10);
    int i, j;
    Vec4 a, b;
    func_00122A40(marker, 0);
    func_001213D8(marker, 1);
    marker->pos[0] = 0;
    marker->pos[1] = 0;
    marker->pos[2] = 0;
    marker->flags |= 0x440000;
    hhObjectEulerSet(marker, 0x4000, 0, 0);
    marker->scale[0] = marker->scale[1] = marker->scale[2] = 0.01f;
    marker->flags |= 0x440000;
    marker->flags = (marker->flags & ~0x200000) |
        ((marker->scale[0] != 1.0f || marker->scale[1] != 1.0f || marker->scale[2] != 1.0f) << 21);
    func_001229B8(marker, 2, 2);
    func_0012B7A0(marker);
    for (i = 1; i < CP_MAX - 1; i++) {
        for (j = i + 1; j < CP_MAX; j++) {
            int map = func_free_01F4D128(i);
            if (func_free_01F590A0(map, func_free_01F4D128(j))) {
                int color = 0xFF0000FF;
                if (func_free_01F4F248(i, j))
                    color = 0xFFFF0000;
                fmCharaPosGet(i, &a);
                fmCharaPosGet(j, &b);
                hhPrimAddFLine(marker, a.x * 100.0f, a.z * 100.0f, b.x * 100.0f, b.z * 100.0f, color);
            }
        }
    }
    func_0012B4A8(marker);
    func_free_01F215B8();
    hhObjectDestroy(marker);
}

void func_free_01F294D8(void)
{
    draw_sight_lines();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2498);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA24A0);

static inline void show_character_memory(void)
{
    int cid;
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    func_0014C6B0(win, "   [海馬     ][新皮質   ][旧皮質   ][残り]");
    for (cid = 1; cid <= 16; cid++) {
        int h = func_00158088(cid, 1);
        int hmax = func_001585A8(cid);
        int n = func_00158088(cid, 2);
        int nmax = func_00158600(cid);
        int o = func_00158088(cid, 3);
        int omax = func_00158658(cid);
        func_0014C6B0(win, "%2d:[%4d/%4d][%4d/%4d][%4d/%4d][%4d]\n", cid, h, hmax, n, nmax, o, omax, func_00158088(cid, 0));
    }
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F296C8(void)
{
    show_character_memory();
    return;
}

static inline void play_phone_motions(const char *who)
{
    func_free_01F4B708(func_00159D20(), 0x3B0, who);
    func_free_01F4DDB0(func_00159D20(), 0x3B0);
    func_free_01F4B708(func_00159D20(), 0x10003B0, who);
    func_free_01F4DDB0(func_00159D20(), 0x10003B0);
    func_free_01F4B708(func_00159D20(), 0x20003B0, who);
    func_free_01F4DDB0(func_00159D20(), 0x20003B0);
}

void free_debug_keitaidenwa(void)
{
    play_phone_motions(__FUNCTION__);
    return;
}

void func_free_01F298C0(void)
{
    int choice = func_0015B628(D_free_01F80AF8, 0x4000, 0x4000, D_free_01F817D4);
    if (choice >= 0)
        D_free_01F817D4 = choice;
}

int func_free_01F29908(int cid)
{
    if (func_00159668(cid) || func_00159680(cid) || func_00159698(cid))
        return 0;
    return func_00159650(cid);
}

int func_free_01F29968(int cid)
{
    if (func_00159680(cid) || func_00159698(cid))
        return 0;
    return func_00159668(cid);
}

int func_free_01F299B8(int cid)
{
    if (func_00159668(cid) || func_00159698(cid))
        return 0;
    return func_00159680(cid);
}

int func_free_01F29A08(int cid)
{
    if (func_00159668(cid) || func_00159680(cid))
        return 0;
    return func_00159698(cid);
}

struct DebugParameter {
    const char *name;
    unsigned int mask;
    int (*score)(int);
    int sign;
};

struct DebugRelation {
    struct DebugParameter *param;
    int cid, other, window;
    DebugMemory *original;
    int count;
    unsigned int mask;
};

extern struct DebugParameter D_free_01F80B40[];

static inline void scale_memory(struct DebugRelation *data, int percent)
{
    Chara *chara = func_001596F8(data->cid);
    int i;
    for (i = 0; i < data->count; i++) {
        DebugMemory *mem = &data->original[i];
        if (mem->id && ((mem->first | mem->second) & data->mask)) {
            if (data->param->score(mem->kind) * data->param->sign > 0) {
                int value = mem->value * percent / 100;
                if (value < 1)
                    value = 1;
                if (value > 65535)
                    value = 65535;
                chara->mem[i].value = value;
            }
        }
    }
    func_00152ED8(data->cid);
    func_00153D80(data->cid);
}

void func_free_01F29A58(struct DebugRelation *data, int percent)
{
    scale_memory(data, percent);
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2518);

static inline void show_relation(int value, struct DebugRelation *data)
{
    func_free_01F29A58(data, value);
    func_0014C760(data->window);
    func_0014C6B0(data->window, "%s\n%s\n%-18s%6d\n", func_0015C110(data->cid),
                  data->param->name, "ＡＴ", func_00152BC8(data->cid));
    if (data->other) {
        func_0014C6B0(data->window, "%-8sへの友情　%6d\n%-8sへの性愛　%6d\n%-8sへの親愛　%6d\n",
                      func_0015C110(data->other), func_00152C08(data->cid, data->other),
                      func_0015C110(data->other), func_00152C40(data->cid, data->other),
                      func_0015C110(data->other), func_00152C78(data->cid, data->other));
    }
}

void func_free_01F29BA0(int value, struct DebugRelation *data)
{
    show_relation(value, data);
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2578);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2590);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA25A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA25C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA25D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA25F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2618);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2628);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2670);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2688);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA26A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA26B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA26C8);

static inline void edit_relation(void)
{
    struct DebugRelation data;
    int win, index = 0;
    data.cid = 0;
    win = func_0014C5D0(10, 10, 20, 1, -1);
    for (;;) {
        int cid, menu, i, size;
        data.other = 0;
        func_0014C760(win);
        func_0014C6B0(win, "誰のパラメータを変更しますか？");
        cid = func_free_01F20C60(40, 50, data.cid);
        if (cid < 0)
            break;
        data.cid = cid;
        func_0014C760(win);
        func_0014C6B0(win, "どのパラメータを変更しますか？");
        menu = func_0014DAB0(40, 50, 10, 8, -1);
        for (i = 0; i < 16; i++)
            func_0014DD50(menu, D_free_01FA17F8, D_free_01F80B40[i].name);
        index = func_0014DDF8(menu, index);
        func_0014DC50(menu);
        if (index < 0)
            break;
        data.param = &D_free_01F80B40[index];
        data.mask = data.param->mask;
        if (!data.mask) {
            func_0014C760(win);
            func_0014C6B0(win, "誰に対して行ないますか？");
            cid = func_free_01F20C60(40, 50, 0);
            if (cid < 0)
                break;
            data.other = cid;
            data.mask = 1U << cid;
        }
        func_0014C760(win);
        func_0014C6B0(win, "記憶強度倍率を％で指定して下さい");
        size = func_00158178(data.cid);
        data.original = func_0014A420(size);
        data.count = func_00158108(data.cid);
        func_001BCF94(data.original, func_001596F8(data.cid)->mem, size);
        data.window = func_0014C5D0(100, 100, 12, 6, -1);
        menu = func_0014F398(40, 50);
        func_0014F5E8(menu, 0);
        func_0014F610(menu, 100000);
        func_0014F638(menu, 100);
        func_0014F730(menu, (void (*)(int, void *))func_free_01F29BA0, &data);
        func_0014F758(menu);
        func_0014F500(menu);
        func_0014C610(data.window);
        func_0014A530(data.original);
    }
    func_0014C610(win);
}

void func_free_01F29CC0(void)
{
    edit_relation();
    return;
}

void func_free_01F29F38(void)
{
    func_0015D5F8();
    func_0015B740("新エヴァになりました。\n");
}

void func_free_01F29F60(void)
{
    func_0015D5D0();
    func_0015B740("新武器が使えるようになりました。\n");
}

void func_free_01F29F88(void)
{
    func_00164C18(0xA0D, 1);
    func_0015B740("学校がオープンしました。\n");
}

static inline void show_nsat(void)
{
    int win = func_0014C5D0(0x4000, 0x4000, 10, 1, -1);
    func_0014C6B0(win, "ΝΣΑΤ");
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F29FB0(void)
{
    show_nsat();
    return;
}

static inline void select_event(void)
{
    int id = func_0015B628(D_free_01F80C40, 100, 100, func_0015C948());
    if (id > 0)
        func_0015C958(id);
}

void func_free_01F2A008(void)
{
    select_event();
    return;
}

void func_free_01F2A050(void)
{
    int field, value;
    field = func_0014F398(100, 100);
    func_0014F5E8(field, 0);
    func_0014F610(field, 15);
    func_0014F638(field, D_00333A30.free.x58688);
    value = func_0014F758(field);
    func_0014F500(field);
    if (value >= 0)
        D_00333A30.free.x58688 = value;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA27D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA27E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA27F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2800);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2810);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2820);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2830);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2840);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2850);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2858);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2860);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2868);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2870);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2878);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2880);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2888);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2890);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2898);

void func_free_01F2A0E8(void)
{
    int rate[3];
    int win, i, j, done;
    int cid = func_free_01F20C60(40, 50, 0);
    if (cid < 0)
        return;
    win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    do {
        RelOut *rel;
        int year, month;
        func_0014C760(win);
        year = func_0015B060();
        month = func_0015B040();
        func_0014C6B0(win, "%4d 年 %2d 月 %2d 日\n", year, month, func_0015B000());
        func_00153D80(cid);
        rel = func_00155A78(cid);
        for (i = 1; i < 17; i++) {
            for (j = 0; j < 3; j++) {
                rate[j] = 0;
                if (rel->total[i][j]) {
                    rate[j] = rel->counted[i][j] * 100 / rel->total[i][j];
                    rate[j] = func_001523D8(rate[j], 0, 99);
                }
            }
            func_0014C6B0(win, "%5d:%3d/%3d %5d:%3d/%3d %5d:%3d/%3d\n",
                          func_00152C08(cid, i), rel->counted[i][0], rel->total[i][0],
                          func_00152C40(cid, i), rel->counted[i][1], rel->total[i][1],
                          func_00152C78(cid, i), rel->counted[i][2], rel->total[i][2]);
        }
        done = 0;
        for (;;) {
            int buttons;
            hhTaskTrans();
            buttons = func_0012A358(0);
            if (buttons & 0x20) {
                func_0015AB40(1440);
                break;
            }
            if (buttons & 0x40) {
                done = 1;
                break;
            }
        }
    } while (!done);
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F2A350(void)
{
    int choice = func_0015B628(D_free_01F80C90, 0x4000, 0x4000, D_free_01F8A2A0);
    if (choice >= 0)
        D_free_01F8A2A0 = choice;
}

void func_free_01F2A398(void)
{
}

extern int D_free_01F80CA8[9];

void func_free_01F2A3A0(void)
{
    int choice = 0;
    for (;;) {
        int i, id;
        int win = func_0014DAB0(0x4000, 50, 19, 8, -1);
        for (i = 0; i < 9; i++)
            func_0014DD50(win, D_free_01FA17F8, D_free_01F7F260[D_free_01F80CA8[i]]);
        choice = func_0014DDF8(win, choice);
        func_0014DC50(win);
        if (choice < 0)
            break;
        id = D_free_01F80CA8[choice];
        func_free_01F4A3E0(id, func_00159D20());
        func_free_01F215B8();
        func_free_01F4A4F0(id, func_00159D20());
    }
}

#ifdef NON_MATCHING /* Stack frame is 16 bytes smaller. */
void func_free_01F2A4B8(void)
{
    for (;;) {
        int kind = func_0015B628(D_free_01F7EFF8, 50, 50, D_free_01F80CE4);
        float *values;
        int win, i;
        if (kind < 0)
            break;
        D_free_01F80CE4 = kind;
        values = (float *)func_free_01F6D5E8(5, kind) + 178;
        win = func_0014C5D0(30, 50, 20, 1, -1);
        for (i = 0; i < 4; i++) {
            int editor, value;
            func_0014C760(win);
            func_0014C6B0(win, D_free_01FA0BC8, D_free_01F80CD0[i], 22,
                      (int)-floorf(-(values[0] * 1000.0f)), (int)-floorf(-(values[1] * 1000.0f)),
                      (int)-floorf(-(values[2] * 1000.0f)), (int)-floorf(-(values[3] * 1000.0f)));
            editor = func_0014F398(100, 100);
            func_0014F5E8(editor, 0);
            func_0014F610(editor, 1000);
            func_0014F638(editor, -floorf(-(values[i] * 1000.0f)));
            func_0014F730(editor, (void (*)(int, void *))func_free_01F217F0, &values[i]);
            value = func_0014F758(editor);
            func_0014F500(editor);
            if (value < 0)
                break;
        }
        func_0014C610(win);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F2A4B8);
#endif

void func_free_01F2A6C8(int value, void *arg)
{
    float scale = value / 1000.0f;
    *(float *)((char *)func_free_01F6D5C8(5) + 0x2D8) = scale;
}

static inline void edit_character_scale(void)
{
    float scale = func_free_01F62BC8(5, 23);
    int field = func_0014F398(100, 100);
    func_0014F5E8(field, 1);
    func_0014F610(field, 100000);
    func_0014F638(field, (int)-floorf(-(scale * 1000.0f)));
    func_0014F730(field, func_free_01F2A6C8, NULL);
    func_0014F758(field);
    func_0014F500(field);
}

void func_free_01F2A710(void)
{
    edit_character_scale();
    return;
}

void func_free_01F2A7C0(int *kind, Vec4 *pos)
{
    Vec4 *dst = func_free_01F6D630(5, 23, *kind);
    dst[1].x = pos->x;
    dst[1].y = pos->y;
    dst[1].z = pos->z;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA28C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA28D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA28E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2900);

#ifdef NON_MATCHING /* Matches once an unused Vec4 local fills the 16 byte larger frame. */
void func_free_01F2A808(void)
{
    char text[288];
    Vec4 angles, direction;
    int choice;
    if (!func_free_01F61550())
        return;
    while (D_free_01F80D24 = 5, (choice = func_0015B628(D_free_01F7EFF8, 50, 50, D_free_01F80D28)) >= 0) {
        struct DebugCharaLight *light;
        int i, win;
        D_free_01F80D28 = choice;
        light = func_free_01F6D630(D_free_01F80D24, 23, choice);
        win = func_0014C5D0(30, 50, 20, 1, -1);
        for (i = 0; i < 3; i++) {
            int editor, value;
            float *values = light->color;
            func_0014C760(win);
            func_0014C6B0(win, "%-4sの設定：(%4d,%4d,%4d)", D_free_01F80D18[i], light_level(light->color[0]),
                          light_level(light->color[1]), light_level(light->color[2]));
            editor = func_0014F398(100, 100);
            func_0014F5E8(editor, 0);
            func_0014F610(editor, 1000);
            func_0014F638(editor, light_level(values[i]));
            func_0014F730(editor, (void (*)(int, void *))func_free_01F217F0, &light->color[i]);
            value = func_0014F758(editor);
            func_0014F500(editor);
            if (value < 0)
                break;
        }
        func_0014C610(win);
        choice = func_0015B628(D_free_01F80CE8, 50, 50, light->mode);
        if (choice < 0)
            continue;
        light->mode = 0;
        direction.x = light->direction[0];
        direction.y = light->direction[1];
        direction.z = light->direction[2];
        switch (choice) {
        case 1:
            func_free_01F58870(&direction, -fmCharaRotGet(D_free_01F80D24));
            break;
        case 2:
            if (func_free_01F5A790(&angles, NULL)) {
                func_free_01F58910(&direction, -rad2ang(angles.x));
                func_free_01F58870(&direction, -rad2ang(angles.y));
            }
            break;
        }
        func_free_01F24640(&D_free_01F80D28, (void (*)(void *, Vec4 *))func_free_01F2A7C0, &direction);
        switch (choice) {
        case 1:
            func_free_01F58870(&direction, fmCharaRotGet(D_free_01F80D24));
            break;
        case 2:
            if (func_free_01F5A790(&angles, NULL)) {
                func_free_01F58870(&direction, rad2ang(angles.y));
                func_free_01F58910(&direction, rad2ang(angles.x));
            }
            break;
        }
        light->direction[0] = direction.x;
        light->direction[1] = direction.y;
        light->direction[2] = direction.z;
        hhTaskTrans();
        light->mode = choice;
        win = func_0014C5D0(100, 100, 16, 8, -1);
        func_001BE248(text, "色   - Ｒ：%d\n       Ｇ：%d\n       Ｂ：%d\n位置 - Ｘ：%f\n       Ｙ：%f\n       Ｚ：%f\n属性     ：%s\n",
                      light_level(light->color[0]), light_level(light->color[1]), light_level(light->color[2]),
                      light->direction[0], light->direction[1], light->direction[2], D_free_01F80CE8[light->mode]);
        func_0014C6B0(win, text);
        func_0014C7A0(win);
        func_0014C610(win);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F2A808);
#endif

void func_free_01F2AD10(void)
{
    hhTaskSleep(4);
    func_0014A910();
    hhTaskSleep(4);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2930);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2958);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2978);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2998);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA29C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA29E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2A00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2A18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2A30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2A50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2A70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2A88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2AA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2AB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2AE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2AF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2B18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2B28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2B48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2B68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2B80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2B98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2BA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2BC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2BE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2BF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2C18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2C28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2C40);

void func_free_01F2AD38(void)
{
    func_free_01F316F0();
    for (;;) {
        func_free_01F43E30(func_00159D20(), 0x17);
        func_free_01F43598(0x17);
        hhTaskSleep(30);
        func_free_01F43E30(func_00159D20(), 1);
        func_free_01F43598(1);
        hhTaskSleep(30);
    }
}
void func_free_01F2AD98(void)
{
    int choice = 0;
    for (;;) {
        int i, value;
        int menu = func_0014DAB0(0x4000, 50, 19, 8, -1);
        for (i = 0; i < 30; i++)
            func_0014DD50(menu, "%s:%s\n", D_free_01F80D30[i].name, func_00164CA0(D_free_01F80D30[i].id) ? D_free_01FA0A40 : D_free_01FA0A48);
        choice = func_0014DDF8(menu, choice);
        func_0014DC50(menu);
        if (choice < 0)
            break;
        if (D_free_01F80D30[choice].id) {
            menu = func_0014DAB0(0x4000, 50, 19, 8, -1);
            func_0014DD50(menu, "%s：×\n", D_free_01F80D30[choice].name);
            func_0014DD50(menu, "%s：○\n", D_free_01F80D30[choice].name);
            value = func_0014DDF8(menu, func_00164CA0(D_free_01F80D30[choice].id));
            func_0014DC50(menu);
            if (value >= 0)
                func_00164C18(D_free_01F80D30[choice].id, value);
        }
    }
}

void func_free_01F2AF20(void)
{
    int arc = func_free_01F62DE0();
    int i, cid;
    for (i = 0; i < 82; i++) {
        for (cid = 1; cid <= 16; cid++) {
            if (func_00115038(arc, ((cid << 12) + D_free_01F80E20[i]) | 0x12000000 | 0x80000000))
                func_001433A8(D_free_01FA0A40);
            else
                func_001433A8(D_free_01FA23D0);
            func_001433A8("\t");
        }
        func_001433A8(D_free_01F9FC40);
    }
}

void func_free_01F2B020(void)
{
    int cid = func_00159D20();
    while ((cid = func_free_01F20C60(50, 50, cid)) > 0) {
        int visible = func_0015B610(D_free_01F80F68, 50, 50);
        if (visible >= 0)
            func_free_01F66158(cid, visible);
    }
}

void func_free_01F2B098(void)
{
    int visible;
    while ((visible = func_0015B610(D_free_01F80F78, 50, 50)) >= 0)
        func_free_01F58178(visible);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2C70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2C80);

#ifdef NON_MATCHING /* The entry and format pointers use swapped registers. */
static inline char *format_copy(char *buf, const char *text)
{
    func_001BE248(buf, text);
    return buf;
}

void func_free_01F2B0E0(void)
{
    char title[48], format[256];
    int cid = func_00159D20();
    Mem **list;
    int *age;
    for (;;) {
        Chara *chara;
        int count, win, i, top, choice;
        choice = func_free_01F20C60(50, 50, cid);
        if (choice <= 0)
            break;
        top = 0;
        cid = choice;
        chara = func_001596F8(choice);
        count = func_00158108(choice);
        win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
        list = func_0014A420(count * sizeof(*list));
        age = func_0014A420(count * sizeof(*age));
        for (i = 0; i < count; i++) {
            list[i] = (Mem *)&chara->mem[i];
            age[i] = func_0015ABD0() - chara->mem[i].time;
        }
        func_001527F8(age, count, list);
        for (;;) {
            const char *name;
            int first, second, buttons;
            func_0014C760(win);
            name = func_0015C110(choice);
            first = func_00158088(choice, 1);
            second = func_00158088(choice, 2);
            func_0014C6B0(win, "%-8s[%4d/%4d]%4d/%4d/%4d\n", name, top, count, first, second, func_00158088(choice, 3));
            for (i = 0; i < 16; i++) {
                Mem *mem;
                if (top + i >= count)
                    break;
                mem = list[top + i];
                if (mem->type) {
                    char *f;
                    func_free_01F3AB68(mem->tag, title);
                    if (func_001BE7EC(title))
                        title[16] = 0;
                    else
                        func_001BE248(title, "IM-%d", mem->tag);
                    if (func_00159650(mem->kind) > 0) {
                        f = (func_001BE248(format, "%%d:%%-16s(%%3d)[%%2p%%2d%%1p,%%5d]%%8d\n"), format);
                    } else if (func_00159650(mem->kind) < 0) {
                        f = (func_001BE248(format, "%%d:%%-16s(%%3d)[%%4p%%2d%%1p,%%5d]%%8d\n"), format);
                    } else {
                        f = (func_001BE248(format, "%%d:%%-16s(%%3d)[%%2d,%%5d]%%8d\n"), format);
                    }
                    func_0014C6B0(win, f, mem->type, title, mem->sub, mem->kind, mem->power,
                                  func_0015ABD0() - mem->time);
                } else {
                    func_0014C6B0(win, "\n");
                }
            }
            for (;;) {
                hhTaskTrans();
                buttons = func_0012A358(0);
                if (buttons & 0x8000) {
                    top -= 16;
                    if (top < 0)
                        top = count - 16;
                    break;
                }
                if (buttons & 0x2000) {
                    top += 16;
                    if (top >= count)
                        top = 0;
                    break;
                }
                if (buttons & 0x40)
                    goto close;
            }
        }
    close:
        func_0014C610(win);
        func_0014A530(list);
        func_0014A530(age);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F2B0E0);
#endif

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2CB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2CB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2CE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA2D18);

const char *func_free_01F2B460(unsigned int mask)
{
    int i, cid, count = 0;
    for (i = 1; i <= 16; i++) {
        if (mask & (1 << i)) {
            count++;
            cid = i;
        }
    }
    if (count == 1)
        return func_001697A8(cid);
    if (count > 1) {
        func_001433A8("複数キャラＩＤ %08x\n", mask);
        return "大勢の人";
    }
    if (mask & 0xFFFE0000) {
        func_001BE248(D_free_01FB6230, "特殊%04X", mask >> 24);
        return D_free_01FB6230;
    }
    return "−−−−";
}

char *func_free_01F2B538(char *buf, int id)
{
    if (id >= 2000)
        func_001BE248(buf, "初%04d", id);
    else if (id >= 1000)
        func_001BE248(buf, "戦%04d", id);
    else
        func_001BE248(buf, "IM%04d", id);
    return buf;
}

__asm__(".align 3");
const char *func_free_01F2B5B0(DebugMemory *entry)
{
    switch (entry->source) {
    case 0: return "未変更";
    case 1: return "　学校";
    case 2: return "IM0050";
    case 3: return "IM0331";
    case 4: return "IM0372";
    case 5: return "IM0373";
    case 6: return "IM0374";
    case 7: return "IM0591";
    case 8: return "ＥＶ44";
    default: return "未定義";
    }
}

const char *func_free_01F2B670(int value)
{
    if (value > 0)
        return "%2p";
    if (value < 0)
        return "%4p";
    return "%1p";
}

const char *func_free_01F2B6A0(int value)
{
    if (value > 0)
        return "%2p＋%1p";
    if (value < 0)
        return "%4p−%1p";
    return D_free_01FA23D0;
}

void func_free_01F2B6D0(int win, DebugMemory *entry)
{
    char name[48], fmt[256];
    func_free_01F2B538(name, entry->event);
    func_001BE248(fmt, "%%d:%%-6s(%%2d)%%08s %%08s[%s%%2d%%1p%s%s%s%s%%5d]\n",
              func_free_01F2B670(func_00159650(entry->kind)), func_free_01F2B6A0(func_00159650(entry->kind)),
              func_free_01F2B6A0(func_00159668(entry->kind)), func_free_01F2B6A0(func_00159680(entry->kind)),
              func_free_01F2B6A0(func_00159698(entry->kind)));
    func_0014C6B0(win, fmt, entry->id, name, entry->rank, func_free_01F2B460(entry->first), func_free_01F2B460(entry->second),
              entry->kind, entry->value);
}

void func_free_01F2B7F8(int win, DebugMemory *entry)
{
    char name[48], fmt[256];
    func_001BE248(fmt, "%%d:%%-16s(%%3d)[%s%%2d%%1p,%%5d]%%8d\n", func_free_01F2B670(func_00159650(entry->kind)));
    func_free_01F3AB68(entry->event, name);
    if (func_001BE7EC(name))
        name[16] = 0;
    else
        func_001BE248(name, D_free_01FA2CB0, entry->event);
    func_0014C6B0(win, fmt, entry->id, name, entry->rank, entry->kind, entry->value, func_0015ABD0() - entry->time);
}

void func_free_01F2B8B8(int win, DebugMemory *entry)
{
    char name[48], fmt[256];
    func_free_01F2B538(name, entry->event);
    func_001BE248(fmt, "%%d:%%-6s(%%2d)%%06s[%s%%2d%%1p%s%s%s%s%%5d]%%8d\n",
              func_free_01F2B670(func_00159650(entry->kind)), func_free_01F2B6A0(func_00159650(entry->kind)),
              func_free_01F2B6A0(func_00159668(entry->kind)), func_free_01F2B6A0(func_00159680(entry->kind)),
              func_free_01F2B6A0(func_00159698(entry->kind)));
    func_0014C6B0(win, fmt, entry->id, name, entry->rank, func_free_01F2B5B0(entry),
              entry->kind, entry->value, func_0015ABD0() - entry->time);
}

void func_free_01F2B9E0(void)
{
    const char *order[5] = { D_free_01FA0BC0, "時間", "感想", "行動", "変更" };
    const char *header[3] = {
        "  行動        能動者   受動者 感AT友性親 強度",
        "  行動             MAP  基  強度 経過時間",
        "  行動      変更ID 感AT友性親 強度 経過時間 "
    };
    int cid = func_00159D20();
    Chara *chara;
    Mem **list, *mem;
    int *key;
    int page = 0, sort = 0;
    int choice;
    while ((choice = func_free_01F20C60(50, 50, cid)) > 0) {
        int i, top = 0, count, win, buttons;
        cid = choice;
        chara = func_001596F8(choice);
        count = func_00158108(choice);
        win = func_0014C5D0(0x4000, 90, 23, 14, -1);
        list = func_0014A420(count * sizeof(*list));
        key = func_0014A420(count * sizeof(*key));
    resort:
        for (i = 0; i < count; i++) {
            mem = (Mem *)&chara->mem[i];
            list[i] = mem;
            switch (sort) {
            case 1:
                key[i] = func_0015ABD0() - mem->time;
                break;
            case 2:
                key[i] = mem->kind;
                break;
            case 3:
                key[i] = mem->tag;
                break;
            case 4:
                if (mem->rate >= 9)
                    key[i] = 100;
                else
                    key[i] = -mem->rate;
                break;
            default:
                key[i] = -mem->power;
                break;
            }
            if (!mem->type)
                key[i] = 0x7FFFFFFF;
        }
        func_001527F8(key, count, list);
        for (;;) {
            const char *name;
            int first, second;
            func_0014C760(win);
            name = func_001697A8(choice);
            first = func_00158088(choice, 1);
            second = func_00158088(choice, 2);
            func_0014C6B0(win, " %s[%4d/%4d]%4d/%4d/%4d %s順\n%s\n", name, top, count, first, second,
                          func_00158088(choice, 3), order[sort], header[page]);
            i = 0;
            if (top + i < count) {
            row:
                mem = list[top + i];
                if (mem->type) {
                    switch (page) {
                    case 1:
                        func_free_01F2B7F8(win, (DebugMemory *)mem);
                        break;
                    case 2:
                        func_free_01F2B8B8(win, (DebugMemory *)mem);
                        break;
                    default:
                        func_free_01F2B6D0(win, (DebugMemory *)mem);
                        break;
                    }
                } else {
                    func_0014C6B0(win, "\n");
                }
                i++;
                if (i < 12 && top + i < count)
                    goto row;
            }
            for (;;) {
                hhTaskTrans();
                buttons = func_0012A358(0);
                if (buttons & 0x1000) {
                    top -= 12;
                    if (top < 0)
                        top = count - 12;
                    break;
                }
                if (buttons & 0x4000) {
                    top += 12;
                    if (top >= count)
                        top = 0;
                    break;
                }
                if (buttons & 0x2000) {
                    if (++page >= 3)
                        page = 0;
                    break;
                }
                if (buttons & 0x8000) {
                    if (++sort >= 5)
                        sort = 0;
                    goto resort;
                }
                if (buttons & 0x40)
                    goto close;
            }
        }
    close:
        func_0014C610(win);
        func_0014A530(list);
        func_0014A530(key);
    }
}

#ifdef NON_MATCHING /* Register allocation and scheduling differ. */
static inline void show_positions(void)
{
    int cid;
    Vec4 pos;
    char line[128];
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    func_0014C760(win);
    for (cid = 1; cid <= 16; cid++) {
        fmCharaPosGet(cid, &pos);
        func_001BE248(line, "%-8s:Map %2d Pos <%6.2f,%6.2f,%6.2f>\n", func_0015C110(cid), func_free_01F4D128(cid), pos.x, pos.y, pos.z);
        func_0014C6B0(win, line);
    }
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F2BE80(void)
{
    show_positions();
    return;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F2BE80);
#endif

static inline void edit_report_count(void)
{
    int field, result;
    int count = func_0015C8A0();
    int win = func_0014C5D0(0x4000, 50, 20, 1, -1);
    func_0014C6B0(win, "始末書の枚数設定(現在=%d)", count);
    field = func_0014F398(100, 100);
    func_0014F5E8(field, 1);
    func_0014F610(field, 100000);
    func_0014F638(field, count);
    result = func_0014F758(field);
    func_0014F500(field);
    func_0014C610(win);
    if (result >= 0)
        func_0015C8B0(result);
}

void func_free_01F2BF98(void)
{
    edit_report_count();
    return;
}

void func_free_01F2C068(void)
{
    int win = func_0014C5D0(0x4000, 0x4000, 20, 4, -1);
    func_0014C670(win, "ゲームクリアフラグをＯＮにして、\nタイトル画面でシナリオ選択を可能します。\nよろしいですか？");
    if (!func_0014C9F8(win, 1, 1)) {
        func_0017F710(1);
        func_0017F710(2);
        func_0017F710(3);
        func_0017F710(4);
        func_0017F710(5);
        func_0017F710(6);
        func_0017F710(7);
        func_0017F710(8);
        func_0017F710(9);
        func_0017F710(10);
        func_0017F710(11);
        func_0014C760(win);
        func_0014C670(win, "ゲームクリアフラグをＯＮにしました。\nこのゲームデータをセーブすることで、\n実際に反映されます。");
        func_0014C7A0(win);
    }
    func_0014C610(win);
}

void func_free_01F2C148(void)
{
    func_0017F2D0();
}

void func_free_01F2C160(void)
{
    int maps[CP_MAX];
    Vec4 pos;
    int cid, i, j, map;
    for (cid = 1; cid < CP_MAX; cid++)
        maps[cid] = func_free_01F4D128(cid);
    func_free_01F35698(1);
    fcAIStateAbortAll();
    for (i = 0; i < 13; i++) {
        int count;
        map = D_free_01F80F88[i];
        for (cid = 1; cid < CP_MAX; cid++) {
            if (func_free_01F42CC0(map, cid) == 1) {
                func_free_01F43E50(cid, map);
                func_free_01F415C8(map, &pos);
                fmCharaPosSet(cid, &pos);
            }
        }
        func_free_01F43598(map);
        count = func_free_01F5A348();
        for (j = 0; j < count; j++) {
            func_free_01F5A378(j);
            hhTaskSleep(10);
            func_0014A910();
            hhTaskSleep(10);
        }
    }
    for (cid = 1; cid < CP_MAX; cid++) {
        func_free_01F43E50(cid, maps[cid]);
        func_free_01F415C8(map, &pos);
        fmCharaPosSet(cid, &pos);
    }
    func_free_01F43598(func_free_01F4D128(func_00159D20()));
    func_free_01F35698(0);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA30F0);

void func_free_01F2C310(void)
{
    int cid;
    while ((cid = func_free_01F20C60(50, 50, D_free_01F80FDC)) > 0) {
        int choice = 0;
        D_free_01F80FDC = cid;
        do {
            int i;
            int menu = func_0014DAB0(50, 50, 4, 8, -1);
            func_0014DD50(menu, "終了\n");
            for (i = 0; i < 7; i++)
                func_0014DD50(menu, "%s[%2d]\n", D_free_01F80FC0[i], func_00158250(D_free_01F80FDC, i + 1));
            choice = func_0014DDF8(menu, choice);
            func_0014DC50(menu);
            if (choice <= 0)
                break;
            func_001581C0(D_free_01F80FDC, choice, 1);
        } while (1);
    }
}

void func_free_01F2C440(void)
{
    if (D_001DC368 & 0x80000000) {
        D_001DC368 &= 0x7FFFFFFF;
        func_0015B740("戦闘デバッグをＯＦＦしました");
    } else {
        D_001DC368 |= 0x80000000;
        func_0015B740("戦闘デバッグをＯＮしました");
    }
}

void func_free_01F2C4A0(void)
{
    char text[128];
    const char *level = func_001697E0(func_0015D530());
    func_001BE248(text, "街の破壊度:%s(%s％)", level, func_001527C8(D_0038C084));
    func_0015B740(text);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", free_debug_fvchara);

static inline void show_memory_usage(void)
{
    MemStat *now = func_0015C718(1);
    MemStat *prev = func_0015C718(2);
    MemStat *older = func_0015C718(3);
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    func_0014C6B0(win, "＜今回＞\n領域数   %8d\n使用数   %8d\n連続領域 %8d\n＜前回＞\n領域数   %8d\n使用数   %8d\n連続領域 %8d\n＜前々回＞\n領域数   %8d\n使用数   %8d\n連続領域 %8d\n",
                  now->count, now->used, now->maxfree,
                  prev->count, prev->used, prev->maxfree,
                  older->count, older->used, older->maxfree);
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F2C7B0(void)
{
    show_memory_usage();
    return;
}

static inline void test_allocation(void)
{
    MemStat stats;
    int field, size;
    func_0014AF30(&stats);
    field = func_0014F398(100, 100);
    func_0014F5E8(field, 1);
    func_0014F610(field, stats.maxfree - 8192);
    func_0014F638(field, 1);
    size = func_0014F758(field);
    func_0014F500(field);
    if (size > 0)
        func_0014A420(size);
}

void func_free_01F2C878(void)
{
    test_allocation();
    return;
}

static inline void unlock_dogma(void)
{
    int cid;
    for (cid = 1; cid < 17; cid++)
        func_001674D8(cid, 1);
    func_0015B740("セントラルドグマを解放しました\n");
}

void func_free_01F2C900(void)
{
    unlock_dogma();
    return;
}

static inline void induce_labyrinth(void)
{
    int cid;
    for (cid = 1; cid <= 16; cid++) {
        int i = 0;
        do {
            func_001579A8(cid, -1, 0, 1 << cid, 0, 5000 + i++, 59, 1000);
            func_00152ED8(cid);
        } while (func_00152BC8(cid) >= 30);
        func_001581C0(cid, 3, 32);
    }
    func_0015B740("心の迷宮に誘導しました\n");
}

void func_free_01F2C950(void)
{
    induce_labyrinth();
    return;
}

void func_free_01F2CA00(void)
{
    int cid = 1, selection;
    while ((selection = cid = func_free_01F20C60(100, 100, cid)) > 0) {
        int field;
        field = func_0014F398(100, 100);
        func_0014F5E8(field, 1);
        func_0014F610(field, 100);
        func_0014F638(field, 0);
        selection = func_0014F758(field);
        func_0014F500(field);
        if (selection > 0) {
            func_00166BA0(cid, 2);
            func_00166BE8(cid, 1);
            func_00166E10(cid, selection);
        } else {
            func_00166BA0(cid, 1);
            func_00166BE8(cid, 0);
            func_00166E10(cid, 0);
        }
    }
}

void func_free_01F2CAF8(void)
{
    int cid = 1, selection;
    while ((selection = cid = func_free_01F20C60(100, 100, cid)) > 0) {
        if (func_00165C68(cid) >= 16) {
            func_0015B740("アイテム満載です。");
        } else {
            int i;
            int menu = func_0014DAB0(100, 100, 12, 8, -1);
            for (i = 0; i < func_001653F0(); i++)
                func_0014DD50(menu, D_free_01FA17F8, func_001652F0(i));
            selection = func_0014DDF8(menu, 0);
            func_0014DC50(menu);
            if (selection > 0)
                func_00165E08(cid, selection);
        }
    }
}

void func_free_01F2CC08(void)
{
    int cid = 1, selection;
    while ((selection = cid = func_free_01F20C60(100, 100, cid)) > 0) {
        int skill;
        selection = func_0015B628(D_free_01F80FE0, 100, 100, 0);
        if (selection > 0) {
            int field;
            skill = selection;
            field = func_0014F398(100, 100);
            func_0014F5E8(field, 1);
            func_0014F610(field, 100);
            func_0014F638(field, func_00165A38(cid, skill));
            selection = func_0014F758(field);
            func_0014F500(field);
            if (selection >= 0)
                func_00165A88(cid, skill, selection);
        }
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA3308);

static inline void fill_inventory(void)
{
    int cid;
    for (cid = 1; cid < 17; cid++)
        while (func_00165C68(cid) < 16)
            func_00165E08(cid, 3);
    func_0015B740("アイテム満載にしました\n");
}

void func_free_01F2CD00(void)
{
    fill_inventory();
    return;
}

static inline void test_save_archive(void)
{
    int archive = func_001509E0("game/save.har");
    func_0017F698(1);
    func_001063F8(9);
    func_0017F2D0();
    func_001063F8(0);
    func_00150A50(archive);
}

void func_free_01F2CD68(void)
{
    test_save_archive();
    return;
}

static inline void show_map_access(void)
{
    int cid, i;
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    func_0014C6B0(win, "　　　　　ミ　　　ネ　　　　レ 学コ全 自\n");
    for (cid = 1; cid <= 16; cid++) {
        func_0014C6B0(win, D_free_01FA0A38, func_001695D8(0, cid));
        for (i = 0; i < 30; i++) {
            int map = D_free_01F80FF8[i];
            const char *mark = " ";
            if (map)
                mark = func_free_01F42CC0(map, cid) == 1 ? "O" : "-";
            func_0014C6B0(win, mark);
        }
        func_0014C6B0(win, D_free_01F9FC40);
    }
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F2CDC0(void)
{
    show_map_access();
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA3388);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA3398);

void func_free_01F2CF00(void)
{
    int choice;
    char text[128];
    while ((choice = func_0015B628(D_free_01F81070, 100, 100, func_00155AE0())) >= 0) {
        int cid;
        func_00155AD0(choice);
        for (cid = 1; cid <= 16; cid++)
            func_00153D80(cid);
        func_001BE248(text, "「%s」にしました。", D_free_01F81070[choice]);
        func_0015B740(text);
    }
}

void func_free_01F2CFB0(void)
{
    int cid;
    for (cid = 1; cid < 17; cid++)
        if (cid != func_00159D20())
            func_free_01F4C4C8(cid, 31, &D_free_01F81080, 0);
}

void func_free_01F2D010(void)
{
    SpIm *im;
    ThingKind *thing;
    for (im = func_free_01F6D818(); im->number; im++) {
        im->act = 0xFFFF;
        im->psv = 0xFFFF;
    }
    for (thing = func_free_01F6F3A8(); thing->map; thing++)
        thing->mask = 0xFFFF;
    func_0015B740(D_free_01F9EF28);
}

#define SHOW_HEAP_AREAS(stats, member, length) { \
    for (i = 0; i < (stats)->length; i++) { \
        area = &(stats)->member[i]; \
        func_001BED68(name, area->name, 10); \
        name[10] = 0; \
        func_0014C6B0(win, "%-10s: %4d %7d %7d %7d\n", name, area->count, area->amount, \
                      area->minsize, area->maxsize); \
    } \
}

static inline void show_heap_stats(void)
{
    char name[11];
    unsigned int i;
    HHMemArea *area;
    HHMemStat *first = func_0015C780(1);
    HHMemStat *second = func_0015C780(2);
    HHMemStat *third = func_0015C780(3);
    int win = func_0014C5D0(0x4000, 0x4000, 21, 17, -1);
    func_0014C6B0(win, "システムヒープ状況　　　　　　　＜１／６＞");
    SHOW_HEAP_AREAS(first, use, nuse);
    func_0014C7A0(win);
    func_0014C760(win);
    func_0014C6B0(win, "システムヒープ状況　　　　　　　＜２／６＞");
    SHOW_HEAP_AREAS(second, use, nuse);
    func_0014C7A0(win);
    func_0014C760(win);
    func_0014C6B0(win, "システムヒープ状況　　　　　　　＜３／６＞");
    SHOW_HEAP_AREAS(third, use, nuse);
    func_0014C7A0(win);
    func_0014C760(win);
    func_0014C6B0(win, "システムヒープ状況　　　　　　　＜４／６＞");
    SHOW_HEAP_AREAS(first, pool, npool);
    func_0014C7A0(win);
    func_0014C760(win);
    func_0014C6B0(win, "システムヒープ状況　　　　　　　＜５／６＞");
    SHOW_HEAP_AREAS(second, pool, npool);
    func_0014C7A0(win);
    func_0014C760(win);
    func_0014C6B0(win, "システムヒープ状況　　　　　　　＜６／６＞");
    SHOW_HEAP_AREAS(third, pool, npool);
    func_0014C7A0(win);
    func_0014C610(win);
}

#undef SHOW_HEAP_AREAS

void func_free_01F2D0A0(void)
{
    show_heap_stats();
    return;
}

/* Header strings for the status display. */
INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA34F4);

static inline void set_debug_objects(int on)
{
    D_free_01F7EE3C = on;
    if (D_free_01F7EE34)
        func_001213D8(D_free_01F7EE34, on);
    if (D_free_01F7EE38)
        func_001213D8(D_free_01F7EE38, on);
}

void func_free_01F2D438(int on)
{
    set_debug_objects(on);
    return;
}

struct DebugPage {
    int page;
    void (*draw)(void);
};

extern struct DebugPage D_free_01F81090[];

void func_free_01F2D498(HHObject *object, void *work)
{
    func_free_01F2D560();
    if (D_free_01F7EE34) {
        int page = (unsigned)D_free_01F7EE48 % 6;
        int i;
        hhTextCls(D_free_01F7EE34);
        hhTextPrintf(D_free_01F7EE34, "                   %8d <Page %2d/%2d>\n", D_001D3A38, page + 1, 6);
        for (i = 0; i < 20; i++) {
            if (page == D_free_01F81090[i].page) {
                D_free_01F81090[i].draw();
                break;
            }
        }
    }
}

#ifdef NON_MATCHING /* The slid column is computed in a different register. */
static inline void debug_text_place(int x)
{
    int text = x + 20, panel = x + 17;
    D_free_01F7EE34->pos[0] = text;
    D_free_01F7EE34->pos[1] = 90.0f;
    D_free_01F7EE34->flags |= 0x440000;
    if (D_free_01F7EE38) {
        D_free_01F7EE38->pos[0] = panel;
        D_free_01F7EE38->pos[1] = 87.0f;
        D_free_01F7EE38->flags |= 0x440000;
    }
}

void func_free_01F2D560(void)
{
    switch (D_free_01F7EE40) {
    case 0:
        D_free_01F7EE44++;
        debug_text_place(-((5 - D_free_01F7EE44) * 80));
        if (D_free_01F7EE44 >= 5)
            D_free_01F7EE40 = 1;
        break;
    case 1:
        if (func_0012A358(0) & 1) {
            D_free_01F7EE40 = 2;
            D_free_01F7EE44 = 0;
        }
        if (func_0012A358(0) & 2) {
            D_free_01F7EE40 = 4;
            D_free_01F7EE44 = 0;
        }
        break;
    case 2:
        D_free_01F7EE44++;
        debug_text_place(-(D_free_01F7EE44 * 80));
        if (D_free_01F7EE44 >= 5) {
            D_free_01F7EE40 = 3;
            D_free_01F7EE44 = 0;
        }
        break;
    case 4:
        D_free_01F7EE44++;
        debug_text_place(-(D_free_01F7EE44 * 80));
        if (D_free_01F7EE44 >= 5) {
            D_free_01F7EE40 = 5;
            D_free_01F7EE44 = 0;
            D_free_01F7EE48++;
        }
        break;
    case 5:
        D_free_01F7EE44++;
        if (D_free_01F7EE44 >= 3) {
            D_free_01F7EE44 = 0;
            D_free_01F7EE40 = 0;
        }
        break;
    case 3:
        if (func_0012A358(0) & 1) {
            D_free_01F7EE40 = 0;
            D_free_01F7EE44 = 0;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F2D560);
#endif

#ifdef NON_MATCHING /* The degree conversion lacks a register copy. */
void free_debug_freestatusjob_geom(void)
{
    Vec4 pos;
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Geometric Status.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID]MapPoint       Ang\n");
    for (cid = 1; cid <= 16; cid++) {
        int map;
        GeomEnv *env;
        PathState *path;
        fmCharaPosGet(cid, &pos);
        map = func_free_01F4D128(cid);
        _fcAIStateIMArgGet(cid, __FUNCTION__);
        env = func_free_01F30240(cid, __FUNCTION__);
        path = frShellGeomPathenvGet(cid);
        hhTextPrintf(D_free_01F7EE34, "[%2d]%2d(%5d,%5d)%3d:%d,%d:%2d/%2d,%5d,%d\n", cid, map,
              (int)(pos.x * 100.0f), (int)(pos.z * 100.0f), (func_free_01F65E18(cid) & 0xFFFF) * 360 / 65536, env->move.state,
              path->phase, path->point, path->count, path->progress, fmCharaMoveCheck(cid) != 0);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", free_debug_freestatusjob_geom);
#endif

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA3678);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA3688);

struct DebugHistory {
    char pad0[0x20];
    unsigned char action[10], count, next;
};

void free_debug_freestatusjob_ai(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3678);
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3688);
    for (cid = 1; cid <= 16; cid++) {
        struct DebugHistory *data = (struct DebugHistory *)func_001596F8(cid);
        int last = data->action[(data->next + 9) % 10];
        AIEnv *env = func_free_01F301E8(cid, __FUNCTION__);
        int action = fcAIStateActionGet(cid);
        const char *state = fcAIStateTrapped(cid) ? D_free_01FA36B8 : D_free_01FA36C0;
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36D8, cid, env->x11E, last, action, state, fcAIStateDebugTaskAlive(cid) ? D_free_01FA36C8 : D_free_01FA36D0);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA36B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA36C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA36C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA36D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA36D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA36F8);

void free_debug_freestatusjob_automove(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3678);
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3688);
    for (cid = 1; cid <= 16; cid++) {
        int action = fcAIStateActionGet(cid);
        const char *state = fcAIStateTrapped(cid) ? D_free_01FA36B8 : D_free_01FA36C0;
        hhTextPrintf(D_free_01F7EE34, "[%2d] IM %3d %s %s", cid, action, state, fcAIStateDebugTaskAlive(cid) ? D_free_01FA36C8 : D_free_01FA36D0);
        if (fcAIStateActionGet(cid) == 1)
            hhTextPrintf(D_free_01F7EE34, "dest %d", _fcAIStateIMArgGet(cid, __FUNCTION__)->go.map);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void func_free_01F2DC90(void)
{
    Vec4 pos, color;
    char buf[64];
    int i, map;
    hhTextPrintf(D_free_01F7EE34, "Light Effect Status.\n");
    hhTextPrintf(D_free_01F7EE34, "dayofmin %5d\n", func_0015AF80());
    for (i = 0; i < 5; i++)
        hhTextPrintf(D_free_01F7EE34, "term %2d: %5d\n", i, func_free_01F5CF98(func_free_01F4D128(func_00159D20()), i));
    fmCharaPosGet(func_00159D20(), &pos);
    for (map = 1; map < 8; map++) {
        func_free_01F647A0(func_00159D20(), map, map, &pos, &color);
        func_001BE248(buf, "map %2d: %7.4f %7.4f %7.4f\n", map, color.x, color.y, color.z);
        hhTextPrintf(D_free_01F7EE34, buf);
    }
}

static inline void show_gateways(void)
{
    Vec4 pos;
    int map, cid, area;
    hhTextPrintf(D_free_01F7EE34, "Gateway Condition.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID] Gateway\n");
    map = func_free_01F4D128(func_00159D20());
    for (cid = 1; cid <= 16; cid++) {
        int current = func_free_01F4D128(cid);
        if (current == map) {
            int gate;
            fmCharaPosGet(cid, &pos);
            gate = func_free_01F6D228(current, &pos);
            if (gate < 0)
                hhTextPrintf(D_free_01F7EE34, "[%2d] in Map\n", cid, gate);
            else
                hhTextPrintf(D_free_01F7EE34, "[%2d] Gate %d\n", cid, gate);
        } else {
            hhTextPrintf(D_free_01F7EE34, "[%2d] Other Map\n", cid);
        }
    }
    fmCharaPosGet(func_00159D20(), &pos);
    area = func_free_01F6D158(func_free_01F4D128(func_00159D20()), &pos, -1);
    hhTextPrintf(D_free_01F7EE34, "\nCamere Area Condition.\n");
    hhTextPrintf(D_free_01F7EE34, "Player %2d (%4d,%4d) in %2d\n", area, (int)(pos.x * 100.0f), (int)(pos.z * 100.0f), func_free_01F4D128(func_00159D20()));
}

void func_free_01F2DDF0(void)
{
    show_gateways();
    return;
}

static inline void show_pad_status(void)
{
    int current, trigger, level;
    hhTextPrintf(D_free_01F7EE34, "KeyInput Condition.\n");
    current = func_0012A390(0);
    trigger = func_0012A358(0);
    level = func_0012A3C8(0, 0);
    hhTextPrintf(D_free_01F7EE34, "Pad 1:\nCurrent:   %08x\nTrig     : %08x\nAnalog(L):\nLevel %3d, Angle %6d\n", current, trigger, level, func_0012A3F8(0, 0));
}

void func_free_01F2DFA8(void)
{
    show_pad_status();
    return;
}

void func_free_01F2E048(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Physical Condition. map=%d\n", func_free_01F59880());
    hhTextPrintf(D_free_01F7EE34, "ID: AT:ST,WT,SL,EX,PL:Act Ds:Map\n");
    hhTextPrintf(D_free_01F7EE34, "--+---+--------------+------+-----+\n");
    func_free_01F2E0F8(func_00159D20());
    hhTextPrintf(D_free_01F7EE34, "--+---+--------------+------+-----+\n");
    for (cid = 1; cid <= 16; cid++)
        func_free_01F2E0F8(cid);
}

void func_free_01F2E0F8(int cid)
{
    const char *name = "print0";
    AIEnv *env = func_free_01F301E8(cid, name);
    _fcAIStateIMArgGet(cid, name);
    hhTextPrintf(D_free_01F7EE34, "%2d:%3d:%2d,%2d,%2d,%2d,%2d:%3d,%2d:%2d,%2d\n", cid, func_00152BC8(cid),
                 func_00159880(cid) >= 100 ? 99 : func_00159880(cid),
                 func_001598F8(cid) >= 100 ? 99 : func_001598F8(cid),
                 func_00159970(cid) >= 100 ? 99 : func_00159970(cid),
                 func_001599E8(cid) >= 100 ? 99 : func_001599E8(cid),
                 func_00159A60(cid) >= 100 ? 99 : func_00159A60(cid),
                 fcAIStateActionGet(cid), env->desire, func_free_01F4D128(cid), fcAIStateTrapIgnoreGet(cid));
}

static inline int rad2deg(float rad)
{
    return rad * 180.0f / PI;
}

static inline int deg_wrap(int deg)
{
    deg -= 180;
    if (deg < -180)
        deg += 360;
    return deg;
}

void func_free_01F2E290(void)
{
    Vec4 pos, angles, original;
    int region, ax, ay, ox, oy;
    struct CameraLimit *limit;
    fmCharaPosGet(func_00159D20(), &pos);
    func_free_01F5A790(&angles, &original);
    region = func_free_01F6D158(func_free_01F4D128(func_00159D20()), &pos, -1);
    ax = 90 - rad2deg(angles.x);
    ay = deg_wrap(rad2deg(angles.y));
    ox = 90 - rad2deg(original.x);
    oy = deg_wrap(rad2deg(original.y));
    limit = ((struct { HHObject *camera; } *)func_00139138())->camera->work;
    hhTextPrintf(D_free_01F7EE34, "Camera Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Area: %2d / %2d\n- %5d %5d\n- %5d %5d\n\nLimiter\nx=(%4d - %4d)\nz=(%4d - %4d\n",
                 region, func_free_01F5A348(), ax, ay, ox, oy,
                 (unsigned short)(limit->x - limit->width), (unsigned short)(limit->x + limit->width),
                 (unsigned short)(limit->z - limit->depth), (unsigned short)(limit->z + limit->depth));
}

void func_free_01F2E470(void)
{
    Vec4 pos;
    MapMesh mesh;
    int x, z, i;
    ColorPoint *pt;
    MapTri *tri;
    hhTextPrintf(D_free_01F7EE34, "Ambient Condition.\n");
    if (func_free_01F6C8B0(func_free_01F4D128(func_00159D20()), &mesh))
        return;
    fmCharaPosGet(func_00159D20(), &pos);
    x = pos.x * 100.0f;
    z = pos.z * 100.0f;
    tri = mesh.tri;
    pt = (ColorPoint *)mesh.pt;
    for (i = 0; i < mesh.count; i++) {
        MapTri *tri = &mesh.tri[i];
        int bx = pt[tri->pt[1]].x - pt[tri->pt[0]].x, cx = pt[tri->pt[2]].x - pt[tri->pt[0]].x, dx = x - pt[tri->pt[0]].x;
        int bz = pt[tri->pt[1]].z - pt[tri->pt[0]].z, cz = pt[tri->pt[2]].z - pt[tri->pt[0]].z, dz = z - pt[tri->pt[0]].z;
        int denom = bx * cz - cx * bz;
        float u, v;
        if (!denom)
            continue;
        u = (float)(dx * cz - cx * dz) / denom;
        v = (float)(-dx * bz + bx * dz) / denom;
        if (u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f && u + v <= 1.0f) {
            float r = (pt[tri->pt[0]].r + (pt[tri->pt[1]].r - pt[tri->pt[0]].r) * u + (pt[tri->pt[2]].r - pt[tri->pt[0]].r) * v) / 255.0f;
            float g = (pt[tri->pt[0]].g + (pt[tri->pt[1]].g - pt[tri->pt[0]].g) * u + (pt[tri->pt[2]].g - pt[tri->pt[0]].g) * v) / 255.0f;
            float b = (pt[tri->pt[0]].b + (pt[tri->pt[1]].b - pt[tri->pt[0]].b) * u + (pt[tri->pt[2]].b - pt[tri->pt[0]].b) * v) / 255.0f;
            hhTextPrintf(D_free_01F7EE34, "Color0 : (%3d,%3d,%3d)\nColor1 : (%3d,%3d,%3d)\nColor2 : (%3d,%3d,%3d)\nResult : (%3d,%3d,%3d)\nS,T    : %4d/%4d\n",
                         pt[tri->pt[0]].r, pt[tri->pt[0]].g, pt[tri->pt[0]].b,
                         pt[tri->pt[1]].r, pt[tri->pt[1]].g, pt[tri->pt[1]].b,
                         pt[tri->pt[2]].r, pt[tri->pt[2]].g, pt[tri->pt[2]].b,
                         (int)(r * 255.0f), (int)(g * 255.0f), (int)(b * 255.0f),
                         (int)(u * 1000.0f), (int)(v * 1000.0f));
            return;
        }
    }
}

#ifdef NON_MATCHING /* The table pointer and index use different registers. */
void func_free_01F2E7A8(void)
{
    struct TextStats {
        short (*values)[2];
        char pad4[20];
        int count;
    } *stats = (struct TextStats *)func_00131BD8();
    int i;
    for (i = 0; i < stats->count; i++) {
        int value = stats->values[i][1];
        if (value > 0)
            hhTextPrintf(D_free_01F7EE34, "%4d ", value);
        else
            hhTextPrintf(D_free_01F7EE34, "---- ", value);
        if ((i + 1) % 6 == 0)
            hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F2E7A8);
#endif

void free_debug_freestatusjob_motion(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Motion Status.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID]:Ordered :<Status>\n");
    for (cid = 1; cid <= 16; cid++) {
        func_free_01F30240(cid, __FUNCTION__);
        hhTextPrintf(D_free_01F7EE34, "[%2d] %3d", cid, fmCharaAlphaGet(cid));
        if (func_free_01F62730(cid)) {
            CharaEnv *env = func_free_01F62A88(cid);
            float speed = func_001277E8(env->parts[0]);
            hhTextPrintf(D_free_01F7EE34, "<%4d/%4d> %4d", func_001272F0(env->parts[0]) / 32768, func_001277C8(env->parts[0]), (int)(speed * 1000.0f));
            hhTextPrintf(D_free_01F7EE34, "<%4d/%4d> %4d", func_001272F0(env->parts[1]) / 32768, func_001277C8(env->parts[1]), (int)(speed * 1000.0f));
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void free_debug_freestatusjob_task(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Task Status.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID] PC      SP      Use   ID\n");
    for (cid = 1; cid <= 16; cid++) {
        AIEnv *env = func_free_01F301E8(cid, __FUNCTION__);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA3AF8, cid);
        if (env->task) {
            u_long pc = func_00137678(env->task);
            long sp = func_00137680(env->task);
            long used = func_00137688(env->task);
            hhTextPrintf(D_free_01F7EE34, D_free_01FA3B00, pc, sp, used, func_00137600(env->task));
        } else {
            hhTextPrintf(D_free_01F7EE34, D_free_01FA36D0);
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA3AF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgmenu", D_free_01FA3B00);

void func_free_01F2EB80(void)
{
    int ids[3], count, i;
    hhTextPrintf(D_free_01F7EE34, "Event Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Annomode  %d\n", func_00167EE0());
    hhTextPrintf(D_free_01F7EE34, "AngelTime %d\n", func_free_01F38BC0());
    if (func_00164CA0(0xA17)) {
        int start = func_free_01F30700();
        hhTextPrintf(D_free_01F7EE34, "YroulMode (%d min. spend)\n", func_0015ABD0() - start);
    } else {
        hhTextPrintf(D_free_01F7EE34, "NormalMode\n");
    }
    count = func_free_01F3DF80(ids, 3);
    for (i = 0; i < count; i++)
        hhTextPrintf(D_free_01F7EE34, "EventEntry %d - %3d\n", i, ids[i]);
    for (; i < 3; i++)
        hhTextPrintf(D_free_01F7EE34, "EventEntry %d - \n", i);
    hhTextPrintf(D_free_01F7EE34, "\ntotal   - %3d/%3d\n", func_free_01F3E680(-1), func_free_01F3E630(-1));
    for (i = 1; i <= 10; i++)
        hhTextPrintf(D_free_01F7EE34, "mode %2d - %3d/%3d\n", i, func_free_01F3E680(i), func_free_01F3E630(i));
}

void func_free_01F2ED38(void)
{
    struct JudgeStats *stats = func_free_01F31E58();
    int i;
    hhTextPrintf(D_free_01F7EE34, "SP Select Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Total %d\n", stats->total);
    for (i = 0; i < stats->count; i++) {
        int percent = 0;
        if (stats->tried[i])
            percent = stats->passed[i] * 100 / stats->tried[i];
        hhTextPrintf(D_free_01F7EE34, "%2d:%8d/%8d - %3d\n", i, stats->passed[i], stats->tried[i], percent);
    }
}

#ifdef NON_MATCHING /* Model status loop layout and angle scheduling differ. */
static inline int angle_degrees(int angle)
{
    return (angle & 0xFFFF) * 360 / 65536;
}

void func_free_01F2EE48(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Model Status.\n");
    hhTextPrintf(D_free_01F7EE34, "     Body    Head    Spine\n");
    for (cid = 1; cid < CP_MAX; cid++) {
        hhTextPrintf(D_free_01F7EE34, D_free_01FA3AF8, cid);
        if (func_free_01F62730(cid)) {
            CharaEnv *env = func_free_01F62A88(cid);
            if (env) {
                hhTextPrintf(D_free_01F7EE34, "%3d/%3d %3d/%3d %3d/%3d",
                      angle_degrees(env->yaw),
                      angle_degrees(env->desired_yaw),
                      angle_degrees(env->joint[0].axis[0].current),
                      angle_degrees(env->joint[0].axis[0].target),
                      angle_degrees(env->joint[1].axis[0].current),
                      angle_degrees(env->joint[1].axis[0].target));
            }
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgmenu", func_free_01F2EE48);
#endif

void func_free_01F2F068(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "AT Status.\n");
    hhTextPrintf(D_free_01F7EE34, "PID/AT\n");
    for (cid = 1; cid <= 16; cid++) {
        CpHead *head = func_00153C40(cid);
        int at = func_001523D8(func_00152BC8(cid), 0, 99);
        hhTextPrintf(D_free_01F7EE34, "%2d:%2d %8d/%4d(%2d) %8d/%4d:%2d\n", cid, at, head->total, head->n,
                     head->pct, head->sum, head->count, func_00153A88(cid));
    }
}

void func_free_01F2F148(void)
{
    int map, i, count;
    signed char maps[8];
    float r, g, b;
    hhTextPrintf(D_free_01F7EE34, "Map Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Ambient.\n");
    hhTextPrintf(D_free_01F7EE34, "[Map] <Status>\n");
    map = func_free_01F59880();
    if (map >= 0) {
        count = func_free_01F58FD0(map, maps, 8);
        for (i = 0; i < count; i++) {
            func_free_01F5C658(maps[i], &r, &g, &b);
            hhTextPrintf(D_free_01F7EE34, "[%3d] %5d,%5d,%5d\n", maps[i], (int)(r * 1000), (int)(g * 1000), (int)(b * 1000));
        }
    }
}

static inline void show_performance(void)
{
    int i;
    hhTextPrintf(D_free_01F7EE34, "Performance Status.\n");
    for (i = 0; i < 16; i++) {
        int total = func_free_01F2FE38(i);
        const char *name = func_free_01F2FE90(i);
        int count = func_free_01F2FEE8(i);
        hhTextPrintf(D_free_01F7EE34, "[%2d:%-16s] %5d/%4d %5d\n", i, name, total, count, func_free_01F2FF40(i));
    }
    func_free_01F2FCA0();
}

void func_free_01F2F268(void)
{
    show_performance();
    return;
}

void func_free_01F2F330(void)
{
    int cid;
    Vec4 pos;
    hhTextPrintf(D_free_01F7EE34, "AutoMoveDestination Status.\n");
    for (cid = 1; cid <= 16; cid++) {
        hhTextPrintf(D_free_01F7EE34, D_free_01FA3AF8, cid);
        if (fmCharaMoveCheck(cid)) {
            PathState *state = frShellGeomPathenvGet(cid);
            hhTextPrintf(D_free_01F7EE34, "map %2d ", state->request.map);
            if (func_free_01F54748(cid, (PathPoint *)&pos))
                hhTextPrintf(D_free_01F7EE34, "pos %5d,%5d ", (int)(pos.x * 100), (int)(pos.z * 100));
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void free_debug_freestatusjob_dispstate(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Disp Status.\n");
    for (cid = 1; cid <= 16; cid++) {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        hhTextPrintf(D_free_01F7EE34, "[%2d] (%4d, %4d)", cid, env->x44, env->display_action);
        if (func_free_01F62730(cid))
            hhTextPrintf(D_free_01F7EE34, "<%4d>", func_free_01F62A88(cid)->visible);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void func_free_01F2F530(void)
{
    int i, cid;
    hhTextPrintf(D_free_01F7EE34, "SPTest.\n");
    for (i = 0; i < 18; i++) {
        hhTextPrintf(D_free_01F7EE34, "[%3d]", D_free_01F81130[i]);
        for (cid = 1; cid <= 16; cid++)
            hhTextPrintf(D_free_01F7EE34, "%c", func_free_01F320B8(D_free_01F81130[i], cid, func_00159D20()) ? 'O' : '-');
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}
