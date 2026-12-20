#ifndef FMMAP_H
#define FMMAP_H
/* Maps and the people on them. */
#include "im.h"
#include "shell.h"

static inline int rad2ang(float a)
{
    return (int)(a * 32768.0f / PI) & 0xFFFF;
}

/* One set of character operations for each map mode, including the two
 * implementations for ordinary maps with and without a model. */
struct CharaOps {
    int (*manual)(int);
    int (*move)(int, MovePlan *, int);
    void (*update)(int);
    int (*jump)(int, int);
    int (*motion)(int, int, int);
    int (*play)(int, int);
    int (*wait)(int);
    int (*check)(int);
    int (*end)(int);
    int (*busy)(int);
    int (*reset)(int);
    int (*current)(int);
    int (*turn)(int, int);
    int (*turn_check)(int);
    int (*turn_wait)(int);
    int (*position)(int, void *);
    int (*rotation)(int, int);
    void (*display)(int, int);
    int (*visible)(int, int, int);
    int (*proximity)(int, int);
    int (*distance)(int, int);
    void (*look)(int, int, int, int);
    int (*look_set)(int, int);
    int (*look_check)(int, int);
    int (*look_wait)(int, int);
    int (*clear)(int);
    void (*show)(int, int);
    int (*node)(int, int, int, int);
};

/* A triangle of a map's floor. */
typedef struct MapTri {
    short pt[3];
    short next[3];                  /* the triangle behind each side, or -1 */
} MapTri;

struct MapMesh {
    short x0;
    short count;
    MapPoint *pt;
    MapTri *tri;
};

/* The three objects held by a character model (fvchara.c). */
typedef struct MotionSlot {
    int thing;
    short x4;
    short state;                    /* 2 requests removal */
    char pad8[0x14];
} MotionSlot;

struct JointConstraint {
    int target, current;
    int limit, xC, speed, frames;
};

struct JointNode {
    unsigned char x0, parent, accelerate, x3;
    HHObject *object;
    HHObject *enabled;
    HHObject *tip;
    HHObject *active;
    HHObject *base;
    JointConstraint axis[2];
};

struct CharaEnv {
    char pad0[8];
    unsigned char x8, query[2];
    char padB[0x15];
    int cid, x24;
    int model;                      /* +0x28 */
    int x2C;
    HHObject *root, *node;
    HHObject *pivot;
    HHObject *parts[2];             /* +0x3C */
    HHObject *body;
    HHObject *shadow;
    char pad4C[0x24];
    int archive, variant;
    char pad78[0x38];
    HHLight *lights[2];
    char padB8[8];
    float history[12][4];
    unsigned int cursor;
    char pad184[0x27C];
    Vec4 target;
    char pad410[0x1C];
    JointNode joint[3];             /* +0x42C */
    int x504;
    char pad508[0x10];
    int motion;
    char pad51C[0x50];
    HHObject *attachment;
    char pad570[4];
    MotionSlot slot[3];
    char pad5C8[0x3C];
    int x604, x608;
    char pad60C[0x48];
    int x654;
    short x658, x65A;
    int x65C;
    void *work[2];
    char pad668[8];
};

struct GimmickPos {
    float x, y, z, w;
};

#endif
