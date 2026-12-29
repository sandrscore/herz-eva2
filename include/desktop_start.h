#ifndef DESKTOP_START_H
#define DESKTOP_START_H

/* The bar's Load and Quit, and the settings screen (native/desktop/game.c). The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
#include "platform.h"

/* With the logos and the movie, at "PUSH ANY BUTTON", at the load screen, at Option in the title menu, or with the movie alone
 * (only title.c uses that one) */
enum { START_NORMAL, START_TITLE, START_LOAD, START_MENU, START_MOVIE };
/* What the title screen should begin with. Asked once: after that it is START_NORMAL. */
extern CROSS int desktop_start_request(void);
extern CROSS void desktop_start_settings(void);     /* after START_MENU: the game's settings are again what the player chose */
extern CROSS void desktop_start_loaded(void);       /* after START_LOAD: the game goes on with that save */
extern CROSS void desktop_start_cancelled(void);    /* or not: back to the game before it, so this does not return */

/* The settings screen in place of the options. The game's tasks go on under it. */
extern CROSS void desktop_settings_open(void);
extern CROSS int desktop_settings_busy(void);
/* The game's four settings, in every frame. Not 0 if they are different now: the player has chosen one, or the voices follow the
 * port's own setting. */
enum { SETTINGS_CHOSEN = 1, SETTINGS_FOLLOWED = 2 };
extern CROSS int desktop_settings_game(int *settings);
extern void desktop_options_frame(void);            /* option.c: takes them over */
extern int desktop_options_chosen;                  /* the player has changed one since this was last cleared */
#endif

#endif
