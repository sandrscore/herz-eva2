#ifndef SHELL_H
#define SHELL_H
/* What the free mode keeps about each person (freedb.c). */
#include "im.h"

/* What a person is doing: fcstate.c. */
struct AIEnv {
    int npc;                        /* not the player */
    int mode;                       /* +0x04 */
    HHTask *task;                   /* +0x08 the thread that plays events */
    int last;                       /* +0x0C the event before */
    int target;                     /* +0x10 and whom it was with */
    Im *im;                         /* +0x14 the event of another person it is part of */
    Im own;                         /* +0x18 */
    unsigned char playing;          /* +0x11C */
    unsigned char suspended;        /* +0x11D */
    short x11E;
    int first;                      /* +0x120 */
    int x124;
    int ignore;                     /* +0x128 not to be taken into events */
    int nearmiss;                   /* +0x12C */
    int next;                       /* +0x130 the event reserved */
    short x134, x136, x138, x13A;
    char pad13C[0x38];
    int x174;
    int interval[6];                /* +0x178 */
    int elapsed[6];                 /* +0x190 */
    short prevmap;                  /* +0x1A8 */
    char pad1AA[0x96];
    int nearflag;                   /* +0x240 */
    char pad244[0xC];
    int reentry;                    /* +0x250 */
    unsigned char waitable;         /* +0x254 */
    unsigned char locked;           /* +0x255 */
    unsigned char x256;
    unsigned char keep;             /* +0x257 what ignore becomes after a restart */
    unsigned short wait776;         /* +0x258 */
    unsigned short wait777;         /* +0x25A */
    char pad25C[0xC4];
};

/* Where a person is: fmchara.c. */
struct GeomEnv {
    int map;
    char pad4[0x40];
    short x44;
    short pad46;
    float run;                      /* +0x48 metres a frame */
    float walk;                     /* +0x4C */
    float back;                     /* +0x50 */
    float side;                     /* +0x54 */
    float hekomi;                   /* +0x58 walking when down */
    float speed;                    /* +0x5C of the motion */
    int x60, x64, x68, x6C, x70;
    char pad74[0xAC];
    char path[0x11F0];              /* +0x120 */
};

typedef struct ShellEnv {
    char pad0[0x400];
    AIEnv ai;                       /* +0x400 */
    GeomEnv geom;                   /* +0x720 */
} ShellEnv;

extern ShellEnv D_free_01FB6430[CP_MAX];

extern AIEnv *func_free_01F301E8(int cid, const char *who);
extern GeomEnv *func_free_01F30240(int cid, const char *who);
extern Im *_fcAIStateIMArgGet(int cid, const char *who);

/* A thing on the map to be used. */
typedef struct Gimmick {
    unsigned char x0, x1, x2;
    unsigned char kind;
} Gimmick;

#define PID_OK(cid) ((cid) >= CP_SHINJI && (cid) < CP_MAX)

#endif
