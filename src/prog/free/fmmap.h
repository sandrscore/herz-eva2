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

#endif
