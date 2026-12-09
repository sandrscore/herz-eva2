#ifndef GAME_PAD_H
#define GAME_PAD_H
/* The game's pad module (pad.c): one PadState per controller port (D_00215BC0[2]). */

#define PAD_MAX 2

/* An analog stick: raw position, the -7..7 digital steps, angle and distance. */
typedef struct PadStick {
    short x, y;                     /* +0x00 raw 0..255 */
    short ax, ay;                   /* +0x04 steps (func_001061E8) */
    float angle;                    /* +0x08 radians (atan2) */
    int dist;                       /* +0x0C */
} PadStick;

typedef struct PadState {
    unsigned char dma[0x100];       /* +0x000 scePad DMA buffer */
    unsigned char act[6];           /* +0x100 actuator data (PadActSet) */
    unsigned char align[6];         /* +0x106 actuator alignment */
    int actreq;                     /* +0x10C actuator data changed */
    int state;                      /* +0x110 scePadGetState */
    int phase;                      /* +0x114 open state machine */
    int port;                       /* +0x118 */
    int slot;                       /* +0x11C */
    int id;                         /* +0x120 controller type */
    int last;                       /* +0x124 previous type */
    unsigned char press[16];        /* +0x128 frames held, per button */
    unsigned char level[16];        /* +0x138 repeat counter, per button */
    unsigned short held;            /* +0x148 */
    unsigned short trig;            /* +0x14A pressed this frame */
    unsigned short rel;             /* +0x14C released this frame */
    unsigned short rep;             /* +0x14E repeat */
    unsigned short old;             /* +0x150 held last frame */
    short cfg;                      /* +0x152 sticks as buttons (bits 1, 2, 4, 8) */
    PadStick l;                     /* +0x154 */
    PadStick r;                     /* +0x164 */
    char pad174[0x0C];
} PadState;

extern PadState D_00215BC0[PAD_MAX];

#endif
