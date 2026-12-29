#ifndef EVA2_DESKTOP_SETTINGS_H
#define EVA2_DESKTOP_SETTINGS_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* The settings screen, in place of the game's own options. It changes `options` and settings_game directly. */
void settings_open(void);
void settings_close(void);
bool settings_are_open(void);
void settings_event(const SDL_Event *event);    /* every one while it is open, the mouse's in units of ui.h */
void settings_draw(float view);                 /* between ui_begin and ui_end */

/* The game's own, which are part of a save: sound output (0 stereo, 1 mono), speed of time (0 normal, 1 fast, 2 slow), vibration and
 * voices (0 on, 1 off, which follows options.voices). settings_changed: the player changed one, and the game does not know yet. */
enum { GAME_OUTPUT, GAME_SPEED, GAME_VIBRATION, GAME_VOICES, GAME_SETTINGS };
extern int settings_game[GAME_SETTINGS];
extern bool settings_changed;
extern int settings_japanese;                   /* the language of the menus here, and of the next game */
extern bool settings_translated;                /* there is another one than Japanese */
extern bool settings_pack;                      /* there is an HD pack */

#endif
