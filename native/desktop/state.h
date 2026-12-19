#ifndef EVA2_DESKTOP_STATE_H
#define EVA2_DESKTOP_STATE_H

#include <stddef.h>
#include <stdint.h>
#include "game/save_info.h"

/* Shared host storage for the fields used by saveload.c and gmmain.c.
 * Keep unknown bytes intact and never put host pointers in a card image. */
typedef struct GmGame {
    SaveInfo head;
    unsigned char body[0x50C88 - sizeof(SaveInfo)];
    int unk50C88, unk50C8C, unk50C90;
    int minutes, statplayer, money;
    int unk50CA0, unk50CA4, unk50CA8, unk50CAC;
    int64_t flags;
    char unk50CB8[0x18];
    int unk50CD0, unk50CD4, unk50CD8;
    unsigned char tail[0x66EE8 - 0x50CDC];
} GmGame;

_Static_assert(sizeof(SaveInfo) == 0x44, "save header");
_Static_assert(offsetof(GmGame, money) == 0x50C9C, "money offset");
_Static_assert(offsetof(GmGame, flags) == 0x50CB0, "flags offset");
_Static_assert(sizeof(GmGame) == 0x66EE8, "save size");
extern GmGame D_00333A30;
#endif
