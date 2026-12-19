#ifndef EVA2_SAVE_INFO_H
#define EVA2_SAVE_INFO_H

/* The head of the game state: the head of a save file and the caption of its slot. */
typedef struct SaveInfo {
    int magic;                      /* +0x00 0x20030729 */
    int chara;                      /* +0x04 slot picture, 1..12 */
    int face;                       /* +0x08 face picture, 1..16 */
    int flags;                      /* +0x0C */
    int kind;                       /* +0x10 1 playing, 2 episode cleared, 3 scenario cleared */
    int episode;                    /* +0x14 */
    int day;                        /* +0x18 */
    int time;                       /* +0x1C minutes of the day */
    char unk20[0x1C];
    int saves;                      /* +0x3C times saved */
    int size;                       /* +0x40 size of the save */
} SaveInfo;

#endif
