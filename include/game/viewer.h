#ifndef GAME_VIEWER_H
#define GAME_VIEWER_H

/* The character viewer (0x234 bytes): a camera and three lights (unk_211b08.c), a character
 * model with its motions from chara/NAME.har (chara.c), and a shadow under its feet. */

typedef struct HHLight HHLight;
typedef struct ViewVec { float v[4]; } ViewVec;                 /* word-aligned copy */

typedef struct ViewSeq { int rate, i4, i8; } ViewSeq;

typedef struct Viewer {
    HHObject *camera;               /* +0x000 */
    HHObject *root;                 /* +0x004 */
    HHObject *obj8;                 /* +0x008 */
    HHObject *model;                /* +0x00C the character */
    HHObject *base;                 /* +0x010 the model's parent: moved and turned by the pad */
    int loaded;                     /* +0x014 */
    int *motion;                    /* +0x018 the archive's motion IDs */
    int motionCount;                /* +0x01C */
    int motionNo;                   /* +0x020 */
    int count;                      /* +0x024 frames since the motion looped */
    int frame;                      /* +0x028 last motion frame seen */
    int i2C;                        /* +0x02C */
    int i30;                        /* +0x030 interpolated sequence playing */
    int i34;                        /* +0x034 its length */
    int i38;                        /* +0x038 its current step */
    int i3C;                        /* +0x03C */
    ViewSeq seq[8];                 /* +0x040 */
    int iA0;
    int paused;                     /* +0x0A4 */
    int iA8;                        /* +0x0A8 */
    int iAC;                        /* +0x0AC */
    int arc;                        /* +0x0B0 */
    int rot[3];                     /* +0x0B4 base rotation */
    unsigned char bgColor[3];       /* +0x0C0 background red, green, blue */
    char cur;                       /* +0x0C3 */
    char use[4];                    /* +0x0C4 lights 1-3 and the ambient light in use */
    ViewVec color[4];               /* +0x0C8 their colours (3: ambient) */
    HHLight *light[3];              /* +0x108 */
    HHObject *arrow[3];             /* +0x114 */
    float *speed;                   /* +0x120 per motion */
    HHObject *bg;                   /* +0x124 background rectangle */
    void *harData;                  /* +0x128 archive already in memory */
    int harSize;                    /* +0x12C */
    int i130;
    char motionName[0x100];         /* +0x134 */
} Viewer;

static inline void view_pos_set(HHObject *obj, ViewVec *pos)
{
    *(ViewVec *)obj->pos = *pos;
    obj->flags |= 0x440000;
}

#endif
