#ifndef EVA2_DESKTOP_SYMBOLS_H
#define EVA2_DESKTOP_SYMBOLS_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* Lines that make a letter or a digit: x and y of each point, 0 to 4 and 0 to 6. A space lifts the pen. */
const char *symbols_lines(char c);

/* The buttons as the PS2 would have them: drawn in its own pixels, 21 on a side, and enlarged like its textures. */
typedef struct {
    SDL_Renderer *to;
    float x, y;                                 /* the middle, in the renderer's pixels */
    float across, down;                         /* a PS2 pixel there */
    float alpha, light;                         /* light: less under a fade to black */
    bool hard;                                  /* square pixels */
} SymbolPlace;
void symbols_button(const SymbolPlace *at, const char *mark, bool coloured);   /* a mark of prompts.h */
void symbols_arrow(const SymbolPlace *at, int way);     /* right, down, left, up */
void symbols_mouse(const SymbolPlace *at, bool right);
void symbols_key(const SymbolPlace *at, SDL_Scancode code);
void symbols_key_name(SDL_Scancode code, char name[4]); /* "Tab", "F10", and "LSh" for Left Shift */

#endif
