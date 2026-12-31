#ifndef EVA2_DESKTOP_EXTRAS_H
#define EVA2_DESKTOP_EXTRAS_H
#include "cheats.h"

/* The Extras page: achievements, the mods and, if the player wants them, cheats, and scenes and battles to look at. It is drawn and closed like the settings (settings.h). */
void extras_open(void);
void extras_allow(void);        /* the player has been warned and wants the cheats' pages */
void extras_warn_again(void);
void extras_cheats_off(void);   /* those that stay on: rules and the clock. Skipping scenes is none */
extern Show extras_show;        /* what the player chose to see, until game.c shows it */
extern int extras_clock;        /* frames in a minute of the game, or 0 */

/* Names, in the language of the menus, or NULL */
const char *extras_person(int who);
const char *extras_scenario(int number);
const char *extras_place(int room);
const char *extras_angel(int uid);

#endif
