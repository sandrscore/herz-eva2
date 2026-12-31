#ifndef DESKTOP_START_H
#define DESKTOP_START_H

/* The bar's Load and Quit, and the settings screen (native/desktop/game.c). The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
#include "platform.h"

/* With the logos and the movie, at "PUSH ANY BUTTON", at the load screen, at Option or Extras in the title menu, with a scene or battle from
 * the Extras page, or with the movie alone (only title.c uses that one) */
enum { START_NORMAL, START_TITLE, START_LOAD, START_MENU, START_EXTRAS, START_SHOW, START_MOVIE };
/* What the title screen should begin with. Asked once: after that it is START_NORMAL. */
extern CROSS int desktop_start_request(void);
extern CROSS void desktop_start_loaded(void);       /* after START_LOAD: the game goes on with that save */
extern CROSS void desktop_start_cancelled(void);    /* or not: back to the game before it, so this does not return */

/* The settings screen in place of the options. The game's tasks go on under it. */
extern CROSS void desktop_settings_open(void);
extern CROSS void desktop_extras_open(void);        /* or the Extras page, from the title menu */
extern void desktop_extras_run(void);               /* option.c: until the player leaves it */
extern CROSS int desktop_settings_busy(void);
/* The original keeps four settings in the save: sound output (0 stereo, 1 mono), speed of time (0 normal, 1 fast, 2 slow), vibration
 * and voices (0 on, 1 off). Here they are the port's, and the game gets them in every frame. 1 if one was different. */
extern CROSS int desktop_settings_game(int *settings);
extern void desktop_options_frame(void);            /* option.c: applies them */
/* Cheats and the Extras page (native/desktop/cheats.c) */
extern int cheat_show(void);                        /* after START_SHOW: the next mode, or 0 to go back to the game before it */
extern void desktop_cheats_frame(void);
extern CROSS void desktop_file_used(void);          /* the player has loaded or saved a file */
extern CROSS void desktop_cheats_off(void);         /* another game begins, new or loaded: without the cheats that stay on */
extern int desktop_cheats_wait(void);               /* in the loop of the free roam. 0 ends it */
/* The PC was late and this display period is over already. Its picture is not worth drawing, or a slow PC would draw twice as much. */
extern int desktop_catching_up;                     /* kernel.c */
#endif

#endif
