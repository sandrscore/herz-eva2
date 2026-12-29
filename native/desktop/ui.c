/* Shapes, letters and the parts of the game's menus (ui.h). */
#include "ui.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef SDL_FPoint P;
typedef struct { int code, advance, first, count; } Outline;
#include "ui_font.inc"
static const struct { const Outline *letters; int count; } fonts[UI_FONTS] = {
#define FONT(list) {list, SDL_arraysize(list)}
    [UI_SERIF] = FONT(serif_letters), [UI_ITALIC] = FONT(italic_letters), [UI_MONO] = FONT(mono_letters),
};

static SDL_Renderer *to;
static float left, top;                 /* the picture's corner */
float ui_across, ui_down;

/* The picture in the PS2's resolution */
static SDL_Texture *small;
static SDL_FRect whole;
static bool enlarged;

void ui_begin(SDL_Renderer *renderer, SDL_FRect area, float view, bool low)
{
    to = renderer, left = area.x, top = area.y, ui_across = area.w / view, ui_down = area.h / 480;
    SDL_SetRenderDrawBlendMode(to, SDL_BLENDMODE_BLEND);
    enlarged = low;
    if (!low)
        return;
    const int width = SDL_lroundf(view * 0.8f), height = 448;
    if (small && (small->w != width || SDL_GetRendererFromTexture(small) != to))
        SDL_DestroyTexture(small), small = NULL;
    if (!small)
        small = SDL_CreateTexture(to, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_TARGET, width, height);
    if (!small) {
        enlarged = false;
        return;
    }
    whole = area, left = top = 0, ui_across = width / view, ui_down = height / 480.0f;
    SDL_SetRenderTarget(to, small);
    SDL_SetRenderDrawColor(to, 0, 0, 0, 0);
    SDL_RenderClear(to);
    SDL_SetTextureBlendMode(small, SDL_BLENDMODE_BLEND_PREMULTIPLIED);
}

void ui_end(void)
{
    if (!enlarged)
        return;
    enlarged = false;
    SDL_SetRenderTarget(to, NULL);
    SDL_SetTextureScaleMode(small, SDL_SCALEMODE_LINEAR);
    SDL_RenderTexture(to, small, NULL, &whole);
}

Uint64 ui_clock;
Uint64 ui_ticks(void) { return ui_clock ? ui_clock : SDL_GetTicks(); }
P ui_pixel(P p) { return (P){left + p.x * ui_across, top + p.y * ui_down}; }
SDL_FColor ui_faded(SDL_FColor c, float alpha) { return (SDL_FColor){c.r, c.g, c.b, c.a * SDL_clamp(alpha, 0, 1)}; }
float ui_ease(float t) { t = SDL_clamp(t, 0, 1); return 1 - (1 - t) * (1 - t) * (1 - t); }

static SDL_Vertex vertex(P p, SDL_FColor c, float a) { return (SDL_Vertex){p, {c.r, c.g, c.b, c.a * a}, {0, 0}}; }

/* A line through the points, soft for one pixel on both sides */
static void stroke(const P *points, int n, bool closed, float width, const SDL_FColor *c, bool many)
{
    enum { MOST = 72 };
    SDL_Vertex v[(MOST + 1) * 4];
    int index[MOST * 18], count = 0;
    P p[MOST];
    float half = SDL_max(width * ui_down, 1) / 2;
    n = SDL_min(n, MOST);
    for (int i = 0; i < n; i++)
        p[i] = ui_pixel(points[i]);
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
            v[i * 4 + k] = vertex((P){p[i].x + m.x * d, p[i].y + m.y * d}, c[many ? i : 0], k == 1 || k == 2);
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

void ui_stroke(const P *points, int n, bool closed, float width, SDL_FColor c) { stroke(points, n, closed, width, &c, false); }

static void fan(const P *points, int n, const SDL_FColor *c, bool many)
{
    SDL_Vertex v[40];
    int index[120], count = 0;
    n = SDL_min(n, 40);
    for (int i = 0; i < n; i++)
        v[i] = vertex(ui_pixel(points[i]), c[many ? i : 0], 1);
    for (int i = 1; i + 1 < n; i++)
        index[count++] = 0, index[count++] = i, index[count++] = i + 1;
    SDL_RenderGeometry(to, NULL, v, n, index, count);
}

void ui_fill(const P *points, int n, SDL_FColor c) { fan(points, n, &c, false); }

void ui_band(const float *x, const float *high, const float *low, const SDL_FColor *c, int n)
{
    SDL_Vertex v[40];
    int index[120], count = 0;
    n = SDL_min(n, 20);
    for (int i = 0; i < n; i++)
        v[i * 2] = vertex(ui_pixel((P){x[i], high[i]}), c[i], 1), v[i * 2 + 1] = vertex(ui_pixel((P){x[i], low[i]}), c[i], 1);
    for (int i = 0; i + 1 < n; i++)
        for (int k = 0; k < 6; k++)
            index[count++] = i * 2 + (int[]){0, 1, 2, 1, 3, 2}[k];
    SDL_RenderGeometry(to, NULL, v, n * 2, index, count);
}

/* Letters. Each is worked out once for a size, into one large texture. */

enum { SHEET = 1024, GLYPHS = 1024 };
typedef struct { short font, size; int code; short x, y, w, h, dx, dy; } Glyph;     /* size: 1/4 pixels. dx, dy: from the pen */
static SDL_Texture *sheet;
static Glyph glyphs[GLYPHS];
static int glyph_count, sheet_x, sheet_y, sheet_row;

void ui_close(void)
{
    SDL_DestroyTexture(sheet), SDL_DestroyTexture(small);
    sheet = small = NULL, glyph_count = sheet_x = sheet_y = sheet_row = 0;
}

static const Outline *letter(int font, int code)
{
    for (int low = 0, high = fonts[font].count - 1; low <= high;) {
        int middle = (low + high) / 2, at = fonts[font].letters[middle].code;
        if (at == code)
            return &fonts[font].letters[middle];
        at < code ? (low = middle + 1) : (high = middle - 1);
    }
    return NULL;
}

/* What an edge covers of each pixel in its rows, as the change from the pixel before */
static void edge(float *cover, int width, P a, P b)
{
    float way = 1;
    if (a.y == b.y)
        return;
    if (a.y > b.y) {
        P swap = a;
        a = b, b = swap, way = -1;
    }
    float slope = (b.x - a.x) / (b.y - a.y), x = a.x;
    for (int y = (int)a.y; y < b.y; y++) {
        float high = SDL_min(y + 1.0f, b.y) - SDL_max((float)y, a.y), end = x + slope * high, d = high * way;
        float x0 = SDL_min(x, end), x1 = SDL_max(x, end), whole0 = floorf(x0);
        int first = (int)whole0, last = (int)ceilf(x1);
        float *row = cover + y * width;
        if (last <= first + 1) {
            float part = 0.5f * (x + end) - whole0;
            row[first] += d - d * part, row[first + 1] += d * part;
        } else {
            float before = 0;           /* covered up to here, of the edge's whole height */
            for (int i = first; i <= last; i++) {
                float to = SDL_min(x1, i + 1.0f), from = SDL_max(x0, (float)i);
                float in = from < to ? (to - from) / (x1 - x0) : 0;     /* its share inside this column */
                float now = in * (i + 1 - (from + to) / 2);             /* and what that covers of it */
                float sum = SDL_clamp((i - x0) / (x1 - x0), 0, 1) + now;
                row[i] += d * (sum - before), before = sum;
            }
        }
        x = end;
    }
}

static P curve(P a, P c, P b, float t)
{
    float s = 1 - t;
    return (P){s * s * a.x + 2 * s * t * c.x + t * t * b.x, s * s * a.y + 2 * s * t * c.y + t * t * b.y};
}

static P outline_point(const short *p, float sx, float sy) { return (P){(p[0] >> 1) * sx, p[1] * sy}; }

static const Glyph *glyph(int font, const Outline *o, float size)
{
    const int quarter = SDL_lroundf(size * ui_down * 4);
    for (int i = 0; i < glyph_count; i++)
        if (glyphs[i].code == o->code && glyphs[i].font == font && glyphs[i].size == quarter)
            return &glyphs[i];
    const float sy = quarter / 4000.0f, sx = sy * ui_across / ui_down;
    const short *points = outline_points + o->first, *end = points + o->count;
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    for (const short *p = points; p < end; p += 2) {
        if (*p == 32767)
            p++;
        P at = outline_point(p, sx, sy);
        x0 = SDL_min(x0, at.x), x1 = SDL_max(x1, at.x), y0 = SDL_min(y0, at.y), y1 = SDL_max(y1, at.y);
    }
    Glyph g = {.font = font, .size = quarter, .code = o->code};
    if (o->count) {
        g.dx = (int)floorf(x0) - 1, g.dy = (int)floorf(y0) - 1;
        g.w = (int)ceilf(x1) + 2 - g.dx, g.h = (int)ceilf(y1) + 2 - g.dy;
    }
    if (sheet_x + g.w > SHEET)
        sheet_x = 0, sheet_y += sheet_row, sheet_row = 0;
    if (glyph_count == GLYPHS || sheet_y + g.h > SHEET)         /* another size of the window: start over */
        glyph_count = sheet_x = sheet_y = sheet_row = 0;
    if (g.w > SHEET || g.h > SHEET)
        g.w = g.h = 0;
    g.x = sheet_x, g.y = sheet_y;
    sheet_x += g.w, sheet_row = SDL_max(sheet_row, g.h);
    float *cover = g.w ? calloc((size_t)g.w * g.h, sizeof(*cover)) : NULL;
    Uint32 *pixels = g.w ? malloc((size_t)g.w * g.h * 4) : NULL;
    if (cover && pixels) {
        P first = {0}, pen = {0};
        #define AT(p) ((P){outline_point(p, sx, sy).x - g.dx, outline_point(p, sx, sy).y - g.dy})
        for (const short *p = points; p < end; p += 2) {
            if (*p == 32767) {
                edge(cover, g.w, pen, first);
                pen = first = AT(p + 1), p++;
            } else if (*p & 1) {
                P c = AT(p), b = AT(p + 2), a = pen;
                int steps = SDL_clamp((int)sqrtf(hypotf(a.x - 2 * c.x + b.x, a.y - 2 * c.y + b.y) * 4) + 1, 1, 16);
                for (int i = 1; i <= steps; i++) {
                    P next = i == steps ? b : curve(a, c, b, (float)i / steps);
                    edge(cover, g.w, pen, next), pen = next;
                }
                p += 2;
            } else {
                P next = AT(p);
                edge(cover, g.w, pen, next), pen = next;
            }
        }
        edge(cover, g.w, pen, first);
        #undef AT
        for (int y = 0; y < g.h; y++) {
            float sum = 0;
            for (int x = 0; x < g.w; x++)
                sum += cover[y * g.w + x], pixels[y * g.w + x] = (Uint32)(SDL_min(fabsf(sum), 1) * 255 + 0.5f) << 24 | 0xFFFFFF;
        }
        SDL_UpdateTexture(sheet, &(SDL_Rect){g.x, g.y, g.w, g.h}, pixels, g.w * 4);
    }
    free(cover), free(pixels);
    glyphs[glyph_count] = g;
    return &glyphs[glyph_count++];
}

static const Outline *next_letter(UiFont font, const char **text)
{
    int code = SDL_StepUTF8(text, NULL);
    const Outline *o = letter(font, code);
    return o ? o : letter(font, '?');
}

float ui_width(UiFont font, float size, const char *text)
{
    int width = 0;
    while (*text)
        width += next_letter(font, &text)->advance;
    return width * size / 1000;
}

bool ui_has(UiFont font, const char *text)
{
    while (*text) {
        if (!letter(font, SDL_StepUTF8(&text, NULL)))
            return false;
    }
    return true;
}

float ui_text(UiFont font, float size, float x, float y, float align, SDL_FColor c, const char *text)
{
    const float width = ui_width(font, size, text);
    P pen = ui_pixel((P){x - width * align, y});
    if (sheet && SDL_GetRendererFromTexture(sheet) != to)
        ui_close();
    if (!sheet) {
        sheet = SDL_CreateTexture(to, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, SHEET, SHEET);
        if (!sheet)
            return width;
        SDL_SetTextureBlendMode(sheet, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(sheet, SDL_SCALEMODE_NEAREST);
    }
    SDL_SetTextureColorModFloat(sheet, c.r, c.g, c.b), SDL_SetTextureAlphaModFloat(sheet, c.a);
    pen.y = roundf(pen.y);
    while (*text) {
        const Outline *o = next_letter(font, &text);
        const Glyph *g = glyph(font, o, size);
        if (g->w)
            SDL_RenderTexture(to, sheet, &(SDL_FRect){g->x, g->y, g->w, g->h}, &(SDL_FRect){roundf(pen.x) + g->dx, pen.y + g->dy, g->w, g->h});
        pen.x += o->advance * size / 1000 * ui_across;
    }
    return width;
}

/* The game's menus. The colors are those of its screens. */

#define RGB(r, g, b) {(r) / 255.0f, (g) / 255.0f, (b) / 255.0f, 1}
const SDL_FColor ui_cream = RGB(255, 228, 128), ui_yellow = RGB(249, 210, 47), ui_grey = RGB(200, 200, 200), ui_ink = RGB(46, 34, 4);
static const SDL_FColor gold = RGB(182, 166, 35), brown = RGB(141, 88, 31), rim = RGB(229, 187, 10);
static const SDL_FColor plate_dark = RGB(80, 63, 0), plate_light = RGB(182, 147, 8), green = RGB(29, 233, 117);

static SDL_FColor mixed(SDL_FColor a, SDL_FColor b, float t)
{
    t = SDL_clamp(t, 0, 1);
    return (SDL_FColor){a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t};
}

void ui_gold(bool bottom, float view, float at, float away)
{
    /* x from the thick end, y from the edge of the screen. The game's own fades to brown in this part of its width. */
    const float from = at * 0.25f, until = at + (view - at) * 0.4f, up = away * (UI_THICK + 3);
    const float x[] = {0, from, (from + at) / 2, at, at + UI_NOTCH, SDL_max(until, at + UI_NOTCH + 1), view};
    float place[7], edges[7], high[7], low[7];
    SDL_FColor c[7];
    P rims[4];
    for (int i = 0; i < 7; i++) {
        float y = x[i] <= at ? UI_THICK : UI_THIN;
        place[i] = bottom ? view - x[i] : x[i];
        edges[i] = bottom ? 480 : 0;
        y -= up;
        high[i] = edges[i], low[i] = bottom ? 480 - SDL_max(y, 0) : SDL_max(y, 0);
        c[i] = mixed(gold, brown, (x[i] - from) / (until - from));
    }
    ui_band(place, high, low, c, 7);
    rims[0] = (P){place[0], low[0]}, rims[1] = (P){place[3], low[3]}, rims[2] = (P){place[4], low[4]}, rims[3] = (P){place[6], low[6]};
    if (up < UI_THICK)
        ui_stroke(rims, 4, false, 2, rim);
}

/* From black to slate, with a net of hexagons that comes and goes */
void ui_backdrop(float view, float seconds, float alpha)
{
    static const SDL_FColor dark = RGB(5, 6, 8), slate = RGB(61, 77, 92), net = RGB(128, 122, 112);
    const SDL_FColor c[2] = {ui_faded(dark, alpha), ui_faded(slate, alpha)};
    SDL_Vertex v[4] = {vertex(ui_pixel((P){0, 0}), c[0], 1), vertex(ui_pixel((P){view, 0}), c[0], 1),
                       vertex(ui_pixel((P){0, 480}), c[1], 1), vertex(ui_pixel((P){view, 480}), c[1], 1)};
    SDL_RenderGeometry(to, NULL, v, 4, (int[]){0, 1, 2, 1, 3, 2}, 6);
    const float across = 44, high = 34, slope = 9;
    const float shift = fmodf(seconds * 3, across * 2);
    for (int column = -2; column * across < view + 2 * across; column++)
        for (int row = 0; row < 16; row++) {
            float x = column * across + shift, y = row * high + (column & 1 ? high / 2 : 0);
            float seen = sinf(seconds * 0.35f + x / view * 2.4f - y / 480 * 1.2f) * y / 480;
            if (seen <= 0.02f)
                continue;
            /* Half of its six sides. The others belong to its neighbours. */
            ui_stroke((P[]){{x + slope, y + high / 2}, {x, y}, {x + slope, y - high / 2}, {x + across, y - high / 2}}, 4, false, 1,
                      ui_faded(net, seen * 0.5f * alpha));
        }
}

/* A box with round corners. Returns how many points. */
static int rounded(SDL_FRect r, float round, P *p)
{
    int n = 0;
    for (int corner = 0; corner < 4; corner++)
        for (int i = 0; i <= 4; i++) {
            float turn = (corner + i / 4.0f) * SDL_PI_F / 2;
            float x = corner == 0 || corner == 3 ? r.x + round : r.x + r.w - round, y = corner < 2 ? r.y + round : r.y + r.h - round;
            p[n++] = (P){x - cosf(turn) * round, y - sinf(turn) * round};
        }
    return n;
}

void ui_window(SDL_FRect r, float alpha)
{
    P p[20];
    int n = rounded(r, 4, p);
    ui_fill(p, n, ui_faded((SDL_FColor){0.01f, 0.012f, 0.015f, 0.93f}, alpha));
    ui_stroke(p, n, true, 2, ui_faded(ui_yellow, alpha));
}

void ui_plate(SDL_FRect r, float bright)
{
    P p[20];
    SDL_FColor c[20], edge[20];
    int n = rounded(r, 4, p);
    for (int i = 0; i < n; i++) {
        c[i] = ui_faded(mixed(plate_dark, plate_light, (p[i].x - r.x) / r.w), bright);
        edge[i] = ui_faded(mixed(c[i], rim, p[i].y < r.y + 1 ? 0.6f : 0.1f), bright);
    }
    fan(p, n, c, true);
    stroke(p, n, true, 1, edge, true);
}

void ui_frame(SDL_FRect r, float seconds)
{
    P p[20];
    const float pulse = 0.75f + 0.25f * sinf(seconds * 4);
    for (int i = 3; i >= 0; i--) {
        float out = 1.5f + i * 1.2f;
        int n = rounded((SDL_FRect){r.x - out, r.y - out, r.w + 2 * out, r.h + 2 * out}, 4 + out, p);
        ui_stroke(p, n, true, i ? 2.4f : 2, ui_faded(green, i ? pulse * 0.3f / i : 0.8f + 0.2f * pulse));
    }
}

void ui_red(SDL_FRect r, float alpha)
{
    const SDL_FColor a = ui_faded((SDL_FColor){0.31f, 0, 0, 1}, alpha), b = ui_faded((SDL_FColor){0.13f, 0, 0, 1}, alpha);
    SDL_Vertex v[4] = {vertex(ui_pixel((P){r.x, r.y}), a, 1), vertex(ui_pixel((P){r.x + r.w, r.y}), a, 1),
                       vertex(ui_pixel((P){r.x, r.y + r.h}), b, 1), vertex(ui_pixel((P){r.x + r.w, r.y + r.h}), b, 1)};
    SDL_RenderGeometry(to, NULL, v, 4, (int[]){0, 1, 2, 1, 3, 2}, 6);
}
