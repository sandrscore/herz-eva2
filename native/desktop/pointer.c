/* The mouse in the game's menus: what can be clicked, and the pointer. The menus highlight what is
 * under it themselves. Only the four choices have no highlight in the game and get one here, drawn
 * over the finished picture in the full resolution of the window. */
#include "pointer.h"
#include "input.h"
#include "desktop_pointer.h"
#include "options.h"
#include "platform.h"
#include "prompts.h"
#include "symbols.h"
#include <math.h>
#include <string.h>

enum { HOTS = 64, ARROWS = 4, KEYS = 16, RATE = 60 };
typedef struct { int kind, press; float x, y, w, h; } Hot;
typedef struct { int way; float x, y; int alpha; } Arrow;
typedef struct { int symbol; float x, y, light; } Key;  /* circle, cross, square, triangle from 1 */
typedef struct { Hot hot[HOTS]; Arrow arrow[ARROWS]; Key key[KEYS]; int hots, arrows, keys; bool on_item; } Said;

static Said said;                       /* since the last frame began */
static Key key_shown[2][KEYS];          /* what the game draws reaches the picture two frames later */
static int keys_shown[2];
static Arrow arrow_shown[2][ARROWS];
static int arrows_shown[2], quiet;
static float mouse_x, mouse_y, rest_x, rest_y;
static float at_x, at_y;                /* where it was when this frame began */
static bool awake, inside, clicked, loose;
static float turned;
static int lines, wheel_wanted;
static unsigned frames, moved_at;

void pointer_reset(void)
{
    memset(&said, 0, sizeof(said));
    awake = inside = clicked = false;
    turned = 0, lines = wheel_wanted = 0, frames = moved_at = 0;
}

/* A key or a controller hides the pointer, and so does leaving it alone. Only moving it brings it
 * back, and a nudge of the table is not enough. */
void pointer_move(float x, float y)
{
    if (!awake && inside && hypotf(x - rest_x, y - rest_y) < 4)
        return;
    if (!inside)
        rest_x = x, rest_y = y;
    else
        awake = true;
    inside = true;
    mouse_x = x, mouse_y = y, moved_at = frames;
}

void pointer_leave(void) { inside = awake = false; }
void pointer_sleep(void) { awake = false, rest_x = mouse_x, rest_y = mouse_y; }
void pointer_keep(Keep *k)
{
    KEEP(k, said), KEEP(k, key_shown), KEEP(k, keys_shown), KEEP(k, arrow_shown), KEEP(k, arrows_shown), KEEP(k, quiet);
}

bool pointer_awake(void) { return awake; }
bool pointer_on_item(void) { return said.on_item; }
void pointer_wheel(float down) { turned += down; }

static bool over(const Hot *h, float x, float y)
{
    return x >= h->x && y >= h->y && x < h->x + h->w && y < h->y + h->h;
}

static bool on_map(const Hot *h) { return h->kind == HOT_MAP || h->kind == HOT_FLOOR; }

/* A little beside a thing counts too, if there is nothing else. */
static bool beside(const Hot *h, float x, float y)
{
    Hot more = {h->kind, h->press, h->x - 8, h->y - 6, h->w + 16, h->h + 12};
    return h->kind != HOT_NONE && over(&more, x, y);
}

/* The one registered last is on top. */
static const Hot *find(float x, float y)
{
    for (int i = said.hots; i-- > 0;)
        if (said.hot[i].kind != HOT_NONE && over(&said.hot[i], x, y))
            return &said.hot[i];
    for (int i = said.hots; i-- > 0;)
        if (beside(&said.hot[i], x, y))
            return &said.hot[i];
    return NULL;
}

PointerFrame pointer_frame(bool click)
{
    PointerFrame f = {0};
    bool list = false, wanted = false;
    const Hot *h = click && awake ? find(mouse_x, mouse_y) : NULL;
    int whole = (int)turned;
    at_x = mouse_x, at_y = mouse_y;
    loose = true;
    for (int i = 0; i < said.hots; i++) {
        const Hot *hot = &said.hot[i];
        if (click && !awake && hot->kind == HOT_NEXT)       /* a text goes on without the pointer */
            h = hot;
        wanted |= hot->kind != HOT_NONE && hot->kind != HOT_NEXT;
        f.items |= hot->kind == HOT_ITEM;
        f.menu |= !on_map(hot);
        f.map |= hot->kind == HOT_MAP;
        list |= !on_map(hot) && hot->kind != HOT_NEXT;
        loose &= hot->kind == HOT_NONE || !over(hot, at_x, at_y);
    }
    f.hit = h != NULL, f.press = h ? h->press : 0;
    clicked = h && !h->press;
    if (awake && !wanted && frames - moved_at >= 3 * RATE)
        pointer_sleep();
    lines = 0;
    if (wheel_wanted > 0)
        wheel_wanted--, lines = whole, turned -= whole;
    else if (!list || f.items)                  /* the pointer chooses there */
        turned = 0;
    else if (whole && frames % 2)               /* a button has to be let go in between */
        f.wheel = whole > 0 ? 1 : -1, turned -= f.wheel;
    frames++;
    memcpy(key_shown[0], key_shown[1], sizeof(key_shown[0]));
    memcpy(key_shown[1], said.key, sizeof(key_shown[1]));
    keys_shown[0] = keys_shown[1], keys_shown[1] = said.keys;
    memcpy(arrow_shown[0], arrow_shown[1], sizeof(arrow_shown[0]));
    arrows_shown[0] = arrows_shown[1];
    quiet = said.arrows ? 0 : quiet + 1;
    if (said.arrows || quiet > 12) {        /* the game sleeps for 8 frames while the choices close */
        memcpy(arrow_shown[1], said.arrow, sizeof(arrow_shown[1]));
        arrows_shown[1] = said.arrows;
    }
    said.hots = said.arrows = said.keys = 0, said.on_item = false;
    return f;
}

CROSS int desktop_hot(int kind, int press, int x, int y, int w, int h)
{
    Hot hot = {kind, press, x, y, w, h};
    if (said.hots < HOTS)
        said.hot[said.hots++] = hot;
    if (!awake || !(over(&hot, at_x, at_y) || (loose && beside(&hot, at_x, at_y))))
        return 0;
    said.on_item |= kind == HOT_ITEM;
    return clicked ? 2 : 1;
}

CROSS int desktop_wheel(void)
{
    int n = lines;
    wheel_wanted = 2, lines = 0;
    return n;
}

CROSS void desktop_arrow(int way, int x, int y, int alpha)
{
    if (said.arrows < ARROWS)
        said.arrow[said.arrows++] = (Arrow){way, x, y, alpha};
}

CROSS void desktop_key(int symbol, int x, int y, int bright)
{
    if (said.keys < KEYS)
        said.key[said.keys++] = (Key){symbol, x + 10.5f, y + 10.5f, bright / 128.0f};
}

CROSS int desktop_pointer(int *x, int *y)
{
    *x = (int)floorf(at_x), *y = (int)floorf(at_y);
    return awake;
}

/* Drawing. Shapes are in units of a picture 480 high, which are square, and have soft edges one
 * pixel wide. */
typedef struct { float x, y; } P;
typedef struct { float r, g, b, a; } Color;
static const Color AMBER = {1, 0.82f, 0.13f, 1}, FIELD = {1, 0.56f, 0.12f, 1}, DARK = {0.05f, 0.05f, 0.07f, 1};
static SDL_Renderer *to;
static float left, top, across, down;           /* the picture's corner, and pixels in a unit */
static float shown;                             /* seconds since the mark appeared */
static bool sharp, low;                         /* pointer_draw's */

static float light = 1;                 /* less under a fade to black */
static Color faded(Color c, float a) { return (Color){c.r * light, c.g * light, c.b * light, c.a * SDL_clamp(a, 0, 1)}; }
static P pixel(P p) { return (P){left + p.x * across, top + p.y * down}; }
static float ease(float t) { t = SDL_clamp(t, 0, 1); return 1 - (1 - t) * (1 - t) * (1 - t); }
static float part(float t) { return t - floorf(t); }

static SDL_Vertex vertex(P p, Color c, float a) { return (SDL_Vertex){{p.x, p.y}, {c.r, c.g, c.b, c.a * a}, {0, 0}}; }

/* A line through the points. */
static void stroke(const P *points, int n, bool closed, float width, Color c)
{
    enum { MOST = 72 };
    SDL_Vertex v[(MOST + 1) * 4];
    int index[MOST * 18], count = 0;
    P p[MOST];
    float half = SDL_max(width * down, 1) / 2;
    n = SDL_min(n, MOST);
    for (int i = 0; i < n; i++)
        p[i] = pixel(points[i]);
    for (int i = 0; i < n; i++) {
        P a = p[closed ? (i + n - 1) % n : SDL_max(i - 1, 0)], b = p[closed ? (i + 1) % n : SDL_min(i + 1, n - 1)];
        P in = {p[i].x - a.x, p[i].y - a.y}, out = {b.x - p[i].x, b.y - p[i].y};
        float li = hypotf(in.x, in.y), lo = hypotf(out.x, out.y);
        if (li < 0.001f)
            in = out, li = lo;
        if (lo < 0.001f)
            out = in, lo = li;
        li = SDL_max(li, 0.001f), lo = SDL_max(lo, 0.001f);
        P na = {-in.y / li, in.x / li}, nb = {-out.y / lo, out.x / lo}, m = {na.x + nb.x, na.y + nb.y};
        float dot = m.x * m.x + m.y * m.y, by = 2 / SDL_max(dot, 0.5f);      /* sharp corners are cut short */
        static const float side[4] = {-1, -1, 1, 1}, soft[4] = {0.5f, -0.5f, -0.5f, 0.5f};
        for (int k = 0; k < 4; k++) {
            float d = side[k] * (half + soft[k]) * by;
            v[i * 4 + k] = vertex((P){p[i].x + m.x * d, p[i].y + m.y * d}, c, k == 1 || k == 2);
        }
    }
    for (int i = 0; i < (closed ? n : n - 1); i++)
        for (int k = 0; k < 3; k++) {
            int a = i * 4 + k, b = (i + 1) % n * 4 + k, q[6] = {a, a + 1, b, a + 1, b + 1, b};
            for (int j = 0; j < 6; j++)
                index[count++] = q[j];
        }
    SDL_RenderGeometry(to, NULL, v, n * 4, index, count);
}

static void line(float x0, float y0, float x1, float y1, float width, Color c)
{
    stroke((P[]){{x0, y0}, {x1, y1}}, 2, false, width, c);
}

/* The first point sees all the others. */
static void fill(const P *points, int n, Color c)
{
    SDL_Vertex v[40];
    int index[120], count = 0;
    for (int i = 0; i < n; i++)
        v[i] = vertex(pixel(points[i]), c, 1);
    for (int i = 1; i + 1 < n; i++)
        index[count++] = 0, index[count++] = i, index[count++] = i + 1;
    SDL_RenderGeometry(to, NULL, v, n, index, count);
}

static void chevron(float x, float y, float size, int way, float width, Color c)
{
    static const P shape[4][3] = {{{-0.5f, -1}, {0.5f, 0}, {-0.5f, 1}}, {{-1, -0.5f}, {0, 0.5f}, {1, -0.5f}},
                                  {{0.5f, -1}, {-0.5f, 0}, {0.5f, 1}}, {{-1, 0.5f}, {0, -0.5f}, {1, 0.5f}}};
    P p[3];
    for (int i = 0; i < 3; i++)
        p[i] = (P){x + shape[way][i].x * size, y + shape[way][i].y * size};
    stroke(p, 3, false, width, c);
}

/* A box with cut corners, like the rings of an A.T. Field */
static void octagon(float x, float y, float w, float h, float cut, float width, Color c)
{
    stroke((P[]){{x + cut, y}, {x + w - cut, y}, {x + w, y + cut}, {x + w, y + h - cut},
                 {x + w - cut, y + h}, {x + cut, y + h}, {x, y + h - cut}, {x, y + cut}}, 8, true, width, c);
}

/* The choice under the pointer: an A.T. Field spreads. */
static void field(SDL_FRect r)
{
    float in = ease(shown / 0.18f);
    for (int i = 0; i < 3; i++) {
        float p = part(shown * 0.7f + i / 3.0f), d = 3 + 22 * p;
        octagon(r.x - d, r.y - d, r.w + 2 * d, r.h + 2 * d, 10 + d * 0.6f, 1 + 1.4f * (1 - p), faded(FIELD, in * 0.8f * (1 - p) * SDL_min(p * 6, 1)));
    }
    octagon(r.x - 3, r.y - 3, r.w + 6, r.h + 6, 9, 1.8f, faded(FIELD, in * 0.9f));
}

static void pointer_shape(float x, float y)
{
    const P shape[4] = {{x + 5.6f, y + 12.2f}, {x + 3, y + 18}, {x, y}, {x + 13.2f, y + 12.6f}};
    fill(shape, 4, faded(DARK, 0.92f));
    stroke(shape, 4, true, 2.6f, faded(DARK, 0.75f));
    stroke(shape, 4, true, 1.3f, AMBER);
}

static void lines_of(const char *s, float x, float y, float size, Color c)
{
    P last = {0, 0};
    bool pen = false;
    for (; *s; s++) {
        if (*s == ' ') {
            pen = false;
            continue;
        }
        P p = {x + (*s - '0' - 2) * size, y + (s[1] - '0' - 3) * size};
        if (pen)
            line(last.x, last.y, p.x, p.y, 1.5f, c);
        last = p, pen = true, s++;
    }
}

/* The middle of a symbol, for those of symbols.c */
static SymbolPlace place(float x, float y, float alpha)
{
    P p = pixel((P){x, y});
    return (SymbolPlace){to, p.x, p.y, across * 1.25f, down * 480 / 448, alpha, light, low && options.sharp};
}

/* Half transparent, it still has to hide the symbol under it. */
static float plate(float alpha) { return SDL_min(2 * alpha, 1); }

/* The PS2's symbols stand on a disc of this colour, 21 of its pixels wide. The other ones cover it. */
static void disc(float x, float y, float alpha)
{
    const Color c = faded((Color){0.231f, 0.333f, 0.341f, 1}, plate(alpha));
    P p[32];
    for (int i = 0; i < 32; i++)
        p[i] = (P){x + cosf(i * SDL_PI_F / 16) * 13.2f, y + sinf(i * SDL_PI_F / 16) * 11.3f};
    fill(p, 32, c);
    stroke(p, 32, true, 1, c);
}

/* The letters on the four buttons, and the PS2's own symbols */
static bool large(char c, float x, float y, Color ink)
{
    const float w = 2.5f;
    P p[40];
    int n = 0;
    switch (c) {
    case 'A':
        stroke((P[]){{x - 4.9f, y + 6}, {x - 0.7f, y - 5.6f}, {x + 0.7f, y - 5.6f}, {x + 4.9f, y + 6}}, 4, false, w, ink);
        line(x - 3.2f, y + 2.4f, x + 3.2f, y + 2.4f, w - 0.3f, ink);
        break;
    case 'B':
        p[n++] = (P){x - 3.6f, y - 0.3f};
        for (int i = 0; i <= 8; i++)
            p[n++] = (P){x + 0.8f + sinf(i * SDL_PI_F / 8) * 3, y - 2.85f + cosf(i * SDL_PI_F / 8) * 2.55f};
        p[n++] = (P){x - 3.6f, y - 5.4f}, p[n++] = (P){x - 3.6f, y + 5.4f};
        for (int i = 0; i <= 8; i++)
            p[n++] = (P){x + 1 + sinf(i * SDL_PI_F / 8) * 3.4f, y + 2.55f + cosf(i * SDL_PI_F / 8) * 2.85f};
        p[n++] = (P){x - 3.6f, y - 0.3f};
        stroke(p, n, false, w, ink);
        break;
    case 'X':
        line(x - 4.4f, y - 6, x + 4.4f, y + 6, w, ink), line(x + 4.4f, y - 6, x - 4.4f, y + 6, w, ink);
        break;
    case 'Y':
        stroke((P[]){{x - 4.6f, y - 6}, {x, y + 0.3f}, {x + 4.6f, y - 6}}, 3, false, w, ink), line(x, y, x, y + 6, w, ink);
        break;
    case 'o':
        for (; n < 32; n++)
            p[n] = (P){x + cosf(n * SDL_PI_F / 16) * 8.2f, y + sinf(n * SDL_PI_F / 16) * 7};
        stroke(p, n, true, w, ink);
        break;
    case 'x':
        line(x - 6.6f, y - 5.6f, x + 6.6f, y + 5.6f, w, ink), line(x - 6.6f, y + 5.6f, x + 6.6f, y - 5.6f, w, ink);
        break;
    case 's':
        stroke((P[]){{x - 6.4f, y - 5.5f}, {x + 6.4f, y - 5.5f}, {x + 6.4f, y + 5.5f}, {x - 6.4f, y + 5.5f}}, 4, true, w, ink);
        break;
    case 't':
        stroke((P[]){{x, y - 7}, {x + 7.8f, y + 4.9f}, {x - 7.8f, y + 4.9f}}, 3, true, w, ink);
        break;
    default:
        return false;
    }
    return true;
}

static Color ink_of(int style, char c)
{
    static const struct { char c; Color ink; } xbox[] = {
        {'A', {0.45f, 0.86f, 0.32f, 1}}, {'B', {1, 0.38f, 0.33f, 1}}, {'X', {0.4f, 0.71f, 1, 1}}, {'Y', {1, 0.83f, 0.2f, 1}}};
    static const struct { char c; Color ink; } playstation[] = {
        {'o', {0.969f, 0.4f, 0.384f, 1}}, {'x', {0.584f, 0.655f, 0.922f, 1}}, {'s', {0.925f, 0.604f, 0.933f, 1}}, {'t', {0.596f, 0.941f, 0.718f, 1}}};
    for (int i = 0; i < 4; i++) {
        if (style == PROMPTS_XBOX && xbox[i].c == c)
            return xbox[i].ink;
        if (style == PROMPTS_PLAYSTATION && playstation[i].c == c)
            return playstation[i].ink;
    }
    return (Color){0.96f, 0.96f, 0.94f, 1};
}

static void small(const char *s, float x, float y, Color ink)
{
    int n = SDL_min(strlen(s), 3);
    float size = n < 2 ? 1.75f : n == 2 ? 1.45f : 1.1f, step = size * 5.6f;
    for (int i = 0; i < n; i++)
        lines_of(symbols_lines(s[i]), x + (i - (n - 1) / 2.0f) * step, y, size, ink);
}

/* An input of a controller, in place of `was`, the PS2's own symbol. */
static void button(int input, char was, float x, float y, float alpha)
{
    static const char ways[] = ">v<^";
    const char *mark = prompts_mark(input), *way = *mark ? strchr(ways, *mark) : NULL;
    const Color ink = faded(ink_of(prompts_pad_style(), *mark), alpha);
    if (*mark == was)
        return;
    if (!sharp) {
        SymbolPlace at = place(x, y, alpha);
        symbols_button(&at, mark, prompts_pad_style() == PROMPTS_XBOX);
        return;
    }
    disc(x, y, alpha);
    if (!mark[1] && large(*mark, x, y, ink))
        return;
    if (*mark == '=')
        for (int i = -1; i <= 1; i++)
            line(x - 5.5f, y + i * 4, x + 5.5f, y + i * 4, 2, ink);
    else if (*mark == '+' || *mark == '-') {
        line(x - 5.5f, y, x + 5.5f, y, 2.4f, ink);
        if (*mark == '+')
            line(x, y - 5.5f, x, y + 5.5f, 2.4f, ink);
    } else if (way)
        chevron(x, y, 5, way - ways, 2.2f, ink);
    else
        small(mark, x, y, ink);
}

static void mouse(bool right, float x, float y, float alpha)
{
    const P body[8] = {{x - 4, y - 9}, {x + 4, y - 9}, {x + 7, y - 5}, {x + 7, y + 5}, {x + 4, y + 9}, {x - 4, y + 9}, {x - 7, y + 5}, {x - 7, y - 5}};
    const Color ink = faded((Color){1, 0.93f, 0.72f, 1}, alpha);
    float s = right ? 1 : -1;
    if (!sharp) {
        SymbolPlace at = place(x, y, alpha);
        symbols_mouse(&at, right);
        return;
    }
    disc(x, y, alpha);
    fill(body, 8, faded((Color){0.13f, 0.12f, 0.1f, 1}, plate(alpha)));
    fill((P[]){{x, y - 9}, {x + s * 4, y - 9}, {x + s * 7, y - 5}, {x + s * 7, y - 1}, {x, y - 1}}, 5, faded(AMBER, alpha));
    stroke(body, 8, true, 1.3f, ink);
    line(x - 7, y - 1, x + 7, y - 1, 1.2f, ink);
    line(x, y - 9, x, y - 1, 1.2f, ink);
}

static void cap(SDL_Scancode code, float x, float y, float alpha)
{
    const Color ink = faded((Color){1, 0.93f, 0.72f, 1}, alpha);
    const float w = 13.6f, h = 11.8f, c = 3;
    char name[4] = "";
    if (!sharp) {
        SymbolPlace at = place(x, y, alpha);
        symbols_key(&at, code);
        return;
    }
    fill((P[]){{x - w + c, y - h}, {x + w - c, y - h}, {x + w, y - h + c}, {x + w, y + h - c},
               {x + w - c, y + h}, {x - w + c, y + h}, {x - w, y + h - c}, {x - w, y - h + c}}, 8, faded((Color){0.13f, 0.12f, 0.1f, 1}, plate(alpha)));
    octagon(x - w + 0.7f, y - h + 0.7f, 2 * w - 1.4f, 2 * h - 1.4f, c, 1.3f, ink);
    if (code == SDL_SCANCODE_SPACE)
        stroke((P[]){{x - 7, y}, {x - 7, y + 3.5f}, {x + 7, y + 3.5f}, {x + 7, y}}, 4, false, 1.8f, ink);
    else if (code >= SDL_SCANCODE_RIGHT && code <= SDL_SCANCODE_UP)
        chevron(x, y, 5, (int[]){0, 2, 1, 3}[code - SDL_SCANCODE_RIGHT], 1.8f, ink);
    else if (code == SDL_SCANCODE_RETURN || code == SDL_SCANCODE_KP_ENTER) {
        stroke((P[]){{x + 6, y - 4}, {x + 6, y + 2}, {x - 5, y + 2}}, 3, false, 1.6f, ink);
        chevron(x - 5, y + 2, 3, 2, 1.6f, ink);
    } else {                                    /* "Tab", "F10", and "LSh" for Left Shift */
        symbols_key_name(code, name);
        small(name, x, y, ink);
    }
}

/* The symbol of a button in a line of text. The left mouse button does not open the choices in a room or
 * a battle, and the text may be about that, so there it is the key. */
static void key(const Key *k, float view)
{
    static const int does[5] = {0, DO_CONFIRM, DO_BACK, DO_NEXT, DO_MAP};
    static const int press[5] = {0, PRESS_CIRCLE, PRESS_CROSS, PRESS_SQUARE, PRESS_TRIANGLE};
    float x = view / 2 + (k->x - 256) * 1.25f, y = k->y * 480 / 448;
    int swapped = options.cross_confirms && k->symbol <= 2 ? 3 - k->symbol : k->symbol;
    light = k->light;
    if (prompts_style() != PROMPTS_KEYS)
        button(options.pad[press[swapped]], " oxst"[k->symbol], x, y, 1);
    else if (desktop_using() == USING_MOUSE && k->symbol <= 2 && !(does[k->symbol] == DO_CONFIRM && desktop_input_walks()))
        mouse(k->symbol == 2, x, y, 1);
    else
        cap(options.key[does[k->symbol]], x, y, 1);
    light = 1;
}

/* The symbol on the plate of a choice. With the keyboard it is the way to press. */
static void arrow(const Arrow *a, float view)
{
    static const int press[4] = {PRESS_CIRCLE, PRESS_CROSS, PRESS_SQUARE, PRESS_TRIANGLE};
    float x = view / 2 + (a->x - 256.7f) * 1.25f, y = a->y * 480 / 448, alpha = a->alpha / 128.0f;
    if (low && !sharp)                          /* where the plates are then, rounded to whole pixels */
        x += 0.7f * 1.25f, y += 0.55f * 480 / 448;
    if (prompts_style() != PROMPTS_KEYS) {
        button(options.pad[press[a->way]], "oxst"[a->way], x, y, alpha);
        return;
    }
    if (!sharp) {
        SymbolPlace at = place(x, y, alpha);
        symbols_arrow(&at, a->way);
        return;
    }
    float dx = a->way == 0 ? 1 : a->way == 2 ? -1 : 0, dy = a->way == 1 ? 1 : a->way == 3 ? -1 : 0;
    Color c = faded((Color){1, 0.93f, 0.72f, 1}, alpha);
    disc(x, y, alpha);
    line(x - dx * 6, y - dy * 6, x + dx * 5, y + dy * 5, 2, c);
    chevron(x + dx * 3.5f, y + dy * 3.5f, 4.6f, a->way, 2, c);
}

static void begin(SDL_Renderer *renderer, SDL_FRect area, float view)
{
    to = renderer, left = area.x, top = area.y, across = area.w / view, down = area.h / 480;
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
}

void pointer_draw(SDL_Renderer *renderer, SDL_FRect area, float view, bool hd, bool low_picture)
{
    static float was_x, was_y;
    static unsigned since;
    const Hot *h = awake ? find(mouse_x, mouse_y) : NULL;
    begin(renderer, area, view);
    sharp = hd, low = low_picture;
    for (int i = 0; i < arrows_shown[0]; i++)
        arrow(&arrow_shown[0][i], view);
    for (int i = 0; i < keys_shown[0]; i++)
        key(&key_shown[0][i], view);
    if (!h || h->kind != HOT_BUBBLE)
        was_x = was_y = -1000;
    else {
        if (h->x != was_x || h->y != was_y)
            since = frames;
        was_x = h->x, was_y = h->y;
        shown = (frames - since) / (float)RATE;
        field((SDL_FRect){view / 2 + (h->x - 256) * 1.25f, h->y * 480 / 448, h->w * 1.25f, h->h * 480 / 448});
    }
    if (awake && !(h && h->kind == HOT_MAP))     /* there the game's cursor is the pointer */
        pointer_shape(view / 2 + (mouse_x - 256) * 1.25f, mouse_y * 480 / 448);
}

void pointer_draw_plain(SDL_Renderer *renderer, SDL_FRect area, float view, float x, float y)
{
    begin(renderer, area, view);
    pointer_shape(x, y);
}
