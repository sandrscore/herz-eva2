#ifndef FVMAP_H
#define FVMAP_H

#include "fmmap.h"

/* The map supplies up to 16 cameras. A separate camera is positioned
 * explicitly during events and when the map has no cameras. */
typedef struct MapCameras {
    HHObject *camera[16];
    HHObject *target;
    HHObject *parent;
    HHObject *manual;
    HHObject *follow;
    HHObject *callback, *extra;
    HHObject *active;
    int id;
    int previous;
    int override;
    int count;
    int automatic;
    int lock;
} MapCameras;

struct HHScene {
    HHCamera *camera;
    char pad4[12];
    HHLight *ambient;
};

extern MapCameras D_free_01FD9450;

#endif
