#ifndef EVA2_DESKTOP_EXTRAS_H
#define EVA2_DESKTOP_EXTRAS_H
#include "cheats.h"

/* The Extras page: the mods and, if the player wants them, cheats, and scenes and battles to look at. It is drawn and closed like the settings (settings.h). */
void extras_open(void);
extern Show extras_show;        /* what the player chose to see, until game.c shows it */
extern int extras_clock;        /* frames in a minute of the game, or 0 */

#endif
