#ifndef EVA2_DESKTOP_OVERLAY_H
#define EVA2_DESKTOP_OVERLAY_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* The settings menu over the paused game. It changes `options` directly. */
void overlay_open(void);
typedef enum { OVERLAY_OPEN, OVERLAY_CLOSED, OVERLAY_QUIT } OverlayState;
/* Give it every event, the mouse's in the renderer's logical size, then draw. That is 640x480 or wider. */
OverlayState overlay_event(const SDL_Event *event);
void overlay_draw(SDL_Renderer *renderer);
/* Where to draw the pointer. False while the mouse is not in use. */
bool overlay_pointer(float *x, float *y, bool *on_row);

#endif
