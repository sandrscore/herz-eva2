#ifndef DESKTOP_SAVES_H
#define DESKTOP_SAVES_H

/* The desktop build has no memory cards. Each scenario has its own 99 files, in its own folder
 * (native/desktop/card.c). */
#ifdef EVA2_DESKTOP
#include "platform.h"
#include "game/save_info.h"

enum { SAVE_SCENARIOS = 27, SAVE_FILES = 99 };
enum { SAVE_NONE, SAVE_GOOD, SAVE_BROKEN };

typedef struct SaveFile {
    SaveInfo info;                  /* of a good one */
    int state;                      /* SAVE_* */
    long long time;                 /* when it was saved */
} SaveFile;

/* Reads the list of a scenario, 1..27. Returns how many good saves there are. */
extern CROSS int desktop_saves(int scenario, SaveFile *files);
/* The memory card is this scenario's folder from now on. */
extern CROSS void desktop_save_folder(int scenario);
#endif

#endif
