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
    [UI_SERIF] = FONT(serif_letters), [UI_ITALIC] = FONT(italic_letters), [UI_MONO] = FONT(mono_letters), [UI_TITLE] = FONT(serif_letters),
};

static SDL_Renderer *to;
static UiPicture *pictures;             /* the ones with a texture */
static float left, top;                 /* the picture's corner */
float ui_across, ui_down;

/* The picture in the PS2's resolution */
static SDL_Texture *small;
static SDL_FRect whole;
static bool enlarged;

/* Nothing is drawn beside the picture, or above and below these heights. */
static void within(float view, float high, float low)
{
    /* The pixels whose middle is inside, as for the shapes themselves */
    const int x = SDL_ceilf(left - 0.5f), y = SDL_ceilf(top + high * ui_down - 0.5f);
    SDL_SetRenderClipRect(to, &(SDL_Rect){x, y, (int)SDL_ceilf(left + view * ui_across - 0.5f) - x, (int)SDL_ceilf(top + low * ui_down - 0.5f) - y});
}

void ui_clip(float view, float high, float low) { within(view, high, low); }

void ui_begin(SDL_Renderer *renderer, SDL_FRect area, float view, bool low)
{
    to = renderer, left = area.x, top = area.y, ui_across = area.w / view, ui_down = area.h / 480;
    ui_plain();
    SDL_SetRenderDrawBlendMode(to, SDL_BLENDMODE_BLEND);
    enlarged = low;
    within(view, 0, 480);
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
    SDL_SetRenderClipRect(to, NULL);
    SDL_SetRenderTarget(to, small);
    SDL_SetRenderDrawColor(to, 0, 0, 0, 0);
    SDL_RenderClear(to);
    SDL_SetTextureBlendMode(small, SDL_BLENDMODE_BLEND_PREMULTIPLIED);
}

void ui_end(void)
{
    SDL_SetRenderClipRect(to, NULL);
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
float ui_ease(float t) { t = SDL_clamp(t, 0, 1); return t * (2 - t); }
float ui_frames(Uint64 since) { return (ui_ticks() - since) * 0.06f; }

static float fade = 1, wipe_from, wipe_by;       /* wipe_by: 0 without a wipe */
void ui_fade(float alpha) { fade = SDL_clamp(alpha, 0, 1); }
void ui_plain(void) { fade = 1, wipe_by = 0; }

void ui_wipe(float t, float view, bool from_right)
{
    enum { SOFT = 80 };
    const float front = (view + SOFT) * SDL_clamp(t, 0, 1);
    wipe_from = from_right ? view - front : front, wipe_by = from_right ? 1.0f / SOFT : -1.0f / SOFT;
}

/* How much is seen at a pixel of the window */
static float seen(float x) { return wipe_by ? fade * SDL_clamp(((x - left) / ui_across - wipe_from) * wipe_by, 0, 1) : fade; }
static SDL_Vertex vertex(P p, SDL_FColor c, float a) { return (SDL_Vertex){p, {c.r, c.g, c.b, c.a * a * seen(p.x)}, {0, 0}}; }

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

/* Every pixel is the average of what it covers: a much smaller picture would flicker without that. */
static SDL_Texture *scaled(const SDL_Surface *from, int w, int h)
{
    SDL_Texture *t = SDL_CreateTexture(to, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, w, h);
    Uint8 *pixels = t ? malloc((size_t)w * h * 4) : NULL;
    for (int y = 0; pixels && y < h; y++) {
        const float y0 = (float)y * from->h / h, y1 = (float)(y + 1) * from->h / h;
        for (int x = 0; x < w; x++) {
            const float x0 = (float)x * from->w / w, x1 = (float)(x + 1) * from->w / w;
            float sum[4] = {0}, all = 0;
            for (int v = (int)y0; v < SDL_min(y1, from->h); v++)
                for (int u = (int)x0; u < SDL_min(x1, from->w); u++) {
                    const float part = (SDL_min(x1, u + 1) - SDL_max(x0, u)) * (SDL_min(y1, v + 1) - SDL_max(y0, v));
                    const Uint8 *p = (const Uint8 *)from->pixels + v * from->pitch + u * 4;
                    all += part;
                    for (int k = 0; k < 4; k++)
                        sum[k] += p[k] * part;
                }
            for (int k = 0; k < 4; k++)
                pixels[(y * w + x) * 4 + k] = sum[k] / all + 0.5f;
        }
    }
    if (pixels)
        SDL_UpdateTexture(t, NULL, pixels, w * 4), SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    free(pixels);
    return t;
}

void ui_picture(UiPicture *picture, SDL_FRect r)
{
    if (!picture->from)
        return;
    const int w = SDL_clamp(SDL_lroundf(r.w * ui_across), 1, picture->from->w), h = SDL_clamp(SDL_lroundf(r.h * ui_down), 1, picture->from->h);
    if (picture->shown && (picture->shown->w != w || picture->shown->h != h))
        SDL_DestroyTexture(picture->shown), picture->shown = scaled(picture->from, w, h);
    else if (!picture->shown) {
        UiPicture **at = &pictures;
        while (*at && *at != picture)
            at = &(*at)->next;
        if (!*at)
            picture->next = NULL, *at = picture;
        picture->shown = scaled(picture->from, w, h);
    }
    if (!picture->shown)
        return;
    SDL_Vertex v[4];
    for (int i = 0; i < 4; i++) {
        v[i] = vertex(ui_pixel((P){r.x + (i & 1) * r.w, r.y + (i >> 1) * r.h}), (SDL_FColor){1, 1, 1, 1}, 1);
        v[i].tex_coord = (P){i & 1, i >> 1};
    }
    SDL_RenderGeometry(to, picture->shown, v, 4, (int[]){0, 1, 2, 1, 3, 2}, 6);
}

void ui_fill(const P *points, int n, SDL_FColor c) { fan(points, n, &c, false); }

void ui_band(const float *x, const float *high, const float *low, const SDL_FColor *c, int n)
{
    enum { MOST = 40 };
    SDL_Vertex v[MOST * 2];
    int index[MOST * 6], count = 0;
    n = SDL_min(n, MOST);
    for (int i = 0; i < n; i++)
        v[i * 2] = vertex(ui_pixel((P){x[i], high[i]}), c[i], 1), v[i * 2 + 1] = vertex(ui_pixel((P){x[i], low[i]}), c[i], 1);
    for (int i = 0; i + 1 < n; i++)
        for (int k = 0; k < 6; k++)
            index[count++] = i * 2 + (int[]){0, 1, 2, 1, 3, 2}[k];
    SDL_RenderGeometry(to, NULL, v, n * 2, index, count);
}

/* Letters. Each is worked out once for a size, into one large texture. */

enum { SHEET = 1024, GLYPHS = 1024 };
typedef struct { short font, size, blur; int code; short x, y, w, h, dx, dy; } Glyph;      /* size and blur: 1/4 pixels. dx, dy: from the pen */
static SDL_Texture *sheet;
static Glyph glyphs[GLYPHS];
static int glyph_count, sheet_x, sheet_y, sheet_row;

void ui_close(void)
{
    SDL_DestroyTexture(sheet), SDL_DestroyTexture(small);
    sheet = small = NULL, glyph_count = sheet_x = sheet_y = sheet_row = 0;
    for (; pictures; pictures = pictures->next)
        SDL_DestroyTexture(pictures->shown), pictures->shown = NULL;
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

static P outline_point(const short *p, float sx, float sy, float slant) { return (P){((p[0] >> 1) - p[1] * slant) * sx, p[1] * sy}; }

/* Spreads what is covered along one row or column of n pixels, `step` apart. sigma: in pixels */
static void spread(float *line, int n, int step, float sigma, float *spare)
{
    const int reach = (int)ceilf(sigma * 3);
    float all = 0;
    for (int i = 0; i < n; i++)
        spare[i] = line[i * step], line[i * step] = 0;
    for (int k = -reach; k <= reach; k++) {
        const float part = expf(-k * k / (2 * sigma * sigma));
        all += part;
        for (int i = SDL_max(0, -k); i < SDL_min(n, n - k); i++)
            line[i * step] += spare[i + k] * part;
    }
    for (int i = 0; i < n; i++)
        line[i * step] /= all;
}

/* blur: in units, 0 for a sharp one */
static const Glyph *glyph(int font, const Outline *o, float size, float blur)
{
    const int quarter = SDL_lroundf(size * ui_down * 4), soft = blur > 0 ? SDL_max(SDL_lroundf(blur * ui_down * 4), 1) : 0;
    for (int i = 0; i < glyph_count; i++)
        if (glyphs[i].code == o->code && glyphs[i].font == font && glyphs[i].size == quarter && glyphs[i].blur == soft)
            return &glyphs[i];
    const float sy = quarter / 4000.0f, sx = sy * ui_across / ui_down, slant = font == UI_TITLE ? 0.25f : 0;
    const short *points = outline_points + o->first, *end = points + o->count;
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    for (const short *p = points; p < end; p += 2) {
        if (*p == 32767)
            p++;
        P at = outline_point(p, sx, sy, slant);
        x0 = SDL_min(x0, at.x), x1 = SDL_max(x1, at.x), y0 = SDL_min(y0, at.y), y1 = SDL_max(y1, at.y);
    }
    Glyph g = {.font = font, .size = quarter, .blur = soft, .code = o->code};
    const int around = 1 + (soft * 3 + 3) / 4;
    if (o->count) {
        g.dx = (int)floorf(x0) - around, g.dy = (int)floorf(y0) - around;
        g.w = (int)ceilf(x1) + around + 1 - g.dx, g.h = (int)ceilf(y1) + around + 1 - g.dy;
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
        #define AT(p) ((P){outline_point(p, sx, sy, slant).x - g.dx, outline_point(p, sx, sy, slant).y - g.dy})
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
                sum += cover[y * g.w + x], cover[y * g.w + x] = SDL_min(fabsf(sum), 1);
        }
        float *spare = soft ? malloc(SDL_max(g.w, g.h) * sizeof(*spare)) : NULL;
        for (int y = 0; spare && y < g.h; y++)
            spread(cover + y * g.w, g.w, 1, soft / 4.0f, spare);
        for (int x = 0; spare && x < g.w; x++)
            spread(cover + x, g.h, g.w, soft / 4.0f, spare);
        free(spare);
        for (int i = 0; i < g.w * g.h; i++)
            pixels[i] = (Uint32)(cover[i] * 255 + 0.5f) << 24 | 0xFFFFFF;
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

void ui_from_game(const char *text, char *out, size_t size)
{
    size_t n = 0;
    for (const Uint8 *p = (const Uint8 *)text; *p; p++) {
        Uint32 code = *p == '\n' ? ' ' : *p;
        if (*p == '\n' && (!p[1] || p[1] >= 0x80))         /* Japanese goes on without a space */
            continue;
        if (*p >= 0x80) {
            code = '?';
            for (size_t i = 0; p[1] && i < SDL_arraysize(game_letters); i++)
                if (game_letters[i][0] == (p[0] << 8 | p[1]))
                    code = game_letters[i][1];
            if (!*++p)
                break;
        }
        char letter[5] = {0};
        SDL_UCS4ToUTF8(code, letter);
        if (n + strlen(letter) >= size)
            break;
        memcpy(out + n, letter, strlen(letter)), n += strlen(letter);
    }
    out[n] = 0;
}

bool ui_has(UiFont font, const char *text)
{
    while (*text) {
        if (!letter(font, SDL_StepUTF8(&text, NULL)))
            return false;
    }
    return true;
}

static float draw_letters(UiFont font, float size, float blur, float x, float y, float align, SDL_FColor c, const char *text)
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
    SDL_SetTextureColorModFloat(sheet, c.r, c.g, c.b), SDL_SetTextureAlphaModFloat(sheet, c.a * fade);
    pen.y = roundf(pen.y);
    while (*text) {
        const Outline *o = next_letter(font, &text);
        const Glyph *g = glyph(font, o, size, blur);
        const SDL_FRect at = {roundf(pen.x) + g->dx, pen.y + g->dy, g->w, g->h};
        if (g->w && !wipe_by)
            SDL_RenderTexture(to, sheet, &(SDL_FRect){g->x, g->y, g->w, g->h}, &at);
        if (g->w && wipe_by) {
            SDL_Vertex v[4];
            for (int i = 0; i < 4; i++) {
                const int right = i & 1, low = i >> 1;
                v[i] = vertex((P){at.x + right * at.w, at.y + low * at.h}, c, 1);
                v[i].tex_coord = (P){(float)(g->x + right * g->w) / SHEET, (float)(g->y + low * g->h) / SHEET};
            }
            SDL_SetTextureColorModFloat(sheet, 1, 1, 1), SDL_SetTextureAlphaModFloat(sheet, 1);
            SDL_RenderGeometry(to, sheet, v, 4, (int[]){0, 1, 2, 1, 3, 2}, 6);
        }
        pen.x += o->advance * size / 1000 * ui_across;
    }
    return width;
}

float ui_text(UiFont font, float size, float x, float y, float align, SDL_FColor c, const char *text) { return draw_letters(font, size, 0, x, y, align, c, text); }
void ui_glow(UiFont font, float size, float blur, float x, float y, float align, SDL_FColor c, const char *text) { draw_letters(font, size, blur, x, y, align, c, text); }

/* The game's menus. Sizes, colors and steps are taken from pictures of its own screens and from its code. */

#define RGB(r, g, b) {(r) / 255.0f, (g) / 255.0f, (b) / 255.0f, 1}
const SDL_FColor ui_cream = RGB(255, 228, 128), ui_yellow = RGB(249, 210, 47), ui_grey = RGB(190, 190, 190), ui_ink = RGB(46, 34, 4), ui_white = RGB(255, 255, 255);
static const SDL_FColor line_left = RGB(240, 208, 32), line_right = RGB(160, 128, 32), red_high = RGB(80, 0, 0), red_low = RGB(40, 0, 0);

SDL_FColor ui_mixed(SDL_FColor a, SDL_FColor b, float t)
{
    t = SDL_clamp(t, 0, 1);
    return (SDL_FColor){a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t};
}

void ui_box(SDL_FRect r, SDL_FColor a, SDL_FColor b, SDL_FColor c, SDL_FColor d)
{
    const SDL_Vertex v[4] = {vertex(ui_pixel((P){r.x, r.y}), a, 1), vertex(ui_pixel((P){r.x + r.w, r.y}), b, 1),
                             vertex(ui_pixel((P){r.x, r.y + r.h}), c, 1), vertex(ui_pixel((P){r.x + r.w, r.y + r.h}), d, 1)};
    SDL_RenderGeometry(to, NULL, v, 4, (int[]){0, 1, 2, 1, 3, 2}, 6);
}

/* The PS2's picture has two black lines above and below. */
#define BLACK_LINES (2 * 480 / 448.0f)

void ui_gold(bool bottom, float view, float bright)
{
    static const SDL_FColor gold = RGB(195, 175, 38), brown = RGB(155, 95, 33), rim = RGB(240, 194, 6), dark = RGB(0, 0, 0);
    enum { PARTS = 12, POINTS = 2 * PARTS + 2 };        /* many, for the soft edge of a wipe */
    const float thick = 37.5f, thin = 20.35f, notch = 20, at = view / 2 + (bottom ? 72 : 96.5f);       /* the middle of the rim */
    float place[POINTS], edges[POINTS], low[POINTS];
    SDL_FColor c[POINTS];
    P rims[POINTS];
    for (int i = 0; i < POINTS; i++) {
        /* x from the thick end, y from the edge of the screen */
        const float x = i <= PARTS ? at * i / PARTS : at + notch + (view - at - notch) * (i - PARTS - 1) / PARTS;
        const float y = i <= PARTS ? thick : thin;
        place[i] = bottom ? view - x : x, edges[i] = bottom ? 480 - BLACK_LINES : BLACK_LINES, low[i] = bottom ? 480 - y : y;
        c[i] = ui_mixed(dark, ui_mixed(gold, brown, (x - view / 2 + 290) / 590), bright);
        rims[i] = (P){place[i], low[i]};
    }
    ui_band(place, edges, low, c, POINTS);
    ui_stroke(rims, POINTS, false, 2.15f, ui_mixed(dark, rim, (1 + bright) / 2));
}

/* The light: a slanted band that goes from the lower right corner to the upper left one in 4 of its 5 seconds */
static float light(float x, float y, float frames)
{
    const float t = fmodf(frames, 300) / 240;
    return t < 1 ? SDL_max(1 - fabsf(x + y - 3 + 4 * t), 0) : 0;
}

void ui_backdrop(float view, float in, float frames)
{
    static const SDL_FColor slate = RGB(85, 104, 125), net = RGB(166, 164, 162);
    /* An even color, and a shadow that is full at the top and a quarter at the bottom. Both fade in, over black. */
    const SDL_FColor high = ui_mixed((SDL_FColor){0, 0, 0, 1}, slate, in * (1 - in)), low = ui_mixed((SDL_FColor){0, 0, 0, 1}, slate, in * (1 - in / 4));
    const SDL_FColor black = {0, 0, 0, 1};
    ui_box((SDL_FRect){0, 0, view, 480}, black, black, black, black);
    ui_box((SDL_FRect){0, BLACK_LINES, view, 480 - 2 * BLACK_LINES}, high, high, low, low);
    if (frames < 0)
        return;
    within(view, BLACK_LINES, 480 - BLACK_LINES);
    const float down = 480 / 14.0f, half = down / 2;
    const int first = (int)((265 - view / 2) / 40) - 2, last = (int)((265 + view / 2) / 40) + 1;
    for (int column = first; column <= last; column++)
        for (int row = 0; row < 15; row++) {
            /* Half of a hexagon's six sides. The others belong to its neighbours. */
            const float x = view / 2 - 265 + column * 40, y = (row + (column & 1 ? 0.5f : 0)) * down;
            const P p[4] = {{x - 13, y + half}, {x, y}, {x + 27, y}, {x + 40, y + half}};
            SDL_FColor c[4];
            bool any = false;
            for (int i = 0; i < 4; i++) {
                const float dim = 0.75f * SDL_clamp(p[i].y / 480, 0, 1), a = light(p[i].x / view, p[i].y / 480, frames);
                c[i] = (SDL_FColor){net.r * dim, net.g * dim, net.b * dim, a}, any |= a > 0;
            }
            if (any)
                stroke(p, 4, false, 1.1f, c, true);
        }
    within(view, 0, 480);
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

void ui_window(SDL_FRect r)
{
    P p[20];
    int n = rounded(r, 4, p);
    ui_fill(p, n, (SDL_FColor){0, 0, 0, 0.88f});
    ui_stroke(p, n, true, 2, ui_yellow);
}

void ui_plate(SDL_FRect r)
{
    static const SDL_FColor dark = RGB(67, 58, 0), light = RGB(158, 131, 6), edge_dark = RGB(92, 76, 0), edge_light = RGB(184, 142, 4);
    P p[20];
    SDL_FColor c[20];
    const int n = rounded(r, 3, p);
    for (int i = 0; i < n; i++)
        c[i] = ui_mixed(dark, light, (p[i].x - r.x) / r.w);
    fan(p, n, c, true);
    ui_box((SDL_FRect){r.x + 2, r.y, r.w - 3.5f, 2}, edge_dark, edge_light, edge_dark, edge_light);     /* lighter above and on the left */
    ui_box((SDL_FRect){r.x, r.y + 2, 2, r.h - 4}, edge_dark, edge_dark, edge_dark, edge_dark);
}

void ui_label(float size, float x, float y, const char *text)
{
    static const SDL_FColor shade = {0.2f, 0.17f, 0, 0.6f};
    static const float round[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i = 0; i < 4; i++)
        ui_text(UI_SERIF, size, x + round[i][0], y + round[i][1], 0, shade, text);
    ui_text(UI_SERIF, size, x, y, 0, ui_cream, text);
}

/* Between two of these around r, with a color for each */
static void ring(SDL_FRect r, float from, SDL_FColor inner, float till, SDL_FColor outer)
{
    P in[20], out[20];
    SDL_Vertex v[40];
    int index[120], count = 0;
    const int n = rounded((SDL_FRect){r.x - from, r.y - from, r.w + 2 * from, r.h + 2 * from}, 3 + from, in);
    rounded((SDL_FRect){r.x - till, r.y - till, r.w + 2 * till, r.h + 2 * till}, 3 + till, out);
    for (int i = 0; i < n; i++) {
        const int a = i * 2, b = (i + 1) % n * 2, q[6] = {a, a + 1, b, a + 1, b + 1, b};
        v[a] = vertex(ui_pixel(in[i]), inner, 1), v[a + 1] = vertex(ui_pixel(out[i]), outer, 1);
        for (int k = 0; k < 6; k++)
            index[count++] = q[k];
    }
    SDL_RenderGeometry(to, NULL, v, n * 2, index, count);
}

void ui_frame(SDL_FRect r)
{
    static const SDL_FColor green = RGB(29, 243, 122);
    static const float out[] = {-0.6f, 0, 1.6f, 4, 5.5f}, alpha[] = {0, 1, 0.92f, 0.3f, 0};
    for (unsigned i = 0; i + 1 < SDL_arraysize(out); i++)
        ring(r, out[i], ui_faded(green, alpha[i]), out[i + 1], ui_faded(green, alpha[i + 1]));
}

void ui_red(SDL_FRect r)
{
    ui_box(r, red_high, red_high, red_low, red_low);
}

void ui_rule(float x, float y, float width) { ui_box((SDL_FRect){x, y, width, 2}, line_left, line_left, line_left, line_left); }

/* A part of a folder's edge, which gets darker towards the right */
static void folder_line(SDL_FRect folder, float from, float till, float y)
{
    const SDL_FColor a = ui_mixed(line_left, line_right, (from - folder.x) / folder.w), b = ui_mixed(line_left, line_right, (till - folder.x) / folder.w);
    enum { PARTS = 8 };                         /* for a wipe */
    for (int i = 0; i < PARTS; i++) {
        const SDL_FColor c = ui_mixed(a, b, (float)i / PARTS), d = ui_mixed(a, b, (i + 1.0f) / PARTS);
        ui_box((SDL_FRect){from + (till - from) * i / PARTS, y, (till - from) / PARTS, 2.1f}, c, d, c, d);
    }
}

void ui_folder(SDL_FRect r, SDL_FRect gap, bool line_only)
{
    const float side = 2.4f;
    const SDL_FColor inside = {0, 0, 0, 0.75f};
    if (!line_only)
        ui_box(r, inside, inside, inside, inside);
    if (gap.x > r.x)
        folder_line(r, r.x, gap.x + side, r.y);
    folder_line(r, gap.x + gap.w + UI_SLANT, r.x + r.w, r.y);
    if (line_only)
        return;
    folder_line(r, r.x, r.x + r.w, r.y + r.h - 2.1f);
    ui_box((SDL_FRect){r.x, r.y, side, r.h}, line_left, line_left, line_left, line_left);
    ui_box((SDL_FRect){r.x + r.w - side, r.y, side, r.h}, line_right, line_right, line_right, line_right);
}

/* Corners from above left, clockwise */
static void red_shape(const P *p, float red)
{
    const SDL_FColor high = ui_faded(red_high, red), low = ui_faded(red_low, red);
    fan(p, 4, (SDL_FColor[]){high, high, low, low}, true);
}


void ui_tab(SDL_FRect r, float red)
{
    const P p[4] = {{r.x, r.y}, {r.x + r.w, r.y}, {r.x + r.w + UI_SLANT, r.y + r.h}, {r.x, r.y + r.h}};
    ui_fill(p, 4, (SDL_FColor){0, 0, 0, 0.75f});
    red_shape(p, red);
    ui_stroke((P[]){{r.x + 1.2f, r.y + r.h + 1}, {r.x + 1.2f, r.y + 1}, {r.x + r.w, r.y + 1}, {r.x + r.w + UI_SLANT, r.y + r.h + 1}}, 4, false, 2.1f, line_left);
}

void ui_arrow(float x, float y, UiWay way)
{
    P p[20];
    const float w = 9.5f, h = 7.5f, turn[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}}, *d = turn[way];
    const float sx = 5.8f, sy = 4.8f;
    ui_fill(p, rounded((SDL_FRect){x - w, y - h, 2 * w, 2 * h}, 2, p), ui_yellow);
    ui_fill((P[]){{x + d[0] * sx, y + d[1] * sy}, {x + (d[1] - d[0]) * sx, y - (d[0] + d[1]) * sy}, {x - (d[0] + d[1]) * sx, y + (d[0] - d[1]) * sy}}, 3, (SDL_FColor){0, 0, 0, 1});
}

/* Out and back in 40 periods, resting a little at both ends */
float ui_bob(void)
{
    const int t = (int)(ui_ticks() * 0.06f) % 40;
    return SDL_clamp((t < 20 ? t : 39 - t) / 2 - 1, 0, 8) * 480 / 448.0f;
}

void ui_meter(SDL_FRect r, int marks, float part)
{
    static const SDL_FColor green = RGB(110, 255, 80), sea = RGB(90, 180, 165), blue = RGB(70, 105, 255);
    const float step = r.w / marks;
    for (int i = 0; i < marks; i++) {
        const float t = (i + 0.5f) / marks;
        const SDL_FColor c = ui_faded(t < 0.5f ? ui_mixed(green, sea, t * 2) : ui_mixed(sea, blue, t * 2 - 1), t < part ? 1 : 0.18f);
        ui_box((SDL_FRect){r.x + i * step, r.y, step * 0.55f, r.h}, c, c, c, c);
    }
}
