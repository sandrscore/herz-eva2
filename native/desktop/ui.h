#ifndef EVA2_DESKTOP_UI_H
#define EVA2_DESKTOP_UI_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* Drawing over the finished picture, as sharp as the window: soft lines and shapes, and what the game's own menus are
 * made of. Places are in units of a picture 480 high and `view` wide. `area` is where that is, in pixels. `low`: draw in the
 * PS2's own resolution and enlarge it, to go with a picture that has it. */
void ui_begin(SDL_Renderer *renderer, SDL_FRect area, float view, bool low);
void ui_end(void);                              /* only needed with `low` */
void ui_close(void);                            /* before its renderer goes away */
extern float ui_across, ui_down;                /* pixels in a unit */
SDL_FPoint ui_pixel(SDL_FPoint p);
/* The time in milliseconds, for what moves and repeats. Tests set their own. */
extern Uint64 ui_clock;
Uint64 ui_ticks(void);

void ui_stroke(const SDL_FPoint *points, int n, bool closed, float width, SDL_FColor c);
void ui_fill(const SDL_FPoint *points, int n, SDL_FColor c);   /* the first point sees all the others */
/* Between the lines through (x, high) and (x, low), with a color at each x */
void ui_band(const float *x, const float *high, const float *low, const SDL_FColor *c, int n);

/* A text's letters come from ui_font.inc. y: the line they stand on. align: 0 starts at x, 1 ends there. Returns the width. */
typedef enum { UI_SERIF, UI_ITALIC, UI_MONO, UI_FONTS } UiFont;
float ui_text(UiFont font, float size, float x, float y, float align, SDL_FColor c, const char *text);
float ui_width(UiFont font, float size, const char *text);
bool ui_has(UiFont font, const char *text);     /* all letters, for tests. The slanted one has no Japanese. */

/* The game's menus. bright: 1 for what is chosen, less for the rest */
SDL_FColor ui_faded(SDL_FColor c, float alpha);
extern const SDL_FColor ui_cream, ui_yellow, ui_grey, ui_ink;
/* Gold from edge to edge, thick on one side of a notch at x and thin on the other. At the bottom it is turned around.
 * away: 0 in place, 1 out of sight. */
enum { UI_THICK = 37, UI_THIN = 20, UI_NOTCH = 20 };
void ui_gold(bool bottom, float view, float x, float away);
void ui_backdrop(float view, float seconds, float alpha);
void ui_window(SDL_FRect r, float alpha);               /* black with a yellow border */
void ui_plate(SDL_FRect r, float bright);
void ui_frame(SDL_FRect r, float seconds);              /* the green one around what is chosen */
void ui_red(SDL_FRect r, float alpha);                  /* the chosen line in a window */
float ui_ease(float t);                                 /* from 0 to 1, slower towards the end */

#endif
