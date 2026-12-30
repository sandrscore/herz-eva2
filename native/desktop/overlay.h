#ifndef EVA2_DESKTOP_OVERLAY_H
#define EVA2_DESKTOP_OVERLAY_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* The bar over the running game, not over the title screen: Escape, or Select on a controller. What is chosen in it is done by game.c. */
typedef enum { OVERLAY_NOTHING, OVERLAY_SETTINGS, OVERLAY_EXTRAS, OVERLAY_RETURN, OVERLAY_LOAD, OVERLAY_TITLE, OVERLAY_QUIT, OVERLAY_RESTART, OVERLAY_CHEATS } OverlayChoice;
void overlay_open(void);
/* Whether to start the new version (update.h) now: over the bar if it is open, or alone, also over the settings */
void overlay_ask_restart(void);
void overlay_ask_cheats(void);          /* whether to turn them on, over the Extras page */
void overlay_close(void);
void overlay_hide(void);                /* the same, but it is gone at once */
bool overlay_is_open(void);             /* and takes all input */
extern bool overlay_in_game;            /* there may be something to save */
extern bool overlay_viewing;            /* a scene or battle from the Extras page is running, and the game waits */
/* Give it every event while it is open, the mouse's in units of ui.h. It closes itself on a choice. */
OverlayChoice overlay_event(const SDL_Event *event);
/* Between ui_begin and ui_end, also when it is closed: it goes out of sight. True if anything was drawn. */
bool overlay_draw(float view);
void menu_sound(int number);            /* game.c: one of the game's sound effects */
enum { SOUND_MOVE = 0x3F, SOUND_YES = 0x3D, SOUND_NO = 0x4F, SOUND_REFUSED = 0x3E };     /* the last: an empty choice bubble */

#endif
