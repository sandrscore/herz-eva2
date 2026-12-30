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
/* The corners' colors: above left, above right, below left, below right */
void ui_box(SDL_FRect r, SDL_FColor a, SDL_FColor b, SDL_FColor c, SDL_FColor d);
/* A picture, scaled down smoothly. It keeps what it has worked out for the size it is shown in. Only `from` is the caller's. */
typedef struct UiPicture { SDL_Surface *from; SDL_Texture *shown; struct UiPicture *next; } UiPicture;       /* from: RGBA32 */
void ui_picture(UiPicture *picture, SDL_FRect r);
/* Between the lines through (x, high) and (x, low), with a color at each x */
void ui_band(const float *x, const float *high, const float *low, const SDL_FColor *c, int n);

/* A text's letters come from ui_font.inc. y: the line they stand on. align: 0 starts at x, 1 ends there. Returns the width. */
typedef enum { UI_SERIF, UI_ITALIC, UI_MONO, UI_TITLE, UI_FONTS } UiFont;       /* UI_TITLE: the serifs, slanted */
float ui_text(UiFont font, float size, float x, float y, float align, SDL_FColor c, const char *text);
void ui_glow(UiFont font, float size, float blur, float x, float y, float align, SDL_FColor c, const char *text);      /* only its light, spread by `blur` units */
float ui_width(UiFont font, float size, const char *text);
void ui_from_game(const char *text, char *out, size_t size);     /* the name of an action (Shift-JIS). Its lines become one */
bool ui_has(UiFont font, const char *text);     /* all letters, for tests. The slanted one has no Japanese. */

/* What is drawn from here on fades: all of it, or only what a wipe has not reached yet. t: 0 nothing is seen, 1 everything.
 * The game's bars come in like that, with a soft edge that moves across the picture, the lower one from the right. */
void ui_fade(float alpha);
void ui_wipe(float t, float view, bool from_right);
void ui_clip(float view, float high, float low);        /* nothing above and below these heights. 0 and 480 for all */
void ui_plain(void);                            /* neither of them any more */

/* The parts of the game's menus, as they look on its own screens. Its steps are display periods: ui_frames counts them. */
float ui_frames(Uint64 since);
SDL_FColor ui_faded(SDL_FColor c, float alpha);
SDL_FColor ui_mixed(SDL_FColor a, SDL_FColor b, float t);        /* t: how much of b */
extern const SDL_FColor ui_cream, ui_yellow, ui_grey, ui_ink, ui_white;
/* The bar at the top, or the one at the bottom, exactly where the game has them: gold from edge to edge, thick on one side of a
 * notch. The game's own differ a little in brightness. 1: as on its option screen. */
enum { UI_THICK = 38 };
void ui_gold(bool bottom, float view, float bright);
/* From black to slate. A band of light goes over a net of hexagons, which cannot be seen without it. in: 0 is
 * black, 1 all there. frames: since the light started; less than 0 for none yet. */
void ui_backdrop(float view, float in, float frames);
void ui_window(SDL_FRect r);                    /* black with a yellow border */
void ui_plate(SDL_FRect r);
void ui_label(float size, float x, float y, const char *text);     /* on a plate */
void ui_frame(SDL_FRect r);                     /* the green one around what is chosen */
void ui_red(SDL_FRect r);                       /* the chosen line in a window */
void ui_rule(float x, float y, float width);    /* values stand on it */
/* A window whose top line carries slanted tabs. bottom: 0 for the line alone. The line is open under the tab at `gap`. */
enum { UI_SLANT = 9 };
void ui_folder(SDL_FRect r, SDL_FRect gap, bool line_only);
void ui_tab(SDL_FRect r, float red);            /* red: how strongly it is marked as chosen */
typedef enum { UI_UP, UI_RIGHT, UI_DOWN, UI_LEFT } UiWay;
void ui_arrow(float x, float y, UiWay way);     /* there is more. x, y: its middle */
float ui_bob(void);                             /* how far the arrows of a list have moved out */
void ui_meter(SDL_FRect r, int marks, float part);      /* as for the A.T. Field */
float ui_ease(float t);                         /* from 0 to 1, slower towards the end */

#endif
