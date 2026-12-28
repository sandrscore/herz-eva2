/* The mouse in the game's menus: what can be clicked, and the marks that show it. The menus select
 * what is under the pointer themselves. Each kind of thing also gets a mark of its own here, drawn
 * over the finished picture in the full resolution of the window. */
#include "pointer.h"
#include "desktop_pointer.h"
#include "options.h"
#include "platform.h"
#include <math.h>
#include <string.h>

enum { HOTS = 64, ARROWS = 4, KEYS = 16, RATE = 60 };
typedef struct { int kind, press; float x, y, w, h; } Hot;
typedef struct { int way; float x, y; int alpha; } Arrow;
typedef struct { int button; float x, y, alpha; } Key;
typedef struct { Hot hot[HOTS]; Arrow arrow[ARROWS]; Key key[KEYS]; int hots, arrows, keys; } Said;

static Said said;                       /* since the last frame began */
static Key key_shown[KEYS];             /* the texts reach the picture a frame later */
static int keys_shown;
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

/* A key or a controller hides the pointer. A nudge of the table does not bring it back. */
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
void pointer_wake(void) { awake = inside = true, moved_at = frames; }
void pointer_sleep(void) { awake = false, rest_x = mouse_x, rest_y = mouse_y; }
bool pointer_awake(void) { return awake; }
void pointer_wheel(float down) { turned += down; }

static bool over(const Hot *h, float x, float y)
{
    return x >= h->x && y >= h->y && x < h->x + h->w && y < h->y + h->h;
}

static bool on_map(const Hot *h) { return h->kind == HOT_MAP || h->kind == HOT_UNIT; }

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
    bool list = false;
    const Hot *h = click ? find(mouse_x, mouse_y) : NULL;
    int whole = (int)turned;
    f.hit = h != NULL, f.press = h ? h->press : 0;
    clicked = h && !h->press;
    at_x = mouse_x, at_y = mouse_y;
    loose = true;
    for (int i = 0; i < said.hots; i++) {
        const Hot *hot = &said.hot[i];
        f.menu |= !on_map(hot);
        list |= !on_map(hot) && hot->kind != HOT_NEXT;
        loose &= hot->kind == HOT_NONE || !over(hot, at_x, at_y);
    }
    lines = 0;
    if (wheel_wanted > 0)
        wheel_wanted--, lines = whole, turned -= whole;
    else if (!list)
        turned = 0;
    else if (whole && frames % 2)               /* a button has to be let go in between */
        f.wheel = whole > 0 ? 1 : -1, turned -= f.wheel;
    frames++;
    memcpy(key_shown, said.key, sizeof(key_shown));
    keys_shown = said.keys;
    said.hots = said.arrows = said.keys = 0;
    return f;
}

CROSS int desktop_hot(int kind, int press, int x, int y, int w, int h)
{
    Hot hot = {kind, press, x, y, w, h};
    if (said.hots < HOTS)
        said.hot[said.hots++] = hot;
    return awake && (over(&hot, at_x, at_y) || (loose && beside(&hot, at_x, at_y))) ? clicked ? 2 : 1 : 0;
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

CROSS void desktop_key(int button, int x, int y, int size, int alpha)
{
    if (said.keys < KEYS && desktop_using() != USING_PAD)
        said.key[said.keys++] = (Key){button, x + size / 2.0f, y + size / 2.0f, alpha / 128.0f};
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

static Color faded(Color c, float a) { return c.a *= SDL_clamp(a, 0, 1), c; }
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

/* Light from x0 to x1, strongest in the middle. */
static void glow(float x0, float x1, float y0, float y1, Color c)
{
    float xs[3] = {x0, (x0 + x1) / 2, x1};
    SDL_Vertex v[6];
    for (int i = 0; i < 6; i++)
        v[i] = vertex(pixel((P){xs[i / 2], i % 2 ? y1 : y0}), c, i / 2 == 1);
    SDL_RenderGeometry(to, NULL, v, 6, (int[]){0, 1, 2, 1, 3, 2, 2, 3, 4, 3, 5, 4}, 12);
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

static void corners(float x, float y, float w, float h, float arm, float width, Color c)
{
    for (int i = 0; i < 4; i++) {
        float cx = i & 1 ? x + w : x, cy = i & 2 ? y + h : y, dx = i & 1 ? -arm : arm, dy = i & 2 ? -arm : arm;
        stroke((P[]){{cx + dx, cy}, {cx, cy}, {cx, cy + dy}}, 3, false, width, c);
    }
}

static void arc(float x, float y, float r, float from, float to_, float width, Color c)
{
    P p[25];
    for (int i = 0; i < 25; i++) {
        float a = from + (to_ - from) * i / 24;
        p[i] = (P){x + cosf(a) * r, y + sinf(a) * r};
    }
    stroke(p, 25, false, width, c);
}

/* A box with cut corners, like the rings of an A.T. Field */
static void octagon(float x, float y, float w, float h, float cut, float width, Color c)
{
    stroke((P[]){{x + cut, y}, {x + w - cut, y}, {x + w, y + cut}, {x + w, y + h - cut},
                 {x + w - cut, y + h}, {x + cut, y + h}, {x, y + h - cut}, {x, y + cut}}, 8, true, width, c);
}

static void hexagon(float x, float y, float r, float width, Color c, float inside_)
{
    P p[6];
    for (int i = 0; i < 6; i++)
        p[i] = (P){x + cosf(i * SDL_PI_F / 3) * r, y + sinf(i * SDL_PI_F / 3) * r};
    if (inside_ > 0)
        fill(p, 6, faded(c, inside_));
    stroke(p, 6, true, width, c);
}

static void mark(int kind, SDL_FRect r)
{
    float t = shown, in = ease(t / 0.18f), beat = 0.5f + 0.5f * sinf(t * 5), end = r.x + r.w, foot = r.y + r.h, middle = r.y + r.h / 2;
    switch (kind) {
    case HOT_ROW: {                             /* arrow heads, and a light along the line */
        float x = r.x - 14 + 6 * in, sweep = part(t / 1.8f) * 1.6f;
        chevron(x, middle, 4, 0, 1.6f, faded(AMBER, in));
        chevron(x - 5, middle, 4, 0, 1.6f, faded(AMBER, in * (0.25f + 0.5f * beat)));
        if (sweep < 1) {
            float at = r.x + r.w * sweep;
            glow(SDL_max(at - 30, r.x), SDL_min(at + 30, end), r.y, foot, faded(AMBER, 0.35f * in));
        }
        break;
    }
    case HOT_ANSWER: {                          /* corners that close around the word */
        float d = 9 - 7 * in;
        corners(r.x - d, r.y - d, r.w + 2 * d, r.h + 2 * d, 5, 1.5f, faded(AMBER, in * (0.7f + 0.3f * beat)));
        break;
    }
    case HOT_BUBBLE:                            /* an A.T. Field spreads */
        for (int i = 0; i < 3; i++) {
            float p = part(t * 0.7f + i / 3.0f), d = 3 + 22 * p;
            octagon(r.x - d, r.y - d, r.w + 2 * d, r.h + 2 * d, 10 + d * 0.6f, 1 + 1.4f * (1 - p), faded(FIELD, in * 0.8f * (1 - p) * SDL_min(p * 6, 1)));
        }
        octagon(r.x - 3, r.y - 3, r.w + 6, r.h + 6, 9, 1.8f, faded(FIELD, in * 0.9f));
        break;
    case HOT_TITLE: {                           /* a line is drawn under it */
        float x = r.x + r.w * ease(t / 0.35f);
        line(r.x, foot + 3, x, foot + 3, 1.6f, faded(AMBER, 0.9f));
        line(r.x, foot + 6.5f, r.x + (x - r.x) * 0.35f, foot + 6.5f, 1.2f, faded(FIELD, 0.8f));
        glow(x - 26, x + 10, foot + 1, foot + 5, faded(AMBER, 0.9f * (1 - ease(t / 0.9f))));
        break;
    }
    case HOT_PLATE: {                           /* locked on, and read by a scanner */
        float d = 16 - 12 * in, p = part(t / 2.4f), y = r.y + r.h * p;
        corners(r.x - d, r.y - d, r.w + 2 * d, r.h + 2 * d, 16, 2.2f, faded(AMBER, in));
        line(r.x, y, end, y, 1, faded(AMBER, in * 0.5f * sinf(p * SDL_PI_F)));
        break;
    }
    case HOT_OPTION: {
        float x = r.x - 12 + 3 * beat;
        fill((P[]){{x, middle - 5}, {x + 7, middle}, {x, middle + 5}}, 3, faded(AMBER, in));
        break;
    }
    case HOT_VALUE: {                           /* underlined from the middle */
        float half = (r.w / 2 + 3) * in, x = r.x + r.w / 2;
        line(x - half, foot + 1, x + half, foot + 1, 1.8f, AMBER);
        line(x - half, foot - 3, x - half, foot + 1.8f, 1.8f, AMBER);
        line(x + half, foot - 3, x + half, foot + 1.8f, 1.8f, AMBER);
        break;
    }
    case HOT_PLACE:                             /* a course is plotted */
        for (float x = r.x; x < r.x + r.w * in; x += 9)
            line(x, foot + 2, SDL_min(x + 5, end), foot + 2, 1.6f, faded(AMBER, 0.45f + 0.55f * (part((x - r.x) / 90 - t * 0.9f) > 0.75f)));
        break;
    case HOT_BUTTON: {                          /* two doors open */
        float d = 1 + 6 * in;
        for (int i = 0; i < 2; i++) {
            line(r.x - d - i * 4, r.y + i * 3, r.x - d - i * 4, foot - i * 3, 2 - i * 0.6f, faded(AMBER, i ? in * beat : in));
            line(end + d + i * 4, r.y + i * 3, end + d + i * 4, foot - i * 3, 2 - i * 0.6f, faded(AMBER, i ? in * beat : in));
        }
        break;
    }
    case HOT_PILOT:                             /* cells light up in turn */
        for (int i = 0; i < 3; i++) {
            float lit = 1 - SDL_min(fabsf(part(t * 0.8f) * 4 - 0.5f - i), 1);
            hexagon(end + 10 + i % 2 * 9.5f, middle + (i - 1) * 5.5f, 5.5f, 1.3f, faded(FIELD, in), 0.15f + 0.75f * lit);
        }
        break;
    case HOT_COMMAND:                           /* the stripes of an alert run along it */
        for (float x = -12 + part(t * 1.2f) * 12; x < r.w; x += 12) {
            float a = SDL_clamp(x, 0, r.w * in), b = SDL_clamp(x + 6, 0, r.w * in), c = SDL_clamp(x + 11, 0, r.w * in), d = SDL_clamp(x + 5, 0, r.w * in);
            if (b > a)
                fill((P[]){{r.x + d, foot + 1}, {r.x + c, foot + 1}, {r.x + b, foot + 6}, {r.x + a, foot + 6}}, 4, FIELD);
        }
        break;
    case HOT_UNIT: {                            /* a target */
        float d = 14 - 10 * in;
        corners(r.x - d, r.y - d, r.w + 2 * d, r.h + 2 * d, 7, 1.8f, faded(FIELD, in));
        break;
    }
    case HOT_UP: case HOT_DOWN: {
        int way = kind == HOT_UP ? 3 : 1;
        for (int i = 0; i < 3; i++) {
            float p = part(t * 1.2f + i / 3.0f), y = kind == HOT_UP ? r.y - 2 - 12 * p : foot + 2 + 12 * p;
            chevron(r.x + r.w / 2, y, 5, way, 1.6f, faded(AMBER, in * sinf(p * SDL_PI_F)));
        }
        break;
    }
    }
}

static void pointer_shape(float x, float y, int kind)
{
    float t = frames / (float)RATE;
    if (kind == HOT_PLACE || kind == HOT_UNIT || kind == HOT_MAP) {        /* a sight */
        float close = 11 - 4 * ease(shown / 0.2f);
        for (int i = 0; i < 3; i++) {
            float a = t * 1.5f + i * SDL_PI_F * 2 / 3;
            arc(x, y, close, a, a + 1.4f, 3.2f, faded(DARK, 0.6f));
            arc(x, y, close, a, a + 1.4f, 1.8f, AMBER);
        }
        for (int i = 0; i < 4; i++) {
            float dx = i == 0 ? 1 : i == 2 ? -1 : 0, dy = i == 1 ? 1 : i == 3 ? -1 : 0;
            line(x + dx * 3, y + dy * 3, x + dx * (close + 4), y + dy * (close + 4), 1.4f, AMBER);
        }
        return;
    }
    bool chosen = kind != HOT_NONE && kind != HOT_NEXT;
    const P shape[4] = {{x + 5.6f, y + 12.2f}, {x + 3, y + 18}, {x, y}, {x + 13.2f, y + 12.6f}};
    fill(shape, 4, chosen ? AMBER : faded(DARK, 0.92f));
    stroke(shape, 4, true, 2.6f, faded(DARK, 0.75f));
    stroke(shape, 4, true, 1.3f, AMBER);
    if (kind == HOT_NEXT) {                             /* it goes on */
        float d = 1.5f * sinf(t * 6);
        chevron(x + 17, y + 17 + d, 3.6f, 1, 3, faded(DARK, 0.7f));
        chevron(x + 17, y + 17 + d, 3.6f, 1, 1.6f, AMBER);
    }
}

/* The symbol of a button, on the plate of a choice, becomes the way to press. */
static void arrow(const Arrow *a, float view)
{
    float x = view / 2 + (a->x - 256) * 1.25f, y = a->y * 480 / 448, alpha = a->alpha / 128.0f;
    P p[32];
    for (int i = 0; i < 32; i++)
        p[i] = (P){x + cosf(i * SDL_PI_F / 16) * 13.6f, y + sinf(i * SDL_PI_F / 16) * 11.6f};
    fill(p, 32, faded((Color){0.2f, 0.31f, 0.35f, 1}, alpha));
    stroke(p, 32, true, 1, faded((Color){0.2f, 0.31f, 0.35f, 1}, alpha));
    float dx = a->way == 0 ? 1 : a->way == 2 ? -1 : 0, dy = a->way == 1 ? 1 : a->way == 3 ? -1 : 0;
    Color c = faded((Color){1, 0.93f, 0.72f, 1}, alpha);
    line(x - dx * 6, y - dy * 6, x + dx * 5, y + dy * 5, 2, c);
    chevron(x + dx * 3.5f, y + dy * 3.5f, 4.6f, a->way, 2, c);
}

/* Letters of lines: x and y of each point, 0 to 4 and 0 to 6. A space lifts the pen. */
static const char *const letters[] = {
    "062046 1434", "00063645443303 3342413000", "4130100105163645", "00062644422000", "40000646 0333", "400006 0333",
    "41301001051636454323", "0006 4046 0343", "1030 2026 1636", "4045361605", "0006 400346", "000646", "0600234046", "06004640",
    "103041453616050110", "06003041423303", "103041453616050110 2446", "06003041423303 2346", "413010010213334445361605",
    "0040 2026", "000516364540", "002640", "0016233640", "0046 4006", "002340 2326", "00400646",
};
static const char *const digits[] = {
    "103041453616050110", "112026 1636", "01103041420646", "004022334445361605", "36300444", "400003334445361605",
    "30100105163645443303", "004016", "103041423313020110 1304051636454433", "43130201103041453616",
};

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

static const char *letter(char c)
{
    c = SDL_toupper(c);
    return c >= 'A' && c <= 'Z' ? letters[c - 'A'] : c >= '0' && c <= '9' ? digits[c - '0'] : "";
}

/* The symbol of a button, in a line of text, becomes the key or the mouse button. */
static void key(const Key *k, float view)
{
    static const int does[5] = {0, DO_CONFIRM, DO_BACK, DO_NEXT, DO_MAP};
    const Color face = faded((Color){0.13f, 0.12f, 0.1f, 1}, k->alpha), ink = faded((Color){1, 0.93f, 0.72f, 1}, k->alpha), black = faded((Color){0, 0, 0, 1}, k->alpha);
    float x = view / 2 + (k->x - 256) * 1.25f, y = k->y * 480 / 448;
    if (desktop_using() == USING_MOUSE && k->button <= 2) {
        const P body[8] = {{x - 4, y - 9}, {x + 4, y - 9}, {x + 7, y - 5}, {x + 7, y + 5}, {x + 4, y + 9}, {x - 4, y + 9}, {x - 7, y + 5}, {x - 7, y - 5}};
        float s = k->button == 1 ? -1 : 1;
        fill((P[]){{x - 10, y - 10}, {x + 10, y - 10}, {x + 10, y + 10}, {x - 10, y + 10}}, 4, black);
        fill(body, 8, face);
        fill((P[]){{x, y - 9}, {x + s * 4, y - 9}, {x + s * 7, y - 5}, {x + s * 7, y - 1}, {x, y - 1}}, 5, faded(AMBER, k->alpha));
        stroke(body, 8, true, 1.3f, ink);
        line(x - 7, y - 1, x + 7, y - 1, 1.2f, ink);
        line(x, y - 9, x, y - 1, 1.2f, ink);
        return;
    }
    SDL_Scancode code = options.key[does[k->button]];
    const char *name = SDL_GetScancodeName(code);
    fill((P[]){{x - 10, y - 10}, {x + 10, y - 10}, {x + 10, y + 10}, {x - 10, y + 10}}, 4, black);
    octagon(x - 9, y - 9, 18, 18, 3, 1.3f, ink);
    if (code == SDL_SCANCODE_SPACE)
        stroke((P[]){{x - 5.5f, y}, {x - 5.5f, y + 3.5f}, {x + 5.5f, y + 3.5f}, {x + 5.5f, y}}, 4, false, 1.6f, ink);
    else if (code >= SDL_SCANCODE_RIGHT && code <= SDL_SCANCODE_UP)
        chevron(x, y, 4.5f, (int[]){0, 2, 1, 3}[code - SDL_SCANCODE_RIGHT], 1.8f, ink);
    else if (code == SDL_SCANCODE_RETURN || code == SDL_SCANCODE_KP_ENTER) {
        stroke((P[]){{x + 5, y - 4}, {x + 5, y + 2}, {x - 4, y + 2}}, 3, false, 1.6f, ink);
        chevron(x - 4, y + 2, 3, 2, 1.6f, ink);
    } else if (!name[1])
        lines_of(letter(*name), x, y, 1.75f, ink);
    else {
        lines_of(letter(name[0]), x - 3.8f, y, 1.2f, ink);
        lines_of(letter(name[1]), x + 3.8f, y, 1.2f, ink);
    }
}

static void begin(SDL_Renderer *renderer, SDL_FRect area, float view)
{
    to = renderer, left = area.x, top = area.y, across = area.w / view, down = area.h / 480;
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
}

void pointer_draw(SDL_Renderer *renderer, SDL_FRect area, float view)
{
    static int was;
    static float was_x, was_y;
    static unsigned since;
    const Hot *h = awake ? find(mouse_x, mouse_y) : NULL;
    begin(renderer, area, view);
    for (int i = 0; i < said.arrows; i++)
        arrow(&said.arrow[i], view);
    for (int i = 0; i < keys_shown; i++)
        key(&key_shown[i], view);
    for (int i = 0; i < said.hots && !awake; i++)
        if (said.hot[i].kind & HOT_FOCUS)
            h = &said.hot[i];
    int kind = h ? h->kind & ~HOT_FOCUS : HOT_NONE;
    /* The same thing may move a little while it is chosen. */
    if (h && (kind != was || fabsf(h->x + h->w / 2 - was_x) > 24 || fabsf(h->y + h->h / 2 - was_y) > 12))
        since = frames;
    was = kind;
    if (h)
        was_x = h->x + h->w / 2, was_y = h->y + h->h / 2;
    shown = (frames - since) / (float)RATE;
    if (h)
        mark(kind, (SDL_FRect){view / 2 + (h->x - 256) * 1.25f, h->y * 480 / 448, h->w * 1.25f, h->h * 480 / 448});
    if (awake && ((h && kind != HOT_NEXT && kind != HOT_MAP) || frames - moved_at < 3 * RATE))
        pointer_shape(view / 2 + (mouse_x - 256) * 1.25f, mouse_y * 480 / 448, kind);
}

void pointer_draw_plain(SDL_Renderer *renderer, SDL_FRect area, float view, float x, float y, bool on)
{
    begin(renderer, area, view);
    pointer_shape(x, y, on ? HOT_BUTTON : HOT_NONE);
}
