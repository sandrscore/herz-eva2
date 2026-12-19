#ifndef NPC_H
#define NPC_H
/* What the others do by themselves (fcnpc.c): a script for each desire. */
#include "shell.h"
#include "spim.h"

/* One thing to do: an event, when, and a small program that says how much it is wanted. */
struct NpcScript {
    unsigned short number;          /* the event; 1: go elsewhere */
    unsigned char condition;        /* +0x02 npccond.c */
    unsigned char x3;
    unsigned short arg;             /* +0x04 what for, when going */
    unsigned char flags;            /* +0x06 1: fulfils the desire, 2: not after a near miss */
    unsigned char x7;
    unsigned short who;             /* +0x08 person bits, from the last person up */
    unsigned short nomap[3];        /* +0x0A map bits: not there */
    unsigned short code[24];        /* +0x10 npcscript.c; 0 ends it */
};

typedef struct NpcTable {
    struct {
        short first, count;
    } desire[24];                   /* 16 and up: at home, by the hour */
    NpcScript script[1];            /* +0x60 */
} NpcTable;

/* The choice so far. */
struct NpcSel {
    NpcScript *script;
    int count;
    int number;                     /* +0x08 the event; < 0 none */
    int pas;                        /* +0x0C with whom */
    unsigned int map;               /* +0x10 where to */
    unsigned int arg;                        /* +0x14 */
    int x18;
    int total;                      /* +0x1C of the weights */
    int satisfy;                    /* +0x20 */
};

/* Where a person goes (Im.state when the event is 1). */
typedef struct ImGo {
    unsigned long state : 32;
    unsigned long arg : 12;
    unsigned long next : 12;        /* the event to play there */
    unsigned long flags : 2;        /* 1: arg is a spot, not a thing; 2: to where it last went */
    unsigned long map : 6;
} ImGo;
typedef union ImState {
    int state;
    ImGo go;
} ImState;
#define IM_GO(im) (((ImState *)&(im)->state)->go)

extern int func_free_01F35918(unsigned short *code, int act, int pas);
extern int func_free_01F364D0(int cid, NpcSel *sel, int condition, int arg);
extern int func_free_01F36520(NpcScript *script);
extern int func_free_01F37028(int cid);

#endif
