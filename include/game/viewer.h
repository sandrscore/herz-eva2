#ifndef GAME_VIEWER_H
#define GAME_VIEWER_H

/* The character viewer (0x234 bytes): a camera and three lights (unk_211b08.c), a character
 * model with its motions from chara/NAME.har (chara.c), and a shadow under its feet. */

typedef struct HHLight HHLight;
typedef struct ViewVec { float v[4]; } ViewVec;                 /* word-aligned copy */

typedef struct Viewer {
    HHObject *camera;               /* +0x000 */
    HHObject *root;                 /* +0x004 */
    HHObject *obj8;                 /* +0x008 */
    HHObject *model;                /* +0x00C the character */
    HHObject *shadow;               /* +0x010 */
    int loaded;                     /* +0x014 */
    int *motion;                    /* +0x018 the archive's motion IDs */
    int motionCount;                /* +0x01C */
    int motionNo;                   /* +0x020 */
    int ended;                      /* +0x024 */
    int frame;                      /* +0x028 last motion frame seen */
    int i2C;                        /* +0x02C */
    int i30;                        /* +0x030 */
    char pad34[0xA4 - 0x34];
    int iA4;                        /* +0x0A4 */
    int iA8;                        /* +0x0A8 */
    int iAC;                        /* +0x0AC */
    int arc;                        /* +0x0B0 */
    int iB4, iB8, iBC;              /* +0x0B4 */
    char sel[3];                    /* +0x0C0 */
    char cur;                       /* +0x0C3 */
    char use[3];                    /* +0x0C4 light in use */
    char ambientOn;                 /* +0x0C7 */
    ViewVec color[3];               /* +0x0C8 */
    ViewVec ambient;                /* +0x0F8 */
    HHLight *light[3];              /* +0x108 */
    HHObject *arrow[3];             /* +0x114 */
    float *speed;                   /* +0x120 per motion */
    int i124;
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
