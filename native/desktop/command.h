#ifndef EVA2_DESKTOP_COMMAND_H
#define EVA2_DESKTOP_COMMAND_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* What a key, a button or the mouse means in the bar and in the settings. */
typedef enum {
    COMMAND_NONE, COMMAND_UP, COMMAND_DOWN, COMMAND_LEFT, COMMAND_RIGHT, COMMAND_YES, COMMAND_NO, COMMAND_HIDE,
    COMMAND_BEFORE, COMMAND_AFTER,              /* another tab */
    COMMAND_CLICK, COMMAND_WHEEL_UP, COMMAND_WHEEL_DOWN, COMMAND_MOVED
} Command;

void command_start(void);                       /* something opens */
Command command_of(const SDL_Event *e);         /* the mouse's in units of ui.h */
Command command_repeat(void);                   /* in every picture: a direction that is held */
/* Something is highlighted only under the mouse, with a controller, or after the first key, which does nothing else. With
 * the mouse, `over` says whether it is on something. */
bool command_lit(bool over);
bool command_mouse(float *x, float *y);         /* where it is. False while it is not in use */
bool command_dragging(void);                    /* its left button is down */

#endif
