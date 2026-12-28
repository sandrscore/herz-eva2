/* Enhanced lighting (light.h).
 *
 * The rooms' light is painted into their models, so that stays. Missing from it are the shadows of what moves (people
 * only have a round spot under them, Evas nothing), the sun coming in by the windows, and what a hard floor mirrors. There
 * was a soft dark where two things meet too. The owner found it cheap: the painted light has that already. Leave it out.
 *
 * The depth of a pixel and the camera's matrix give its place in the world. Places are relative to the
 * camera, in the game's metres. */
#include "light.h"
#include "desktop_light.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static const Uint32 cast_vert[] = {
#include "cast.vert.inc"
}, cast_frag[] = {
#include "cast.frag.inc"
}, person_frag[] = {
#include "person.frag.inc"
}, light_frag[] = {
#include "light.frag.inc"
}, smooth_frag[] = {
#include "smooth.frag.inc"
}, mirror_frag[] = {
#include "mirror.frag.inc"
}, add_frag[] = {
#include "add.frag.inc"
};

enum { PEOPLE = 16, ACROSS = 4, TILE = 1024, CORNERS = 393216, RUNS = 256, SUN_TILE = 2048, PANES = 8 };
enum { MARK_GIANT = 200, MARK_SHINES = 255 };  /* in light.frag too. A person's is 1 + their number. */
#define DEPTHS 4294967296.0                 /* as in prim.vert */
typedef struct { float x, y, z; } Point;
typedef struct { int kind; Uint32 first, count; int who; } Run;
/* What one lamp sees. Giants are all together, as they shade each other, but twice: once all of them, and
 * once, finer, only as much as the picture shows. */
typedef struct { int kind; Uint32 first, count; float to[16], light[4], size[4], tile[4]; int who; } Person;

static SDL_GPUDevice *device;
static SDL_GPUGraphicsPipeline *casting, *marking, *lighting, *smoothing, *darkening, *mirroring, *adding;
static SDL_GPUSampler *nearest;
static SDL_GPUTexture *shadows, *marks, *light[2], *air[2];     /* air: how much of it is sunlit, for fewer places */
static SDL_GPUTexture *sun_depths, *before, *mirror[2];  /* before: the picture without what the floor mirrors */
static int light_width, light_height;
static SDL_GPUBuffer *buffer;
static SDL_GPUTransferBuffer *transfer;
static Point corners[CORNERS];
static Uint32 corner_count;
static Person people[PEOPLE];
static int person_count;
static Run runs[RUNS];                      /* giants, what shines and the room */
static int run_count;
/* Windows the sun can come in by, in the game's metres. The room's own model makes the exact edges, so these may be a little
 * larger. All but one room have them towards +x. That is south here, so the sun goes from -z in the morning to +z in the evening. */
static const struct { int first, last; float x, z[2], y[2], out; } windows[] = {   /* out: x where outside begins, which casts nothing */
    {1, 6, 3.45f, {-2.46f, -0.78f}, {0.1f, 1.87f}, 3.5f},           /* Misato's: the living room, */
    {1, 6, 3.45f, {-0.36f, 1.32f}, {0.1f, 1.87f}, 3.5f},
    {1, 6, 3.45f, {4.6f, 6.25f}, {0.1f, 1.87f}, 3.5f},              /* Shinji's room */
    {1, 6, 3.56f, {-5.02f, -3.54f}, {0.1f, 1.87f}, 3.5f},           /* and hers */
    {10, 10, 3, {-3, 2.85f}, {1.1f, 2.25f}, 3.4f},                  /* offices */
    {27, 27, 3, {-3, 2.85f}, {1.1f, 2.25f}, 3.4f},
    {12, 12, -2.9f, {-3, 2.85f}, {1.1f, 2.25f}, 3.4f},
    {21, 21, 3.6f, {-4.3f, -0.85f}, {0.95f, 2.35f}, 4.1f},          /* the classroom */
    {21, 21, 3.6f, {-0.2f, 3.2f}, {0.95f, 2.35f}, 4.1f},
    {23, 23, 2.66f, {-5.3f, 3.4f}, {0.1f, 2.4f}, 3.25f},            /* the store */
};
/* Hard floors that mirror: how much, how high they are and where, from and to on x and on z, without the mats on them.
 * Carpets, papers and the street do not. In 26 it is what Unit-01 stands in. */
static const struct { int map; float much, high, hard[4], soft[2][4]; } floors[] = {
    {2, 0.2f, 0, {-8.1f, -1.75f, -2.62f, 3.76f}, {{0}}},  /* Misato's kitchen */
    {7, 0.15f, 0, {-5.33f, -1.75f, -2.62f, 3.53f}, {{0}}},
    {10, 0.22f, 0, {-2.65f, 2.88f, -3, 2.85f}, {{0}}},  /* offices */
    {12, 0.22f, 0, {-2.65f, 2.88f, -3, 2.85f}, {{0}}},
    {27, 0.22f, 0, {-2.65f, 2.88f, -3, 2.85f}, {{0}}},
    {11, 0.4f, 0, {-7.23f, 9, -6.18f, 7.27f}, {{-7.1f, -6.16f, -5.43f, -4.08f}}},  /* the cafeteria */
    {14, 0.35f, 0, {-21.2f, 21.2f, -15.3f, 5.64f}, {{0}}},
    {21, 0.28f, 0, {-6.08f, 3.54f, -12.2f, 3.5f}, {{0}}},  /* the classroom */
    {23, 0.4f, 0, {-3.97f, 2.55f, -7.54f, 3.5f}, {{1.64f, 2.66f, 0.45f, 2.07f}, {-0.31f, 0.31f, 2.24f, 2.86f}}},  /* the store */
    {26, 0.6f, -2.17f, {-54, 54, -61, 37}, {{0}}},
};
static LightRoom room;
static struct { double to[3]; float color[3], rest, haze; int count; double side, out; } sun;     /* rest: how much darker the room is for it */
static double giant_light[4];               /* towards the lamps, by how bright they are. Last: how bright. */
bool light_works;
static bool seen;                           /* a camera */
static double screen[4][4], back[4][4], eye[3];     /* [column][row], like the game's */

static SDL_GPUShader *shader(const Uint32 *code, size_t size, SDL_GPUShaderStage stage, int samplers, int uniforms)
{
    return SDL_CreateGPUShader(device, &(SDL_GPUShaderCreateInfo){
        .code = (const Uint8 *)code, .code_size = size, .entrypoint = "main", .format = SDL_GPU_SHADERFORMAT_SPIRV,
        .stage = stage, .num_samplers = samplers, .num_uniform_buffers = uniforms});
}

static SDL_GPUTexture *texture(SDL_GPUTextureFormat format, SDL_GPUTextureUsageFlags target, int width, int height)
{
    return SDL_CreateGPUTexture(device, &(SDL_GPUTextureCreateInfo){
        .type = SDL_GPU_TEXTURETYPE_2D, .format = format, .usage = target | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        .width = width, .height = height, .layer_count_or_depth = 1, .num_levels = 1});
}

typedef enum { REPLACE, MULTIPLY, COVER } Blend;

static SDL_GPUGraphicsPipeline *pipeline(SDL_GPUShader *vertex, SDL_GPUShader *fragment, bool world, SDL_GPUTextureFormat format, Blend how)
{
    SDL_GPUColorTargetDescription target = {.format = format};
    if (how)                                /* the picture times colour plus alpha, or the colour over it */
        target.blend_state = (SDL_GPUColorTargetBlendState){
            .src_color_blendfactor = how == COVER ? SDL_GPU_BLENDFACTOR_ONE : SDL_GPU_BLENDFACTOR_DST_COLOR, .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO,
            .dst_color_blendfactor = how == COVER ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : SDL_GPU_BLENDFACTOR_SRC_ALPHA, .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
            .color_blend_op = SDL_GPU_BLENDOP_ADD, .alpha_blend_op = SDL_GPU_BLENDOP_ADD, .enable_blend = true};
    bool depth = format == SDL_GPU_TEXTUREFORMAT_INVALID;
    return vertex && fragment ? SDL_CreateGPUGraphicsPipeline(device, &(SDL_GPUGraphicsPipelineCreateInfo){
        .vertex_shader = vertex, .fragment_shader = fragment, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
        .vertex_input_state = {.vertex_buffer_descriptions = &(SDL_GPUVertexBufferDescription){.pitch = sizeof(Point)}, .num_vertex_buffers = world,
                               .vertex_attributes = &(SDL_GPUVertexAttribute){.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3}, .num_vertex_attributes = world},
        .rasterizer_state = {.enable_depth_clip = true},
        .depth_stencil_state = {.compare_op = SDL_GPU_COMPAREOP_LESS, .enable_depth_test = depth, .enable_depth_write = depth},
        .target_info = {.color_target_descriptions = &target, .num_color_targets = !depth,
                        .depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT, .has_depth_stencil_target = depth}}) : NULL;
}

bool light_init(SDL_GPUDevice *on, SDL_GPUShader *whole)
{
    device = on;
    SDL_GPUShader *cast = shader(cast_vert, sizeof(cast_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 1);
    SDL_GPUShader *nothing = shader(cast_frag, sizeof(cast_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 0, 0);
    SDL_GPUShader *person = shader(person_frag, sizeof(person_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
    SDL_GPUShader *lit = shader(light_frag, sizeof(light_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 5, 1);
    SDL_GPUShader *smooth = shader(smooth_frag, sizeof(smooth_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 1);
    SDL_GPUShader *mirrored = shader(mirror_frag, sizeof(mirror_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 1);
    SDL_GPUShader *add = shader(add_frag, sizeof(add_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 3, 1);
    casting = pipeline(cast, nothing, true, SDL_GPU_TEXTUREFORMAT_INVALID, REPLACE);
    marking = pipeline(cast, person, true, SDL_GPU_TEXTUREFORMAT_R8_UNORM, REPLACE);
    lighting = pipeline(whole, lit, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    smoothing = pipeline(whole, smooth, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    darkening = pipeline(whole, smooth, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, MULTIPLY);
    mirroring = pipeline(whole, mirrored, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    adding = pipeline(whole, add, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, COVER);
    SDL_GPUShader *all[] = {cast, nothing, person, lit, smooth, mirrored, add};
    for (int i = 0; i < 7; i++)
        if (all[i])
            SDL_ReleaseGPUShader(device, all[i]);
    nearest = SDL_CreateGPUSampler(device, &(SDL_GPUSamplerCreateInfo){0});
    buffer = SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){SDL_GPU_BUFFERUSAGE_VERTEX, sizeof(corners), 0});
    transfer = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, sizeof(corners), 0});
    return light_works = casting && marking && lighting && smoothing && darkening && mirroring && adding && nearest && buffer && transfer;
}

/* Gauss-Jordan. False if there is none. */
static bool inverse(double to[4][4], const double from[4][4])
{
    double m[4][8];
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 8; c++)
            m[r][c] = c < 4 ? from[c][r] : c - 4 == r;
    for (int c = 0; c < 4; c++) {
        int best = c;
        for (int r = c + 1; r < 4; r++)
            best = fabs(m[r][c]) > fabs(m[best][c]) ? r : best;
        if (!(fabs(m[best][c]) > 1e-12))
            return false;
        for (int k = 0; k < 8; k++) {
            double was = m[c][k];
            m[c][k] = m[best][k], m[best][k] = was;
        }
        for (int k = 7; k >= c; k--)
            m[c][k] /= m[c][c];
        for (int r = 0; r < 4; r++)
            for (int k = 7; r != c && k >= c; k--)
                m[r][k] -= m[r][c] * m[c][k];
    }
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            to[c][r] = m[r][c + 4];
    return true;
}

static void apply(double to[4], const double m[4][4], double x, double y, double z, double w)
{
    for (int r = 0; r < 4; r++)
        to[r] = m[0][r] * x + m[1][r] * y + m[2][r] * z + m[3][r] * w;
}

static double between(double a, double b, double t) { return a + (b - a) * SDL_clamp(t, 0, 1); }

/* The sun at the game's time. Its strength is that of the game's own times of day, so it comes and goes with the
 * room's colours. It never goes above 52 degrees: it is to reach into the room. */
static void sun_at(const LightRoom *r)
{
    const double RISE = 300, SET = 1170, DEGREE = SDL_PI_D / 180;
    memset(&sun, 0, sizeof(sun));
    for (size_t i = 0; i < SDL_arraysize(windows); i++)
        if (r->map >= windows[i].first && r->map <= windows[i].last)
            sun.count++, sun.side = windows[i].x < 0 ? -1 : 1, sun.out = windows[i].out;
    double t = SDL_clamp((r->minute - RISE) / (SET - RISE), 0, 1);
    double up = (14 + 38 * sin(t * SDL_PI_D)) * DEGREE, along = (t * 2 - 1) * 62 * DEGREE;
    double bright = r->level[1] + r->level[2] + r->level[3];
    bright *= SDL_clamp(SDL_min(t, 1 - t) / 0.07, 0, 1);
    if (bright < 0.02)
        sun.count = 0;
    sun.to[0] = sun.side * cos(up) * cos(along), sun.to[1] = sin(up), sun.to[2] = cos(up) * sin(along);
    static const float high[3] = {0.75f, 0.68f, 0.56f}, low[3] = {1, 0.56f, 0.24f};
    for (int i = 0; i < 3; i++)
        sun.color[i] = between(low[i], high[i], (up / DEGREE - 16) / 22) * bright;
    sun.rest = 0.08 * bright, sun.haze = 0.2 * bright;
}

bool light_windows(const LightRoom *r)
{
    for (size_t i = 0; i < SDL_arraysize(windows); i++)
        if (r->map >= windows[i].first && r->map <= windows[i].last)
            return true;
    return false;
}

void light_camera(const float from[4][4], const LightRoom *in)
{
    room = *in;
    sun_at(&room);
    double h[4];
    for (int c = 0; c < 4; c++) {
        for (int r = 0; r < 4; r++)
            screen[c][r] = from[c][r];
        screen[c][0] -= 1792 * screen[c][3], screen[c][1] -= 1824 * screen[c][3];       /* the picture's place on the PS2's screen */
    }
    seen = inverse(back, screen);
    if (!seen)
        return;
    apply(h, back, 0, 0, 1, 0);             /* only the camera itself has distance 0 */
    for (int i = 0; i < 3; i++)
        eye[i] = h[i] / h[3];
}

bool light_wanted(void) { return seen; }
bool light_giants(void) { return giant_light[3] > 0; }
void light_forget(void)
{
    person_count = run_count = 0, corner_count = 0, seen = false;
    memset(giant_light, 0, sizeof(giant_light));
}

/* The lamps' directions by how bright they are */
static double towards(double to[3], const float lamp[7][4])
{
    double all = 0;
    to[0] = to[1] = to[2] = 0;
    for (int i = 0; i < 3; i++) {
        double bright = 0.3 * lamp[3 + i][0] + 0.6 * lamp[3 + i][1] + 0.1 * lamp[3 + i][2];
        if (!(bright > 0.001))
            continue;
        for (int k = 0; k < 3; k++)
            to[k] += lamp[i][k] * bright;
        all += bright;
    }
    return all;
}

/* The game puts lamps low for a good look. A shadow from there would cross the room or the city, so it
 * always falls steeply: from `flattest` to `steepest` across for each metre down. A lamp right above, as in most
 * attack scenes, has no side. Then it is always the same one. */
static void steep(double light[3], const double to[3], double flattest, double steepest)
{
    double x = to[0], z = to[2], up = fabs(to[1]), across = hypot(x, z);
    if (across <= up * 0.02)
        x = 0.9, z = -0.44, across = hypot(x, z), up = 1e9;
    double slope = SDL_clamp(across / SDL_max(up, 1e-9), flattest, steepest);
    light[1] = 1 / sqrt(1 + slope * slope), light[0] = x / across * slope * light[1], light[2] = z / across * slope * light[1];
}

/* Two directions across the light */
static void sides(double u[3], double v[3], const double l[3])
{
    double length = hypot(l[1], l[0]);
    u[0] = l[1] / length, u[1] = -l[0] / length, u[2] = 0;
    v[0] = l[1] * u[2] - l[2] * u[1], v[1] = l[2] * u[0] - l[0] * u[2], v[2] = l[0] * u[1] - l[1] * u[0];
}

typedef struct { double low[3], high[3]; } Room;
static const Room nothing = {{1e9, 1e9, 1e9}, {-1e9, -1e9, -1e9}};

static void widen(Room *room, Point p, const double u[3], const double v[3], const double l[3])
{
    double on[3] = {p.x * u[0] + p.y * u[1] + p.z * u[2], p.x * v[0] + p.y * v[1] + p.z * v[2], -(p.x * l[0] + p.y * l[1] + p.z * l[2])};
    for (int k = 0; k < 3; k++)
        room->low[k] = SDL_min(room->low[k], on[k]), room->high[k] = SDL_max(room->high[k], on[k]);
}

/* From the world to 0..1 in the tile and along the light */
static void look(Person *p, Room room, double edge, const double u[3], const double v[3], const double l[3], double solid)
{
    const double *axis[3] = {u, v, (double[3]){-l[0], -l[1], -l[2]}};
    memset(p->to, 0, sizeof(p->to));
    for (int r = 0; r < 3; r++) {
        double low = room.low[r] - edge, size = room.high[r] + edge - low;
        for (int c = 0; c < 3; c++)
            p->to[c * 4 + r] = axis[r][c] / size;
        p->to[12 + r] = -low / size, p->size[r] = size;
    }
    p->to[15] = 1;
    p->light[0] = l[0], p->light[1] = l[1], p->light[2] = l[2], p->light[3] = SDL_clamp(solid, 0, 1);
    p->size[3] = p->kind == LIGHT_GIANT;
}

void light_model(int which, const float (*corner)[4], int count, const unsigned short (*triangle)[3], int triangles, const float lamp[7][4])
{
    static Point at[8192];
    int kind = which & 255, who = which >> 8;
    if (!seen || count > 8192 || corner_count + triangles * 3 > CORNERS || triangles < 1 || (kind == LIGHT_PERSON ? person_count == PEOPLE : run_count == RUNS))
        return;
    for (int i = 0; i < count; i++) {
        double h[4];
        apply(h, back, corner[i][0] - 1792 * (double)corner[i][3], corner[i][1] - 1824 * (double)corner[i][3], corner[i][2], corner[i][3]);
        at[i] = (Point){h[0] - eye[0], h[1] - eye[1], h[2] - eye[2]};
    }
    Uint32 first = corner_count;
    for (int i = 0; i < triangles; i++) {
        for (int k = 0; k < 3; k++) {
            if (triangle[i][k] >= count) {
                corner_count = first;
                return;
            }
            corners[corner_count++] = at[triangle[i][k]];
        }
        const Point *c = &corners[corner_count - 3];
        if (kind == LIGHT_ROOM && (c[0].x + eye[0]) * sun.side > sun.out && (c[1].x + eye[0]) * sun.side > sun.out && (c[2].x + eye[0]) * sun.side > sun.out)
            corner_count -= 3;
    }
    if (corner_count == first)
        return;
    if (kind == LIGHT_ROOM || kind == LIGHT_PART) {
        runs[run_count++] = (Run){kind, first, corner_count - first, who};
        return;
    }
    double to[3], l[3], u[3], v[3], bright = towards(to, lamp);
    if (kind == LIGHT_PERSON) {
        steep(l, to, 0.35, 0.55);
        sides(u, v, l);
    }
    Room room = nothing;
    for (Uint32 i = first; i < corner_count; i++)
        widen(&room, corners[i], kind == LIGHT_PERSON ? u : (double[3]){1}, kind == LIGHT_PERSON ? v : (double[3]){0, 1}, kind == LIGHT_PERSON ? l : (double[3]){0, 0, 1});
    double most = kind == LIGHT_SHINES ? 1e6 : kind == LIGHT_GIANT ? 200 : 50;
    if (!(room.high[0] - room.low[0] < most) || !(room.high[1] - room.low[1] < most) || !(room.high[2] - room.low[2] < most)) {
        corner_count = first;               /* no pose yet */
        return;
    }
    if (kind == LIGHT_PERSON) {
        Person *p = &people[person_count++];
        p->kind = kind, p->who = who, p->first = first, p->count = corner_count - first;
        look(p, room, 0.4, u, v, l, lamp[6][0]);    /* 0.4: room for soft edges */
        return;
    }
    runs[run_count++] = (Run){kind, first, corner_count - first, 0};
    if (kind == LIGHT_GIANT) {              /* large parts count for more */
        for (int k = 0; k < 3; k++)
            giant_light[k] += to[k] * triangles;
        giant_light[3] += bright * triangles;
    }
}

/* Once all giants are known. `wide` and `tall`: the picture in PS2 pixels. */
static void giants_look(double wide, double tall, int margin)
{
    double l[3], u[3], v[3];
    if (person_count > PEOPLE / 2 || giant_light[3] <= 0)
        return;
    steep(l, giant_light, 0.45, 1.2);
    sides(u, v, l);
    Room all = nothing, near = nothing;
    for (int i = 0; i < run_count; i++)
        for (Uint32 c = runs[i].first; runs[i].kind == LIGHT_GIANT && c < runs[i].first + runs[i].count; c++) {
            double h[4];
            Point p = corners[c];
            widen(&all, p, u, v, l);
            apply(h, screen, p.x + eye[0], p.y + eye[1], p.z + eye[2], 1);
            if (h[3] > 0 && h[0] > -margin * h[3] && h[0] < (wide - margin) * h[3] && h[1] > 0 && h[1] < tall * h[3])
                widen(&near, p, u, v, l);
        }
    if (near.low[0] > near.high[0])         /* none in the picture: they may still shade it */
        near = all;
    near.low[2] = all.low[2], near.high[2] = all.high[2];
    for (int i = 0; i < 2; i++) {
        Person *p = &people[person_count++];
        *p = (Person){.kind = LIGHT_GIANT};
        look(p, i ? all : near, 0.3, u, v, l, 1);
    }
}

/* The windows as the sun sees them, and all that is behind them */
static void sun_look(Person *p, float pane[PANES][4], float wall[PANES][4])
{
    double u[3], v[3];
    Room seen_by = nothing;
    int n = 0;
    sides(u, v, sun.to);
    for (size_t i = 0; i < SDL_arraysize(windows); i++) {
        if (room.map < windows[i].first || room.map > windows[i].last)
            continue;
        float x = windows[i].x - eye[0];
        for (int k = 0; k < 4; k++)
            widen(&seen_by, (Point){x, windows[i].y[k >> 1] - eye[1], windows[i].z[k & 1] - eye[2]}, u, v, sun.to);
        for (int k = 0; k < 2; k++)
            pane[n][k] = windows[i].z[k] - eye[2], pane[n][2 + k] = windows[i].y[k] - eye[1];
        wall[n++][0] = x;
    }
    seen_by.low[2] -= 0.6, seen_by.high[2] += 12;
    *p = (Person){.kind = LIGHT_ROOM};
    look(p, seen_by, 0.1, u, v, sun.to, 1);
}

/* The corners that make one */
static void draw_corners(SDL_GPURenderPass *pass, int kind, const Person *p)
{
    if (kind == LIGHT_PERSON)
        SDL_DrawGPUPrimitives(pass, p->count, 1, p->first, 0);
    for (int i = 0; kind != LIGHT_PERSON && i < run_count; i++)
        if (runs[i].kind == kind)
            SDL_DrawGPUPrimitives(pass, runs[i].count, 1, runs[i].first, 0);
}

static void fail(const char *what) { fprintf(stderr, "Lighting: %s: %s\n", what, SDL_GetError()); }

static SDL_GPURenderPass *begin(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *to, bool keep, SDL_GPUGraphicsPipeline *with)
{
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){
        .texture = to, .load_op = keep ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE}, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, with);
    return pass;
}

static void read_from(SDL_GPURenderPass *pass, int count, SDL_GPUTexture *a, SDL_GPUTexture *b, SDL_GPUTexture *c, SDL_GPUTexture *d)
{
    SDL_BindGPUFragmentSamplers(pass, 0, (SDL_GPUTextureSamplerBinding[]){{a, nearest}, {b, nearest}, {c, nearest}, {d, nearest}, {sun_depths, nearest}}, count);
}

/* How many pixels across have one place in air */
static int places(int scale) { return (scale + 1) / 2; }

/* To be called before the picture's commands are begun. A texture made between them can lose what they draw. */
void light_prepare(int width, int height, int scale)
{
    int part = places(scale);
    if (width != light_width || height != light_height) {
        SDL_GPUTexture *old[] = {marks, light[0], light[1], air[0], air[1], before, mirror[0], mirror[1]};
        for (int i = 0; i < 8; i++)
            if (old[i])
                SDL_ReleaseGPUTexture(device, old[i]);
        marks = texture(SDL_GPU_TEXTUREFORMAT_R8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, width, height);
        for (int i = 0; i < 2; i++)
            light[i] = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, width, height),
            air[i] = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, (width + part - 1) / part, (height + part - 1) / part),
            mirror[i] = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, (width + part - 1) / part, (height + part - 1) / part);
        before = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, width, height);
        light_width = width, light_height = height;
        if (!marks || !light[0] || !light[1] || !air[0] || !air[1] || !before || !mirror[0] || !mirror[1])
            fail("pictures");
    }
    if (!shadows)                           /* it is large, so only once it is needed */
        shadows = texture(SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, TILE * ACROSS, TILE * (PEOPLE / ACROSS)),
        sun_depths = texture(SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, SUN_TILE, SUN_TILE);
}

void light_draw(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *color, SDL_GPUTexture *depth, int width, int height, int scale, int margin)
{
    int part = places(scale);
    if (!marks || !light[0] || !light[1] || !air[0] || !air[1] || !before || !mirror[0] || !mirror[1] || !shadows || !sun_depths)
        return;
    double wide = width / (double)scale, tall = height / (double)scale;
    giants_look(wide, tall, margin);
    /* Giants take the lower half, 2048 each. */
    for (int i = 0, giants = 0; i < person_count; i++) {
        bool giant = people[i].kind == LIGHT_GIANT;
        float tile[4] = {giant ? giants++ * TILE * 2 : i % ACROSS * TILE, giant ? TILE * 2 : i / ACROSS * TILE, giant ? TILE * 2 : TILE};
        memcpy(people[i].tile, tile, sizeof(tile));
    }
    if (corner_count) {
        void *to = SDL_MapGPUTransferBuffer(device, transfer, true);
        if (!to) {
            fail("people");
            return;
        }
        memcpy(to, corners, corner_count * sizeof(Point));
        SDL_UnmapGPUTransferBuffer(device, transfer);
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands);
        SDL_UploadToGPUBuffer(copy, &(SDL_GPUTransferBufferLocation){transfer, 0}, &(SDL_GPUBufferRegion){buffer, 0, corner_count * sizeof(Point)}, true);
        SDL_EndGPUCopyPass(copy);
    }

    /* The models as the lamps see them, each in a tile */
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, NULL, 0, &(SDL_GPUDepthStencilTargetInfo){
        .texture = shadows, .clear_depth = 1, .load_op = SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE});
    SDL_BindGPUGraphicsPipeline(pass, casting);
    SDL_BindGPUVertexBuffers(pass, 0, &(SDL_GPUBufferBinding){buffer, 0}, 1);
    for (int i = 0; i < person_count; i++) {
        float to[16];
        for (int c = 0; c < 4; c++) {       /* from 0..1 to the card's -1..1 with y up */
            const float *f = &people[i].to[c * 4];
            to[c * 4] = f[0] * 2 - f[3], to[c * 4 + 1] = f[3] - f[1] * 2, to[c * 4 + 2] = f[2], to[c * 4 + 3] = f[3];
        }
        const float *tile = people[i].tile;
        SDL_SetGPUViewport(pass, &(SDL_GPUViewport){tile[0], tile[1], tile[2], tile[2], 0, 1});
        SDL_SetGPUScissor(pass, &(SDL_Rect){tile[0], tile[1], tile[2], tile[2]});
        SDL_PushGPUVertexUniformData(commands, 0, to, sizeof(to));
        draw_corners(pass, people[i].kind, &people[i]);
    }
    SDL_EndGPURenderPass(pass);

    /* The room and the people as the sun sees them through the windows */
    Person by_sun = {0};
    float pane[PANES][4] = {0}, wall[PANES][4] = {0};
    if (sun.count)
        sun_look(&by_sun, pane, wall);
    pass = SDL_BeginGPURenderPass(commands, NULL, 0, &(SDL_GPUDepthStencilTargetInfo){
        .texture = sun_depths, .clear_depth = 1, .load_op = SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE});
    if (sun.count) {
        float to[16];
        for (int c = 0; c < 4; c++) {
            const float *f = &by_sun.to[c * 4];
            to[c * 4] = f[0] * 2 - f[3], to[c * 4 + 1] = f[3] - f[1] * 2, to[c * 4 + 2] = f[2], to[c * 4 + 3] = f[3];
        }
        SDL_BindGPUGraphicsPipeline(pass, casting);
        SDL_BindGPUVertexBuffers(pass, 0, &(SDL_GPUBufferBinding){buffer, 0}, 1);
        SDL_PushGPUVertexUniformData(commands, 0, to, sizeof(to));
        draw_corners(pass, LIGHT_ROOM, NULL);
        for (int i = 0; i < person_count; i++)
            draw_corners(pass, people[i].kind, &people[i]);
    }
    SDL_EndGPURenderPass(pass);

    /* Which pixels are what. A person's own shadow does not fall on them. */
    float to[16], from[16];
    for (int c = 0; c < 4; c++) {
        double m[4];
        if (c < 3)
            memcpy(m, screen[c], sizeof(m));
        else
            apply(m, screen, eye[0], eye[1], eye[2], 1);
        to[c * 4] = (m[0] + (margin + 0.5 / scale) * m[3]) * 2 / wide - m[3];
        to[c * 4 + 1] = m[3] - (m[1] + 0.5 / scale * m[3]) * 2 / tall;
        to[c * 4 + 2] = m[2] / DEPTHS, to[c * 4 + 3] = m[3];
        for (int r = 0; r < 4; r++)
            from[c * 4 + r] = back[c][r] - (r < 3 ? eye[r] * back[c][3] : 0);
    }
    pass = begin(commands, marks, false, marking);
    SDL_BindGPUVertexBuffers(pass, 0, &(SDL_GPUBufferBinding){buffer, 0}, 1);
    read_from(pass, 1, depth, NULL, NULL, NULL);
    SDL_PushGPUVertexUniformData(commands, 0, to, sizeof(to));
    for (int i = -2; i < person_count; i++) {
        int kind = i == -2 ? LIGHT_SHINES : i == -1 ? LIGHT_GIANT : LIGHT_PERSON;
        if (i >= 0 && people[i].kind != LIGHT_PERSON)
            continue;
        SDL_PushGPUFragmentUniformData(commands, 0, (float[4]){(i == -2 ? MARK_SHINES : i == -1 ? MARK_GIANT : i + 1) / 255.0f}, 16);
        draw_corners(pass, kind, &people[SDL_max(i, 0)]);
        for (int k = 0; i >= 0 && k < run_count; k++)
            if (runs[k].kind == LIGHT_PART && runs[k].who == people[i].who)
                SDL_DrawGPUPrimitives(pass, runs[k].count, 1, runs[k].first, 0);
    }
    SDL_EndGPURenderPass(pass);

    struct { float back[16], view[4], person_to[PEOPLE][16], lamp[PEOPLE][4], size[PEOPLE][4], tile[PEOPLE][4]; int part[4]; float sun_to[16], sun[4], sun_size[4], pane[PANES][4], wall[PANES][4]; } state = {0};
    double f[3], across[3], ff = 0, fx = 0, xx = 0;
    for (int i = 0; i < 3; i++)
        f[i] = screen[i][3], ff += f[i] * f[i], fx += f[i] * screen[i][0];
    for (int i = 0; i < 3; i++)
        across[i] = screen[i][0] - f[i] * fx / ff, xx += across[i] * across[i];
    memcpy(state.back, from, sizeof(from));
    state.view[0] = scale, state.view[1] = margin, state.view[2] = sqrt(xx / ff) * scale, state.view[3] = person_count;
    for (int i = 0; i < person_count; i++) {
        memcpy(state.person_to[i], people[i].to, sizeof(people[i].to));
        memcpy(state.lamp[i], people[i].light, 16);
        memcpy(state.size[i], people[i].size, 16);
        memcpy(state.tile[i], people[i].tile, 16);
    }
    /* First the sunlit air for fewer places, evened out, then everything for every pixel */
    state.part[0] = part;
    if (sun.count) {
        memcpy(state.sun_to, by_sun.to, sizeof(state.sun_to)), memcpy(state.sun_size, by_sun.size, 12);
        memcpy(state.pane, pane, sizeof(pane)), memcpy(state.wall, wall, sizeof(wall));
        for (int i = 0; i < 3; i++)
            state.sun[i] = sun.to[i];
        state.sun[3] = sun.count, state.sun_size[3] = sun.haze;
    }
    struct { int way[4], part[4]; float sun[4]; } even_out = {.sun = {sun.color[0], sun.color[1], sun.color[2], sun.rest}};
    if (!sun.count)
        memset(even_out.sun, 0, sizeof(even_out.sun));
    for (int i = part > 1 && sun.count ? 0 : 3; i < 4; i++) {
        bool even = i == 1 || i == 2;
        pass = begin(commands, i == 3 ? light[0] : air[i & 1], false, even ? smoothing : lighting);
        if (even)
            read_from(pass, 2, air[i == 2], depth, NULL, NULL);
        else
            read_from(pass, 5, depth, marks, shadows, i == 3 ? air[0] : marks);
        state.part[1] = i == 0;
        if (even) {
            memcpy(even_out.way, (int[4]){i == 1, i == 2, 0, 2}, 16), even_out.part[0] = part;
            SDL_PushGPUFragmentUniformData(commands, 0, &even_out, sizeof(even_out));
        } else
            SDL_PushGPUFragmentUniformData(commands, 0, &state, sizeof(state));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }
    for (int i = 0; i < 2; i++) {
        pass = begin(commands, i ? color : light[1], i, i ? darkening : smoothing);
        read_from(pass, 2, light[i], depth, NULL, NULL);
        memcpy(even_out.way, (int[4]){!i, i, i, scale}, 16), even_out.part[0] = 1;
        SDL_PushGPUFragmentUniformData(commands, 0, &even_out, sizeof(even_out));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }

    /* What the floor mirrors, and the sunlit air */
    struct { float back[16], to[16], view[4], hard[4], soft[2][4]; int part[4]; float haze[4]; } look_up = {.view = {scale, margin}, .part = {part}};
    memcpy(look_up.back, from, sizeof(from)), memcpy(look_up.to, to, sizeof(to));
    for (size_t i = 0; i < SDL_arraysize(floors); i++)
        if (floors[i].map == room.map) {
            look_up.view[2] = floors[i].high - eye[1], look_up.view[3] = floors[i].much, look_up.part[1] = 1;
            for (int k = 0; k < 4; k++) {
                look_up.hard[k] = floors[i].hard[k] - eye[k & 2];
                look_up.soft[0][k] = floors[i].soft[0][k] - eye[k & 2], look_up.soft[1][k] = floors[i].soft[1][k] - eye[k & 2];
            }
        }
    bool mirrors = look_up.part[1];
    if (mirrors) {
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands);
        SDL_CopyGPUTextureToTexture(copy, &(SDL_GPUTextureLocation){.texture = color}, &(SDL_GPUTextureLocation){.texture = before}, width, height, 1, false);
        SDL_EndGPUCopyPass(copy);
        for (int i = 0; i < 3; i++) {
            pass = begin(commands, mirror[i & 1], false, i ? smoothing : mirroring);
            read_from(pass, 2, i ? mirror[i == 2] : depth, i ? depth : before, NULL, NULL);
            memcpy(even_out.way, (int[4]){i == 1, i == 2, 0, 3}, 16), even_out.part[0] = part;
            i ? SDL_PushGPUFragmentUniformData(commands, 0, &even_out, sizeof(even_out)) : SDL_PushGPUFragmentUniformData(commands, 0, &look_up, sizeof(look_up));
            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
            SDL_EndGPURenderPass(pass);
        }
    }
    if (mirrors || sun.count) {
        for (int i = 0; i < 3; i++)
            look_up.haze[i] = sun.count ? sun.color[i] * sun.haze : 0;
        pass = begin(commands, color, true, adding);
        read_from(pass, 3, light[1], depth, mirror[0], NULL);
        SDL_PushGPUFragmentUniformData(commands, 0, &look_up, sizeof(look_up));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }
}
