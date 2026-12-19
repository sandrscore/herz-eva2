#include "common.h"
#include "game_assert.h"
#include "hahig/hhmem.h"

#ifndef NULL
#define NULL 0
#endif
#define Arraysize(a) (sizeof(a) / sizeof((a)[0]))

/* gmmain.c: the game's mode loop. Each mode is an overlay in prog/; its entry returns the
 * next mode. Heap statistics before and after each mode are kept in two rings of 8. */

typedef struct MemStat {
    int used, free, total, maxfree, large;
    int count;
} MemStat;

/* Passed to each overlay's entry; the first word is the mode that ran before it. */
typedef struct GmModeWork {
    int prev;
    char pad[0x64];
} GmModeWork;

typedef struct GmTable3E0 {
    int w[0xF8];
} GmTable3E0;

typedef struct GmEntry {
    int unk0;
    int unk4;
    char unk8[0x14];
} GmEntry;

/* D_00384738..: a header word, then the table and entries (each addressed by its own
 * symbol in the original), and two flags at +0x794C. */
typedef struct GmWorld {
    int unk0;                           /* +0x0000 */
    char pad4[0x794C - 4];              /* D_0038473C table, D_00384B1C entries */
    short unk794C, unk794E;
} GmWorld;

/* The part of the game state (D_00333A30) that gmmain owns. */
#ifdef EVA2_DESKTOP
#include "state.h"
#include "loop.h"
#include "tasks.h"
int func_0015C5D0(void);
#else
typedef struct GmGame {
    char pad0[0x50C88];
    int unk50C88, unk50C8C, unk50C90;   /* 0x3846B8.. */
    int minutes;                        /* +0x50C94 */
    int statplayer;                     /* +0x50C98 */
    int money;                          /* +0x50C9C */
    int unk50CA0, unk50CA4, unk50CA8, unk50CAC;
    long flags;                         /* +0x50CB0 */
    char unk50CB8[0x18];
    int unk50CD0, unk50CD4, unk50CD8;
} GmGame;
#endif

extern GmGame D_00333A30;

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_001433A8(const char *fmt, ...);                /* debug print */
#ifndef EVA2_DESKTOP
extern void hhTaskSleep(int n);
#endif
extern void hhTaskTrans(void);
extern unsigned int D_001D3A38;                                 /* frame counter (not volatile here) */
extern void func_0014AF30(MemStat *st);
extern void func_0014A7D8(void);
extern void func_0014A7F8(unsigned int from, unsigned int to);
extern int func_001408B0(const char *name);
extern int func_00140990(GmModeWork *work);
extern void func_0015D960(void);
extern void func_0017F420(void);
extern void func_0017C3F8(void);
extern void func_0015DAE8(void);
extern int func_00106408(void);
extern int func_00106418(void);
extern void func_00147CC8(int i);
extern void func_00147D70(int i);
extern void func_0014FCB8(const char *s, int se, int mask);
extern int func_00164CA0(int id);
extern int func_0015D530(void);
extern int *func_0015CDC8(int);
extern int func_0015CEB0(int);
extern void func_0015D020(void *);
extern void func_0017F758(void);

void func_0015C6A0(void);
int func_0015C830(void);

extern int D_00317BE8;                  /* current mode */
#ifdef EVA2_DESKTOP
GmModeWork D_00317BF0;
#else
extern GmModeWork D_00317BF0;
#endif
extern const char *D_001DC338[];        /* overlay of each mode */
extern unsigned int D_001DC330, D_001DC334;
extern MemStat D_00317C58[8];           /* heapstat */
extern HHMemStat D_00317D18[8];         /* hhmemstat */
extern int D_001DC350[];
extern GmTable3E0 D_001DC370;
extern GmWorld D_00384738;
extern GmTable3E0 D_0038473C;
extern GmEntry D_00384B1C[5];

INCLUDE_RODATA("asm/nonmatchings/gmmain", D_002080C8);

INCLUDE_RODATA("asm/nonmatchings/gmmain", D_002080E0);

INCLUDE_RODATA("asm/nonmatchings/gmmain", D_002080F0);

INCLUDE_RODATA("asm/nonmatchings/gmmain", D_00208100);

INCLUDE_RODATA("asm/nonmatchings/gmmain", D_00208110);

/* The mode loop: run each mode's overlay until one returns a mode with no overlay. */
/* The mode loop: run each mode's overlay until one returns a mode with no overlay. */
static __inline__ const char *gm_overlay(int mode)
{
    return D_001DC338[mode];
}

void func_0015C348(void)
{
#ifndef EVA2_DESKTOP
    MemStat before, after;
    unsigned int frame0, frame1;
#endif
    const char *name;
    int mode, next;

    func_001BD148(&D_00317BF0, 0, sizeof(D_00317BF0));
    D_00317BF0.prev = 0;
    while (1) {
        D_00317BE8 = 1;
#ifdef EVA2_DESKTOP
        while (!func_0015C5D0())
            hhTaskTrans();
#else
        func_0015D960();
        func_0015C6A0();
        func_0017F420();
        func_0017C3F8();
#endif
        while (1) {
            name = D_001DC338[mode = D_00317BE8];
            if (name == NULL) {
                func_001433A8("No overlay module.\n");
#ifdef EVA2_DESKTOP
                return;
#else
                func_0015DAE8();
#endif
                break;
            }
            hhTaskSleep(4);
#ifndef EVA2_DESKTOP
            frame0 = D_001D3A38;
            func_0014AF30(&before);
            D_00317C58[D_001DC330] = before;
            if (++D_001DC330 >= 8)
                D_001DC330 = 0;
            func_00119E48(&D_00317D18[D_001DC334]);
            if (++D_001DC334 >= 8)
                D_001DC334 = 0;
#endif
            hhTaskSleep(4);
            func_001433A8("overlay '%s' loading...\n", name);
#ifdef EVA2_DESKTOP
            next = desktop_mode(name, D_00317BF0.prev);
#else
            func_001408B0(name);
            next = func_00140990(&D_00317BF0);
#endif
            D_00317BF0.prev = mode;
            D_00317BE8 = next;
            hhTaskSleep(4);
#ifndef EVA2_DESKTOP
            func_0014AF30(&after);
            frame1 = D_001D3A38;
#endif
            hhTaskSleep(4);
#ifndef EVA2_DESKTOP
            if (before.count < after.count || before.used < after.used)
                func_0014A7D8();
            func_001433A8("＜モードで確保したメモリ＞\n");
            func_0014A7F8(frame0, frame1);
            func_001433A8("＜メモリ状況＞\n開始時：%4d 領域（%8d Ｂｙｔｅｓ）\n終了時：%4d 領域（%8d Ｂｙｔｅｓ）\n最大連続開き領域   %8d Ｂｙｔｅｓ\n",
                          before.count, before.used, after.count, after.used, after.maxfree);
#endif
        }
    }
}

int func_0015C590(void)
{
    return D_00317BE8;
}

int func_0015C5A0(void)
{
    return D_00317BF0.prev;
}

void func_0015C5B0(int mode)
{
    D_00317BE8 = mode;
}

GmModeWork *func_0015C5C0(void)
{
    return &D_00317BF0;
}

/* Wait up to 60 frames for the controller check; nonzero when a DUALSHOCK 2 is connected. */
int func_0015C5D0(void)
{
    int i = 0;
    int r = func_00106408();

    do {
        switch (r) {
        case 0:
        case 2:
            func_001433A8("コントローラの接続チェックにかかった時間 (%dv)\n", i);
            return 0;
        case 6:
            func_001433A8("コントローラの接続チェックにかかった時間 (%dv)\n", i);
            return func_00106418();
        }
        i++;
        hhTaskTrans();
        r = func_00106408();
    } while (i < 60);
    return 0;
}

void func_0015C6A0(void)
{
    if (func_0015C5D0() == 0) {
        func_00147CC8(1);
        do {
            func_0014FCB8("アナログコントローラ（ＤＵＡＬＳＨＯＣＫ ２）が\n接続されていません。コントローラ端子１に\nアナログコントローラ（ＤＵＡＬＳＨＯＣＫ ２）を\n正しく接続して、何かボタンを押してください。", 0x4D, 0xFFF);
        } while (func_0015C5D0() == 0);
        hhTaskTrans();
        func_00147D70(1);
    }
}

#define heapstat D_00317C58
#define hhmemstat D_00317D18
MemStat *func_0015C718(int step)
{
#line 283 "gmmain.c"
    ASSERT(step >= 0 && step < Arraysize(heapstat));
    return &heapstat[(D_001DC330 - step) & 7];
}

HHMemStat *func_0015C780(int step)
{
#line 301 "gmmain.c"
    ASSERT(step >= 0 && step < Arraysize(hhmemstat));
    return &hhmemstat[(D_001DC334 - step) & 7];
}

int func_0015C7F0(void)
{
    if (func_0015C830() < 4)
        return func_00164CA0(0xA0D);
    return 0;
}

int func_0015C830(void)
{
    return func_0015D530();
}

long func_0015C848(int n)
{
    return D_00333A30.flags & (1L << (n - 1));
}

void func_0015C868(int n)
{
    D_00333A30.flags |= 1L << (n - 1);
}

int func_0015C8A0(void)
{
    return D_00333A30.money;
}

void func_0015C8B0(int v)
{
    D_00333A30.money = v;
}

void func_0015C8C0(int v)
{
    D_00333A30.money += v;
}

void func_0015C8F0(int v)
{
    int m = D_00333A30.money - v;

    if (m < 0)
        m = 0;
    D_00333A30.money = m;
}

int func_0015C928(void)
{
    return D_00333A30.unk50CA0;
}

void func_0015C938(int v)
{
    D_00333A30.unk50CA0 = v;
}

int func_0015C948(void)
{
    return D_00333A30.unk50CA4;
}

void func_0015C958(int v)
{
    D_00333A30.unk50CA4 = v;
}

void func_0015C968(void)
{
    D_00333A30.unk50CA4++;
}

int func_0015C998(void)
{
    return D_00333A30.unk50CA8;
}

void func_0015C9A8(int v)
{
    D_00333A30.unk50CA8 = v;
}

void func_0015C9B8(int v)
{
    func_0015C9A8(func_0015C998() + v);
}

void func_0015C9E0(int v)
{
    func_0015C9A8(func_0015C998() - v);
}

void *func_0015CA08(void)
{
    return D_00333A30.unk50CB8;
}

int func_0015CA18(void)
{
    return D_00333A30.unk50CD0;
}

void func_0015CA28(int v)
{
    D_00333A30.unk50CD0 = v;
}

/* Add up to the cap of 99; returns the amount added. */
int func_0015CA38(int n)
{
    int cur = func_0015CA18();

    if (cur + n >= 100)
        n = 99 - cur;
    func_0015CA28(cur + n);
    return n;
}

int func_0015CA88(void)
{
    return D_00333A30.unk50CD4;
}

void func_0015CA98(int v)
{
    D_00333A30.unk50CD4 = v;
}

void func_0015CAA8(void)
{
    int i = func_0015CA88();

    func_0015CA98(D_001DC350[i]);
}

int func_0015CAD8(void)
{
    return D_00333A30.unk50C88;
}

void func_0015CAE8(int v)
{
    D_00333A30.unk50C88 = v;
}

int func_0015CAF8(void)
{
    return D_00333A30.unk50C8C;
}

void func_0015CB08(int v)
{
    D_00333A30.unk50C8C = v;
}

int func_0015CB18(void)
{
    return D_00333A30.unk50C90;
}

void func_0015CB28(int v)
{
    D_00333A30.unk50C90 = v;
}

int func_0015CB38(void)
{
    return D_00333A30.unk50CD8;
}

void func_0015CB48(int v)
{
    D_00333A30.unk50CD8 = v;
}

void func_0015CB58(void)
{
    func_0015CB48(func_0015CB38() + 1);
}

void func_0015CB78(void)
{
    GmEntry *e;
    int i;

    D_0038473C = D_001DC370;
    for (i = 0, e = D_00384B1C; i < 5; i++, e++) {
        int *q = func_0015CDC8(func_0015CEB0(i));

        e->unk0 = 0;
        e->unk4 = *q;
        func_0015D020(e->unk8);
    }
    D_00384738.unk0 = 0;
    D_00384738.unk794C = 0;
    D_00384738.unk794E = 0;
    func_0017F758();
}

void func_0015CCB0(void) {
}

void func_0015CCB8(void) {
}
