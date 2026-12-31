#ifndef EVA2_DESKTOP_SETTINGS_H
#define EVA2_DESKTOP_SETTINGS_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* The settings screen, in place of the game's own options. It changes `options` directly. */
void settings_open(void);
void settings_close(void);
bool settings_are_open(void);                   /* or another page like it (pages.h) */
void settings_event(const SDL_Event *event);    /* every one while it is open, the mouse's in units of ui.h */
void settings_draw(float view);                 /* between ui_begin and ui_end */

void settings_look_again(void);                 /* the mods may have changed */

extern int settings_japanese;                   /* the language of the menus here, and of the next game */
extern bool settings_pack;                      /* a mod with textures is in use */
extern bool settings_waits;                     /* the running game does not use the chosen mods yet */
extern bool settings_menu_entry;                /* the program can be put into the applications menu (menu_entry.h) */
extern int settings_in_menu;                    /* and should be there */
extern const char *settings_mods_folder;        /* where the player puts mods */

#endif
