#ifndef FMMAP_H
#define FMMAP_H
/* Maps and the people on them. */
#include "im.h"
#include "shell.h"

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

typedef struct CharaEnv {
    char pad0[0x574];
    MotionSlot slot[3];
    char pad5C8[0xA8];
} CharaEnv;

struct GimmickPos {
    float x, y, z, w;
};

#endif
