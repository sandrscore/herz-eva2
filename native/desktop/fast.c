/* The icon for fast-forward: two arrows and a digit like those that count down an Eva's battery */
#include "fast.h"
#include "ui.h"

typedef SDL_FPoint P;
enum { FADE = 8, BEAT = 48 };           /* in display periods */
/* Above the game's own displays, and in line with their right end */
static const float RIGHT = 10, TOP = 5.75f, HIGH = 9.25f, ARROW = 7.25f, DIGIT = 6.25f, LINE = 1.7f, RIM = 1;

typedef struct { int n; P p[6]; } Line;
/* In halves of the height, joined, as the gaps between a display's segments would only blur at this size */
static const Line digits[][2] = {
    [2] = {{6, {{0, 0}, {1, 0}, {1, 1}, {0, 1}, {0, 2}, {1, 2}}}},
    [3] = {{2, {{0, 1}, {1, 1}}}, {4, {{0, 0}, {1, 0}, {1, 2}, {0, 2}}}},
    [4] = {{3, {{0, 0}, {0, 1}, {1, 1}}}, {2, {{1, 0}, {1, 2}}}},
};

/* more: how far the lines go on at both ends */
static void draw_digit(float x, int digit, float width, float more, SDL_FColor c)
{
    for (int i = 0; i < 2 && digits[digit][i].n; i++) {
        const int n = digits[digit][i].n;
        P p[6];
        for (int k = 0; k < n; k++)
            p[k] = (P){x + LINE / 2 + digits[digit][i].p[k].x * (DIGIT - LINE), TOP + LINE / 2 + digits[digit][i].p[k].y * (HIGH - LINE) / 2};
        for (int k = 0; k < 2; k++) {
            P *end = &p[k ? n - 1 : 0];
            const P next = p[k ? n - 2 : 1];
            const float dx = end->x - next.x, dy = end->y - next.y, by = (LINE / 2 + more) / (SDL_fabsf(dx) + SDL_fabsf(dy));
            end->x += dx * by, end->y += dy * by;
        }
        ui_stroke(p, n, false, width, c);
    }
}

void fast_draw(float view, int times)
{
    static float in;
    static int shown;
    static Uint64 drawn_at;
    static const SDL_FColor dim = {0.6f, 0.42f, 0.05f, 1}, shade = {0, 0, 0, 0.8f};
    const Uint64 now = ui_ticks();
    const float step = SDL_min(now - drawn_at, 50) * 0.06f / FADE;
    drawn_at = now;
    in = SDL_clamp(times ? in + step : in - step, 0, 1);
    if (times)
        shown = times;
    if (in <= 0)
        return;
    const float digit = view - RIGHT - DIGIT, first = digit - 2.5f - 2 * ARROW;
    ui_fade(in);
    for (int front = 0; front < 2; front++) {           /* a dark rim first, to be seen on anything */
        for (int i = 0; i < 2; i++) {                   /* a light runs along the arrows */
            const float x = first + i * ARROW, beat = SDL_fmodf(now * 0.06f / BEAT - i * 0.25f + 1, 1);
            const P arrow[] = {{x + 0.5f, TOP + 1}, {x + ARROW - 0.8f, TOP + HIGH / 2}, {x + 0.5f, TOP + HIGH - 1}};      /* the line around it has pointed corners */
            const SDL_FColor c = front ? ui_mixed(ui_yellow, dim, beat) : shade;
            ui_fill(arrow, 3, c);
            ui_stroke(arrow, 3, true, front ? 1 : 1 + 2 * RIM, c);
        }
        draw_digit(digit, shown, front ? LINE : LINE + 2 * RIM, front ? 0 : RIM, front ? ui_yellow : shade);
    }
    ui_plain();
}
