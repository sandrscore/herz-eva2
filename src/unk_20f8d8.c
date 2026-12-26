/* The "now loading" screen (nested open/close), the stage table of the current game
 * stage, and small accessors for the stage flag tables. */
#include "common.h"
#include "desktop_place.h"

typedef struct Banner {
    int spr;                        /* +0x00 "nowload1" */
    int scroll[2];                  /* +0x04 "nowload2" strips */
    int prim[2];                    /* +0x0C */
    int cb;                         /* +0x14 frame callback */
    int x;                          /* +0x18 scroll */
    int depth;                      /* +0x1C nesting */
} Banner;

typedef struct StageRec {
    unsigned char a, b, c;          /* +0 */
    unsigned char flags;            /* +3 */
    unsigned char chara;            /* +4 0xFF none */
    unsigned char sub[3];           /* +5 */
} StageRec;

typedef struct GmGame {
    char unk0[0x58688];
    unsigned char stage;            /* +0x58688 */
    char unk58689[0x13];
    StageRec rec[16];               /* +0x5869C */
} GmGame;

extern Banner D_0031E788;
extern GmGame D_00333A30;
extern char D_001DE438[2][0x28];                                /* the strip primitives */
extern unsigned char D_0038C0B8;
extern int D_0038C0C4;
extern int D_0038C14C;
extern int D_0038C158[];
extern unsigned short D_0038C170[];
extern unsigned short D_0038C970[];
extern unsigned short D_0038D170[];

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_0014B898(const char *name, int x, int y, int prio);  /* sprite create */
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B988(int spr);                             /* free */
extern int func_00146000(void *p);                              /* primitive create */
extern void func_00146130(int prim);
extern int func_00148D98(void (*func)(void));                   /* add a frame callback */
extern void func_00148E00(int cb);
extern void func_0017AAD0(void);
extern int func_001655D8(int c);

void func_0017ABA0(void)
{
    if (D_0031E788.depth == 0) {
        PLACE(REPEAT);
        D_0031E788.scroll[0] = func_0014B898("nowload2", 0, 0x1E, 1);
        D_0031E788.scroll[1] = func_0014B898("nowload2", 0, 0x1A2, 1);
        PLACE(LEFT);
        D_0031E788.prim[0] = func_00146000(D_001DE438[0]);
        PLACE(RIGHT);
        D_0031E788.prim[1] = func_00146000(D_001DE438[1]);
        PLACE(MIDDLE);
        D_0031E788.spr = func_0014B898("nowload1", 0x104, 0x134, 1);
        func_0014B410(D_0031E788.spr);
        func_0014B410(D_0031E788.scroll[0]);
        func_0014B410(D_0031E788.scroll[1]);
        D_0031E788.cb = func_00148D98(func_0017AAD0);
        func_001433A8(">>>>>>>>>>>>> NOW LOADING START >>>>>>>>>>>>>\n");
    }
    D_0031E788.depth++;
}

void func_0017AC88(void)
{
    if (D_0031E788.depth == 1) {
        func_00148E00(D_0031E788.cb);
        func_0014B988(D_0031E788.spr);
        func_0014B988(D_0031E788.scroll[0]);
        func_0014B988(D_0031E788.scroll[1]);
        func_00146130(D_0031E788.prim[0]);
        func_00146130(D_0031E788.prim[1]);
        func_001433A8("<<<<<<<<<<<<< NOW LOADING END   <<<<<<<<<<<<<\n");
    }
    D_0031E788.depth--;
}

void func_0017AD00(void)
{
}

void func_0017AD08(void)
{
}

void func_0017AD10(void)
{
    D_00333A30.stage++;
}

unsigned char func_0017AD40(void)
{
    unsigned char r = 0;

    if (D_00333A30.stage < 16)
        r = D_00333A30.rec[D_00333A30.stage].a;
    return r;
}

unsigned char func_0017AD88(void)
{
    unsigned char r = 0;

    if (D_00333A30.stage < 16)
        r = D_00333A30.rec[D_00333A30.stage].b;
    return r;
}

unsigned char func_0017ADD0(void)
{
    unsigned char r = 0;

    if (D_00333A30.stage < 16)
        r = D_00333A30.rec[D_00333A30.stage].c;
    return r;
}

int func_0017AE18(int mask)
{
    unsigned char r = 0;

    if (D_00333A30.stage < 16)
        r = D_00333A30.rec[D_00333A30.stage].flags;
    return (r & mask) != 0;
}

int func_0017AE68(void)
{
    return D_0038C0B8 + 1;
}

int func_0017AE78(void)
{
    return D_0038C14C;
}

void func_0017AE88(int v)
{
    D_0038C14C = v;
}

int func_0017AE98(int i)
{
    return D_0038C158[i];
}

void func_0017AEB0(int i, int v)
{
    D_0038C158[i] = v;
}

int func_0017AEC8(int bit, int i)
{
    return (D_0038C170[i] & (1 << bit) >> 1) != 0;
}

int func_0017AEF0(int bit, int i)
{
    return (D_0038C970[i] & (1 << bit) >> 1) != 0;
}

int func_0017AF18(int bit, int i)
{
    return (D_0038D170[i] & (1 << bit) >> 1) != 0;
}

/* The stage's character, -1 when none. */
int func_0017AF40(void)
{
    int r = 0;

    if (D_00333A30.stage < 16) {
        r = D_00333A30.rec[D_00333A30.stage].chara;
        if (r == 0xFF)
            r = -1;
    }
    return r;
}

void func_0017AF98(unsigned char *out)
{
    int i;

    if (D_00333A30.stage < 16) {
        for (i = 0; i < 3; i++) {
            unsigned char c = D_00333A30.rec[D_00333A30.stage].sub[i];

            if (!func_001655D8(c))
                out[i] = c;
        }
    }
}

int func_0017B048(void)
{
    return D_0038C0C4;
}
