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
    int enabled;
    HHObject *tip;
    int active;
    HHObject *base;
    JointConstraint axis[2];
};

struct CharaEnv {
    char pad0[8];
    unsigned char x8, query[2];
    char padB[0x1D];
    int model;                      /* +0x28 */
    char pad2C[0x10];
    HHObject *parts[2];             /* +0x3C */
    char pad44[0x3E8];
    JointNode joint[3];             /* +0x42C */
    char pad504[0x68];
    HHObject *attachment;
    char pad570[4];
    MotionSlot slot[3];
    char pad5C8[0xA8];
};

struct GimmickPos {
    float x, y, z, w;
};

#endif
