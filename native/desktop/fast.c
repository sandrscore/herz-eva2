/* The sign for fast-forward: the game's clock with other words. Everything in it has the clock's size and weight. */
#include "fast.h"
#include "ui.h"

typedef SDL_FPoint P;
/* The clock is drawn in the PS2's pixels, which are wider than high. */
static const float ACROSS = 640 / 512.0f, DOWN = 480 / 448.0f;
enum { WIDTH = 144, TOP = 62, FADE = 8, BEAT = 48 };    /* below the battle's bars and the map's keys. The last two in display periods */

/* The numerals are the clock's own (hd/clock.py), each in a cell 20 wide and 30 high. */
static const char *const digits[] = {
    [2] = "M7.8 12.9 C8.5 4.6 17.1 5.8 17.1 12 C17.1 17.7 8.3 21.8 7.9 27 H18",
    [3] = "M7.9 11.2 C9.5 4.5 16.9 6.8 16.9 11.8 C16.9 14.7 15.3 16.2 12.1 16.2 C20.1 16.2 18.4 27.2 12.6 27.2 C10.2 27.2 8.6 25.6 7.9 22.3",
    [4] = "M18.4 21.6 H6.6 V20 L13.9 7.1 V28",
};
static const char times_sign[] = "M0 0 L6 7 M6 0 L0 7";
/* SPEED, as large as TIME: 27 wide and 13 high */
static const char speed_word[] =
    "M4.3 3.6 C4.3 0 .9 0 .9 3.5 C.9 6.8 4.4 6.2 4.4 9.5 C4.4 13 .8 13 .8 9.3 "
    "M6.5 13 V.9 H8 C10.8 .9 10.8 7.3 8 7.3 H6.5 "
    "M15.6 .9 H12 V12.1 H15.7 M12 6.3 H15.3 "
    "M21 .9 H17.4 V12.1 H21.1 M17.4 6.3 H20.7 "
    "M22.8 .9 H23.8 C26.9 .9 26.9 12.1 23.8 12.1 H22.8 Z";

/* Draws lines given like an SVG path: M, L, H, V, C and Z, with places from the start. They start at x, y in the clock's pixels.
 * upwards: they are read from below. */
static void trace(const char *path, float x, float y, bool upwards, float width, SDL_FColor c)
{
    enum { MOST = 64, STEPS = 10 };
    P line[MOST], at = {0, 0};
    int n = 0;
    for (;;) {
        while (*path == ' ')
            path++;
        const char what = *path;
        if ((what == 'M' || !what) && n) {
            ui_stroke(line, n, false, width, c);
            n = 0;
        }
        if (!what)
            return;
        path++;
        if (what == 'Z') {
            ui_stroke(line, n, true, width, c);
            n = 0;
            continue;
        }
        float v[6];
        const int count = what == 'C' ? 6 : what == 'H' || what == 'V' ? 1 : 2;
        for (int i = 0; i < count; i++) {
            char *end;
            v[i] = SDL_strtod(path, &end), path = end;
        }
        const P from = at;
        at = what == 'H' ? (P){v[0], from.y} : what == 'V' ? (P){from.x, v[0]} : (P){v[count - 2], v[count - 1]};
        for (int i = what == 'C' ? 1 : STEPS; i <= STEPS && n < MOST; i++) {
            const float t = i / (float)STEPS, s = 1 - t;
            P p = at;
            if (i < STEPS)
                p = (P){s * s * s * from.x + 3 * s * s * t * v[0] + 3 * s * t * t * v[2] + t * t * t * at.x,
                        s * s * s * from.y + 3 * s * s * t * v[1] + 3 * s * t * t * v[3] + t * t * t * at.y};
            if (upwards)
                p = (P){p.y, -p.x};
            line[n++] = (P){(x + p.x) * ACROSS, (y + p.y) * DOWN};
        }
    }
}

void fast_draw(float view, int times)
{
    static float in;
    static int shown;
    static Uint64 drawn_at;
    const Uint64 now = ui_ticks();
    const float step = SDL_min(now - drawn_at, 50) * 0.06f / FADE;
    drawn_at = now;
    in = SDL_clamp(times ? in + step : in - step, 0, 1);
    if (times)
        shown = times;
    if (in <= 0)
        return;
    const float x = (view - WIDTH) / 2, left = x / ACROSS, top = TOP / DOWN, middle = TOP + 16.5f * DOWN;
    ui_fade(in);
    ui_window((SDL_FRect){x + 1, TOP + 1, WIDTH - 2, 33 * DOWN - 2});
    ui_text(UI_SIGN, 28.5f, x + 6.5f, middle + 10.6f, 0, ui_yellow, "倍速");
    trace(speed_word, left + 47.5f, top + 30, true, 2.1f, ui_yellow);
    for (int i = 0; i < 2; i++) {               /* a light runs along the arrows */
        const float a = x + 82 + i * 12, beat = SDL_fmodf(now * 0.06f / BEAT - i * 0.25f + 1, 1);
        const P arrow[] = {{a, middle - 7.5f}, {a + 10.5f, middle}, {a, middle + 7.5f}};
        const SDL_FColor c = ui_mixed(ui_yellow, (SDL_FColor){0, 0, 0, 1}, 0.6f * beat);
        ui_fill(arrow, 3, c);
        ui_stroke(arrow, 3, true, 1, c);        /* for soft edges */
    }
    trace(times_sign, left + 86.7f, top + 20, false, 2, ui_yellow);
    trace(digits[shown], left + 90.5f, top - 0.5f, false, 2.3f, ui_yellow);
    ui_plain();
}
