#ifndef EVA2_DESKTOP_POINTER_H
#define EVA2_DESKTOP_POINTER_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* The mouse in the game, and the pointer drawn for it. Places are in the PS2's pixels: 512x448,
 * and more on both sides in a wide picture. */
void pointer_reset(void);
void pointer_move(float x, float y);
void pointer_leave(void);                       /* it is outside the window */
void pointer_wake(void);                        /* a click: the mouse is in use */
void pointer_sleep(void);                       /* a key or a controller is */
bool pointer_awake(void);
void pointer_wheel(float down);

/* The start of a frame. What the game said in the last one counts now. */
typedef struct {
    bool menu;                                  /* something can be clicked */
    bool hit;                                   /* the click was on it */
    unsigned press;                             /* the buttons that presses */
    int wheel;                                  /* -1 up, 1 down */
} PointerFrame;
PointerFrame pointer_frame(bool click);

/* Over the finished picture, which fills `area` and is `view` wide when it is 480 high. */
void pointer_draw(SDL_Renderer *renderer, SDL_FRect area, float view);
/* In the settings menu: only the pointer itself, at a place of that menu. */
void pointer_draw_plain(SDL_Renderer *renderer, SDL_FRect area, float view, float x, float y, bool over);

#endif
