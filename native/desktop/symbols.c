/* The buttons of the player's controller, or keys, in the style of the PS2's own four symbols: a flat disc 21 pixels
 * wide with lines of two pixels in one light colour. Upright and level lines fill whole pixels, only slanted ones
 * and curves are blended. pointer.c has the sharp ones that go with the HD textures. */
#include "symbols.h"
#include <math.h>
#include <string.h>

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

const char *symbols_lines(char c)
{
    c = SDL_toupper(c);
    return c >= 'A' && c <= 'Z' ? letters[c - 'A'] : c >= '0' && c <= '9' ? digits[c - '0'] : "";
}

void symbols_key_name(SDL_Scancode code, char name[4])
{
    const char *whole = SDL_GetScancodeName(code), *last = strrchr(whole, ' ');
    if (last && last[1])
        SDL_snprintf(name, 4, "%c%.2s", *whole, last + 1);
    else
        SDL_strlcpy(name, whole, 4);
}

/* What is drawn in one colour: how much of each pixel it covers. There is an empty pixel all around, for the filter. */
enum { SIDE = 23, MASKS = 32 };
typedef struct { float x, y; } P;               /* in pixels from the top left one's corner. The middle is 10.5. */
typedef struct { float r, g, b; } Ink;
static float mask[SIDE][SIDE];
static const Ink BASE = {0.231f, 0.333f, 0.341f}, WHITE = {0.92f, 0.93f, 0.9f}, CREAM = {0.98f, 0.91f, 0.7f}, BODY = {0.13f, 0.12f, 0.1f},
    AMBER = {0.976f, 0.824f, 0.184f}, RED = {0.969f, 0.4f, 0.384f}, BLUE = {0.584f, 0.655f, 0.922f}, PINK = {0.925f, 0.604f, 0.933f}, GREEN = {0.596f, 0.941f, 0.718f};

static void cover(int x, int y, float much) { mask[y][x] = SDL_max(mask[y][x], SDL_clamp(much, 0, 1)); }

/* From a to b, and so much further on both ends */
static void line(P a, P b, float before, float after, float width)
{
    float dx = b.x - a.x, dy = b.y - a.y, length = hypotf(dx, dy);
    if (length < 0.001f)
        return;
    dx /= length, dy /= length;
    for (int y = 0; y < SIDE; y++)
        for (int x = 0; x < SIDE; x++) {
            float px = x - 0.5f - a.x, py = y - 0.5f - a.y, along = px * dx + py * dy, across = fabsf(px * dy - py * dx);
            cover(x, y, SDL_min(width / 2 + 0.5f - across, 1) * SDL_clamp(SDL_min(along + before, length + after - along) + 0.5f, 0, 1));
        }
}

/* How far a line goes on past `b`, so that the outer edges meet there */
static float corner(P a, P b, P c, float width)
{
    float ux = b.x - a.x, uy = b.y - a.y, vx = c.x - b.x, vy = c.y - b.y;
    float turn = fabsf(atan2f(ux * vy - uy * vx, ux * vx + uy * vy));
    return width / 2 * tanf(SDL_min(turn, SDL_PI_F / 2) / 2);
}

static void lines(const P *p, int n, bool closed, float width)
{
    for (int i = 0; i < (closed ? n : n - 1); i++) {
        P a = p[i], b = p[(i + 1) % n];
        line(a, b, i || closed ? corner(p[(i + n - 1) % n], a, b, width) : width / 2,
             i + 2 < n || closed ? corner(a, b, p[(i + 2) % n], width) : width / 2, width);
    }
}

static void stroke(float x0, float y0, float x1, float y1, float width) { lines((P[]){{x0, y0}, {x1, y1}}, 2, false, width); }

/* Clockwise, and without dents */
static void area(const P *p, int n)
{
    for (int y = 0; y < SIDE; y++)
        for (int x = 0; x < SIDE; x++) {
            float in = 1;
            for (int i = 0; i < n; i++) {
                P a = p[i], b = p[(i + 1) % n];
                float dx = b.x - a.x, dy = b.y - a.y;
                in = SDL_min(in, 0.5f + (dx * (y - 0.5f - a.y) - dy * (x - 0.5f - a.x)) / hypotf(dx, dy));
            }
            cover(x, y, in);
        }
}

static void ring(float radius, float width)     /* or a disc, with twice the radius for its width */
{
    for (int y = 0; y < SIDE; y++)
        for (int x = 0; x < SIDE; x++)
            cover(x, y, width / 2 + 0.5f - fabsf(hypotf(x - 11, y - 11) - radius));
}

/* The masks are kept in one texture, which belongs to the renderer and goes away with it. */
static void paint(const SymbolPlace *at, Ink ink, float alpha)
{
    static const char NAME[] = "eva2.symbols";
    static SDL_Renderer *owner;
    static Uint32 kept[MASKS][SIDE * SIDE];
    static int used, next;
    Uint32 pixels[SIDE * SIDE];
    int slot = 0;
    SDL_PropertiesID own = SDL_GetRendererProperties(at->to);
    SDL_Texture *t = SDL_GetPointerProperty(own, NAME, NULL);
    for (int i = 0; i < SIDE * SIDE; i++)
        pixels[i] = 0xFFFFFF | (Uint32)(mask[i / SIDE][i % SIDE] * 255 + 0.5f) << 24;
    memset(mask, 0, sizeof(mask));
    if (!t || owner != at->to) {
        if (!t)
            t = SDL_CreateTexture(at->to, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, SIDE, SIDE * MASKS);
        if (!t)
            return;
        SDL_SetPointerProperty(own, NAME, t);
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
        owner = at->to, used = next = 0;
    }
    while (slot < used && memcmp(kept[slot], pixels, sizeof(pixels)))
        slot++;
    if (slot == used) {
        slot = next, next = (next + 1) % MASKS, used = SDL_max(used, slot + 1);
        memcpy(kept[slot], pixels, sizeof(pixels));
        SDL_UpdateTexture(t, &(SDL_Rect){0, slot * SIDE, SIDE, SIDE}, pixels, SIDE * 4);
    }
    SDL_SetTextureScaleMode(t, at->hard ? SDL_SCALEMODE_NEAREST : SDL_SCALEMODE_LINEAR);
    SDL_SetTextureColorModFloat(t, ink.r * at->light, ink.g * at->light, ink.b * at->light);
    SDL_SetTextureAlphaModFloat(t, SDL_clamp(alpha, 0, 1));
    SDL_RenderTexture(at->to, t, &(SDL_FRect){0, slot * SIDE, SIDE, SIDE},
                      &(SDL_FRect){at->x - 11.5f * at->across, at->y - 11.5f * at->down, SIDE * at->across, SIDE * at->down});
}

/* Half transparent, it still has to hide the symbol under it. */
static void disc(const SymbolPlace *at)
{
    ring(0, 21);
    paint(at, BASE, 2 * at->alpha);
}

/* The four letters that controllers have on their buttons, as large as the PS2's symbols */
static bool large(char c)
{
    if (c == 'A')
        lines((P[]){{6, 16}, {10.5f, 5}, {15, 16}}, 3, false, 2), stroke(8.5f, 13, 12.5f, 13, 2);
    else if (c == 'B')
        lines((P[]){{7, 10}, {12, 10}, {14, 8}, {14, 7}, {12, 5}, {7, 5}, {7, 16}, {13, 16}, {15, 14}, {15, 12}, {13, 10}}, 11, false, 2);
    else if (c == 'X')
        stroke(6.5f, 5.5f, 14.5f, 15.5f, 2), stroke(14.5f, 5.5f, 6.5f, 15.5f, 2);
    else if (c == 'Y')
        lines((P[]){{6.5f, 5.5f}, {11, 11}, {15.5f, 5.5f}}, 3, false, 2), stroke(11, 11, 11, 16, 2);
    else
        return false;
    return true;
}

/* One or two letters have lines of two pixels, three have to do with one. */
static void text(const char *s)
{
    static const signed char wide[4][5] = {{0, 1, 3, 5, 6}, {0, 1, 2, 3, 4}, {0, 1, 2, 3, 4}, {0, 2, 4, 6, 8}};
    static const signed char tall[4][7] = {{0, 1, 3, 4, 5, 8, 9}, {0, 1, 2, 3, 4, 6, 7}, {0, 1, 2, 3, 4, 5, 6}, {0, 1, 3, 5, 6, 8, 9}};
    static const float left[4] = {8, 5, 2.5f, 7}, top[4] = {6, 7, 7.5f, 6}, step[4] = {0, 8, 6, 0}, width[4] = {2, 2, 1, 2};
    int count = SDL_min((int)strlen(s), 3), n = count == 1 && strchr("MW", SDL_toupper(*s)) ? 3 : count - 1;
    if (count == 1 && large(SDL_toupper(*s)))
        return;
    for (int i = 0; i < count; i++) {
        P p[20];
        int points = 0;
        for (const char *c = symbols_lines(s[i]);; c++) {
            if (!*c || *c == ' ') {
                const bool closed = points > 2 && !memcmp(&p[0], &p[points - 1], sizeof(P));
                lines(p, points - closed, closed, width[n]);
                points = 0;
                if (!*c)
                    break;
                continue;
            }
            p[points++] = (P){left[n] + i * step[n] + wide[n][*c - '0'], top[n] + tall[n][c[1] - '0']};
            c++;
        }
    }
}

/* The tip points right, down, left or up from the middle. `back`: how far the lines go back */
static void chevron(float x, float y, float back, int way, float width)
{
    float dx = (way == 0) - (way == 2), dy = (way == 1) - (way == 3);
    lines((P[]){{x - back * dx - back * dy, y - back * dy - back * dx}, {x, y}, {x - back * dx + back * dy, y - back * dy + back * dx}}, 3, false, width);
}

void symbols_button(const SymbolPlace *at, const char *mark, bool coloured)
{
    static const char ways[] = ">v<^";
    const char *way = *mark ? strchr(ways, *mark) : NULL;
    Ink ink = WHITE;
    disc(at);
    if (*mark == 'o')
        ring(6.5f, 2.15f), ink = RED;
    else if (*mark == 'x')
        stroke(6, 6, 16, 16, 1.95f), stroke(6, 16, 16, 6, 1.95f), ink = BLUE;
    else if (*mark == 's')
        lines((P[]){{5, 5}, {16, 5}, {16, 16}, {5, 16}}, 4, true, 2), ink = PINK;
    else if (*mark == 't')
        lines((P[]){{11, 3.8f}, {17.8f, 15}, {4.2f, 15}}, 3, true, 2), ink = GREEN;
    else if (*mark == '=')
        stroke(6, 7, 15, 7, 2), stroke(6, 11, 15, 11, 2), stroke(6, 15, 15, 15, 2);
    else if (*mark == '+')
        stroke(6, 11, 16, 11, 2), stroke(11, 6, 11, 16, 2);
    else if (*mark == '-')
        stroke(6, 11, 15, 11, 2);
    else if (way) {
        const int w = way - ways;
        chevron(10.5f + 2.5f * ((w == 0) - (w == 2)), 10.5f + 2.5f * ((w == 1) - (w == 3)), 5, w, 2);
    } else {
        text(mark);
        if (coloured && !mark[1])               /* Xbox's colours, as light as those of the PS2's symbols */
            ink = *mark == 'A' ? (Ink){0.6f, 0.9f, 0.52f} : *mark == 'B' ? RED : *mark == 'X' ? (Ink){0.53f, 0.74f, 0.96f} :
                *mark == 'Y' ? (Ink){0.97f, 0.86f, 0.45f} : WHITE;
    }
    paint(at, ink, at->alpha);
}

void symbols_arrow(const SymbolPlace *at, int way)
{
    const float d = way == 0 || way == 1 ? 1 : -1;
    disc(at);
    if (way == 0 || way == 2)
        stroke(11 - 5 * d, 11, 11 + 4 * d, 11, 2), chevron(11 + 5 * d, 11, 4, way, 2);
    else
        stroke(11, 11 - 5 * d, 11, 11 + 4 * d, 2), chevron(11, 11 + 5 * d, 4, way, 2);
    paint(at, CREAM, at->alpha);
}

void symbols_mouse(const SymbolPlace *at, bool right)
{
    const P body[8] = {{7.5f, 2.5f}, {13.5f, 2.5f}, {16.5f, 5.5f}, {16.5f, 15.5f}, {13.5f, 18.5f}, {7.5f, 18.5f}, {4.5f, 15.5f}, {4.5f, 5.5f}};
    disc(at);
    area(body, 8);
    paint(at, BODY, 2 * at->alpha);
    if (right)
        area((P[]){{10.5f, 2.5f}, {13.5f, 2.5f}, {16.5f, 5.5f}, {16.5f, 9.5f}, {10.5f, 9.5f}}, 5);
    else
        area((P[]){{7.5f, 2.5f}, {10.5f, 2.5f}, {10.5f, 9.5f}, {4.5f, 9.5f}, {4.5f, 5.5f}}, 5);
    paint(at, AMBER, at->alpha);
    lines(body, 8, true, 1);
    stroke(5, 9.5f, 16, 9.5f, 1), stroke(10.5f, 3, 10.5f, 9, 1);
    paint(at, CREAM, at->alpha);
}

void symbols_key(const SymbolPlace *at, SDL_Scancode code)
{
    const P edge[8] = {{2.5f, 0.5f}, {18.5f, 0.5f}, {20.5f, 2.5f}, {20.5f, 18.5f}, {18.5f, 20.5f}, {2.5f, 20.5f}, {0.5f, 18.5f}, {0.5f, 2.5f}};
    char name[4] = "";
    area((P[]){{2, 0}, {19, 0}, {21, 2}, {21, 19}, {19, 21}, {2, 21}, {0, 19}, {0, 2}}, 8);
    paint(at, BODY, 2 * at->alpha);
    lines(edge, 8, true, 1);
    if (code == SDL_SCANCODE_SPACE)
        lines((P[]){{5, 11}, {5, 14}, {16, 14}, {16, 11}}, 4, false, 2);
    else if (code >= SDL_SCANCODE_RIGHT && code <= SDL_SCANCODE_UP) {
        const int w = (int[]){0, 2, 1, 3}[code - SDL_SCANCODE_RIGHT];
        chevron(10.5f + 2 * ((w == 0) - (w == 2)), 10.5f + 2 * ((w == 1) - (w == 3)), 4, w, 2);
    } else if (code == SDL_SCANCODE_RETURN || code == SDL_SCANCODE_KP_ENTER)
        lines((P[]){{16, 6}, {16, 12}, {7, 12}}, 3, false, 2), chevron(5, 12, 3, 2, 2);
    else {
        symbols_key_name(code, name);
        text(name);
    }
    paint(at, CREAM, at->alpha);
}
