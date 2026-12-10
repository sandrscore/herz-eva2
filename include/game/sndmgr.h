#ifndef GAME_SNDMGR_H
#define GAME_SNDMGR_H

typedef struct SndSlot {
    int handle;                     /* -1 when free */
    int sid;
} SndSlot;

/* The scene sound manager. */
typedef struct SndMgr {
    unsigned int mode;              /* +0x00 0 free events, 1 battle, 7 angel, 8 start... */
    int scene;                      /* +0x04 */
    int handle;                     /* +0x08 bank handle */
    int bank;                       /* +0x0C sound bank, 0 when none */
    int (*sid)(unsigned int id);    /* +0x10 the scene's ID table */
    SndSlot slot[4];                /* +0x14 */
} SndMgr;

extern SndMgr D_0031E750;

#endif
