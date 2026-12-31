#ifndef EVA2_DESKTOP_MOTION_H
#define EVA2_DESKTOP_MOTION_H
#include "gpu.h"

/* Frame interpolation: where each corner of a picture was one step of the game before. gs.c tells it what the
 * game draws, and gpu.c draws pictures between the two steps with it. On the drawing thread. */

extern bool motion_on;                      /* the picture being drawn has numbered objects (desktop_motion.h) */
void motion_camera(unsigned number);
void motion_matrix(const float two[2]);     /* 8 of them, a column after the other */
void motion_object(unsigned number);

/* A corner of the 3D world as the vertex program has it. x and y in 1/16 pixels, q: 1 / distance, s and t: as in GpuVertex. Every one,
 * also those not drawn, or the counting is off. Returns its number, for GpuVertex. */
unsigned motion_corner(float x16, float y16, float z, float q, float s, float t, float fog, const float color[4], const float facing[4]);
/* Around each flat shape, drawn or not. at: how many corners gpu.c has. */
void motion_shape_begin(unsigned at);
void motion_shape_end(unsigned at);

/* The picture is complete. Fills `from` for each of its corners. False if nothing moved. */
bool motion_finish(const GpuVertex *corners, unsigned count, GpuFrom *from);
/* The camera did not jump: the pictures between two steps can go from one place to the other. After motion_finish. */
bool motion_steady(void);
void motion_forget(void);                   /* another scene. While no drawing thread is at work */

#endif
