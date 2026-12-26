#ifndef EVA2_DESKTOP_OVERLAY_H
#define EVA2_DESKTOP_OVERLAY_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* The settings menu over the paused game. It changes `options` directly. */
void overlay_open(void);
typedef enum { OVERLAY_OPEN, OVERLAY_CLOSED, OVERLAY_QUIT } OverlayState;
/* Give it every event, then draw. The renderer's logical size is 640x480 or wider. */
OverlayState overlay_event(const SDL_Event *event);
void overlay_draw(SDL_Renderer *renderer);

#endif
