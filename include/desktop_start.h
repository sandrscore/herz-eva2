#ifndef DESKTOP_START_H
#define DESKTOP_START_H

/* The bar's Load, Reset and Quit, and the settings screen (native/desktop/game.c). The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
#include "platform.h"

enum { START_NORMAL, START_TITLE, START_LOAD };     /* with the logos, at the title menu, or at its load screen */
/* What the title screen should begin with. Asked once: after that it is START_NORMAL. */
extern CROSS int desktop_start_request(void);
extern CROSS void desktop_start_loaded(void);       /* after START_LOAD: the game goes on with that save */
extern CROSS void desktop_start_cancelled(void);    /* or not: back to the game before it, so this does not return */

extern int desktop_load_only;                       /* saveload.c: the load screen was opened from the bar */

/* The settings screen in place of the options. The game's tasks go on under it. */
extern CROSS void desktop_settings_open(void);
extern CROSS int desktop_settings_busy(void);
/* The game's four settings, in every frame. 1 if the player has changed them. */
extern CROSS int desktop_settings_game(int *settings);
extern void desktop_options_frame(void);            /* option.c: takes them over */
extern int desktop_options_chosen;                  /* the player has changed one since this was last cleared */
#endif

#endif
