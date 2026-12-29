#ifndef EVA2_DESKTOP_POINTER_H
#define EVA2_DESKTOP_POINTER_H
#include <SDL3/SDL.h>
#include <stdbool.h>
#include "keep.h"

/* The mouse in the game, and the pointer drawn for it. Places are in the PS2's pixels: 512x448,
 * and more on both sides in a wide picture. */
void pointer_reset(void);
void pointer_move(float x, float y);
void pointer_leave(void);                       /* it is outside the window */
void pointer_sleep(void);                       /* a key or a controller is */
bool pointer_awake(void);
void pointer_keep(Keep *k);
bool pointer_on_item(void);                     /* it is on something a menu highlights */
void pointer_wheel(float down);

/* The start of a frame. What the game said in the last one counts now. */
typedef struct {
    bool menu;                                  /* something can be clicked */
    bool map;                                   /* the battle map is open */
    bool items;                                 /* and the menu highlights what is chosen */
    bool hit;                                   /* the click was on it */
    unsigned press;                             /* the buttons that presses */
    int wheel;                                  /* -1 up, 1 down */
} PointerFrame;
PointerFrame pointer_frame(bool click);

/* Over the finished picture, which fills `area` and is `view` wide when it is 480 high. The symbols of buttons go with
 * its textures: sharp with the HD pack, or like the PS2's own. `low`: the picture has the PS2's own resolution. */
void pointer_draw(SDL_Renderer *renderer, SDL_FRect area, float view, bool hd, bool low);
/* Over the bar and the settings: only the pointer itself. */
void pointer_draw_plain(SDL_Renderer *renderer, SDL_FRect area, float view, float x, float y);

#endif
