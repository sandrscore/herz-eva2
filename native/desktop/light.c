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
#include <emmintrin.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static const Uint32 cast_vert[] = {
#include "cast.vert.inc"
}, cast_frag[] = {
#include "cast.frag.inc"
}, person_frag[] = {
#include "person.frag.inc"
}, turn_vert[] = {
#include "turn.vert.inc"
}, turn_frag[] = {
#include "turn.frag.inc"
}, light_frag[] = {
#include "light.frag.inc"
}, rough_frag[] = {
#include "rough.frag.inc"
}, darken_frag[] = {
#include "darken.frag.inc"
}, smooth_frag[] = {
#include "smooth.frag.inc"
}, mirror_frag[] = {
#include "mirror.frag.inc"
}, probes_frag[] = {
#include "probes.frag.inc"
}, indirect_frag[] = {
#include "indirect.frag.inc"
}, add_frag[] = {
#include "add.frag.inc"
};

enum { PEOPLE = 16, ACROSS = 4, TILE = 1024, CORNERS = 393216, RUNS = 256, SUN_TILE = 2048, PANES = 8, MODELS = 1024 };
enum { MARK_GIANT = 200, MARK_SHINES = 255 };  /* in light.frag too. A person's is 1 + their number. */
#define DEPTHS 4294967296.0                 /* as in prim.vert */
typedef struct { float x, y, z; } Point;
typedef struct { int kind; Uint32 first, count; int who; } Run;
/* What one lamp sees. Giants are all together, as they shade each other, but twice: once all of them, and
 * once, finer, only as much as the picture shows. */
typedef struct { int kind; Uint32 first, count; float to[16], light[4], size[4], tile[4]; int who; } Person;

static SDL_GPUDevice *device;
static SDL_GPUGraphicsPipeline *casting, *marking, *lighting, *roughing, *smoothing, *smoothing_rest, *darkening, *mirroring, *adding, *finishing;
static SDL_GPUGraphicsPipeline *probing, *indirect, *turning;
static SDL_GPUTexture *probes;
static SDL_GPUSampler *nearest, *linear;
static SDL_GPUTexture *shadows, *marks, *light[2], *rough, *air[2], *done, *rough_done;     /* rough: the light for fewer places. air: that evened out. done: which pixels have theirs */
static SDL_GPUTexture *sun_depths, *before, *mirror[2];  /* before: the picture without what the floor mirrors, if Advanced */
static int light_width, light_height;
static SDL_GPUBuffer *buffer;
static SDL_GPUTransferBuffer *transfer;
static Point corners[CORNERS];
static Sint8 facings[CORNERS][4];           /* the giants' */
static SDL_GPUBuffer *facing_buffer;
static SDL_GPUTransferBuffer *facing_transfer;
static Uint32 corner_count;
static Person people[PEOPLE];
static int person_count;
static Run runs[RUNS];                      /* giants, what shines and the room */
static int run_count;
/* What the game sent for a picture. The above is made from the last one, or for a picture in between from the last two. */
typedef struct { int kind, who, shape, before; Uint32 first, count; float lamp[7][4]; } Model;     /* shape: how many corners it has. before: in `past`, or -1 */
typedef struct {
    Point corners[CORNERS];                 /* from its eye */
    Sint8 facings[CORNERS][4];
    Model models[MODELS];
    Uint32 corner_count;
    int model_count;
    LightRoom room;
    bool seen;                              /* a camera */
    double screen[4][4], back[4][4], eye[3];
} Scene;
static Scene scenes[3], *making = &scenes[0], *now = &scenes[1], *past = &scenes[2];
static bool steady;                         /* the camera did not jump between those two */
static bool sampled;                        /* `probes` are of this step. They keep to the room, so all its pictures can use them. */
static Uint32 step;                         /* counts them */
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
/* Hard floors that mirror: how bright the walls are beside them, of 100, how much they mirror, how high they are and where, from
 * and to on x and on z, without the mats on them. Carpets, papers and the street do not. In 26 it is what Unit-01 stands in. */
static const struct { int map, wall; float much, high, hard[4], soft[2][4]; } floors[] = {
    {2, 55, 0.2f, 0, {-8.1f, -1.75f, -2.62f, 3.76f}, {{0}}},  /* Misato's kitchen */
    {7, 55, 0.15f, 0, {-5.33f, -1.75f, -2.62f, 3.53f}, {{0}}},
    {10, 65, 0.22f, 0, {-2.65f, 2.88f, -3, 2.85f}, {{0}}},  /* offices */
    {12, 65, 0.22f, 0, {-2.65f, 2.88f, -3, 2.85f}, {{0}}},
    {27, 65, 0.22f, 0, {-2.65f, 2.88f, -3, 2.85f}, {{0}}},
    {11, 55, 0.4f, 0, {-7.23f, 9, -6.18f, 7.27f}, {{-7.1f, -6.16f, -5.43f, -4.08f}}},  /* the cafeteria */
    {14, 90, 0.35f, 0, {-21.2f, 21.2f, -15.3f, 5.64f}, {{0}}},
    {21, 70, 0.28f, 0, {-6.08f, 3.54f, -12.2f, 3.5f}, {{0}}},  /* the classroom */
    {23, 85, 0.4f, 0, {-3.97f, 2.55f, -7.54f, 3.5f}, {{1.64f, 2.66f, 0.45f, 2.07f}, {-0.31f, 0.31f, 2.24f, 2.86f}}},  /* the store */
    {26, 40, 0.6f, -2.17f, {-54, 54, -61, 37}, {{0}}},
};
/* What shines in a room at all hours, but lights nothing in the game: a corner of it, its two sides and its colour. It shines to
 * where their cross product points. This comes on top of the painted light. Furniture and people keep a ceiling's off what is
 * below them. The store and the food in the cafeteria have such light painted in. */
static const struct { int map; bool ceiling; float at[3], u[3], v[3], color[3]; } panels[] = {
    {10, true, {-2.65f, 2.5f, -3}, {5.4f, 0, 0}, {0, 0, 5.84f}, {0.38f, 0.42f, 0.42f}},      /* the offices' ceiling */
    {27, true, {-2.65f, 2.5f, -3}, {5.4f, 0, 0}, {0, 0, 5.84f}, {0.38f, 0.42f, 0.42f}},
    {12, true, {-2.65f, 2.5f, -3}, {5.4f, 0, 0}, {0, 0, 5.84f}, {0.38f, 0.42f, 0.42f}},
    {14, false, {-2.45f, 0.8f, 3.37f}, {0, 0.9f, 0}, {7, 0, 0}, {0.8f, 0.84f, 0.88f}},      /* the drink machines */
};
/* Fridges and drink machines with lamps of their own, in Advanced: the box around their lit goods, the way they face, how much
 * brighter they get, how much they light the room, how far, and their colour. What lies on the plane `frame` along the way they
 * face (casing, door frames) shines only by `rim`. */
static const struct { int first, last; float low[3], high[3], face[3], frame, rim, bright, spill, reach, color[3]; } glows[] = {
    {14, 15, {-2.42f, 0.98f, 3.36f}, {4.53f, 1.87f, 3.51f}, {0, 0, -1}, -3.4f, 0, 0.25f, 1.6f, 4, {0.92f, 1, 1.06f}},
    {23, 23, {-3.83f, 0.05f, -5.42f}, {1.22f, 1.86f, -5.27f}, {0, 0, 1}, -5.3f, 0.45f, 0.55f, 1.3f, 3.5f, {0.9f, 1, 1.08f}},     /* the drinks */
    {23, 23, {-4.2f, 0.39f, -4.18f}, {-3.85f, 1.86f, 1.87f}, {1, 0, 0}, 99, 0, 0.12f, 0.5f, 2.2f, {1, 0.99f, 0.95f}},      /* the open case */
};
static LightRoom room;
static struct { double to[3]; float color[3], haze, daylight; int count; double side, out; } sun;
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

typedef enum { REPLACE, MULTIPLY, COVER, SETTLE, REST } Blend;       /* SETTLE: into two pictures, and REST: all that this left out */
enum { FLAT, WORLD, TURNED };               /* what the corners have: nothing, a place, and which way they face */

static SDL_GPUGraphicsPipeline *pipeline(SDL_GPUShader *vertex, SDL_GPUShader *fragment, int corner, SDL_GPUTextureFormat format, Blend how)
{
    SDL_GPUColorTargetDescription target[2] = {{.format = format}, {.format = format}};
    bool once = how == SETTLE || how == REST;
    if (how == MULTIPLY || how == COVER)    /* the picture times colour plus alpha, or the colour over it */
        target[0].blend_state = (SDL_GPUColorTargetBlendState){
            .src_color_blendfactor = how == COVER ? SDL_GPU_BLENDFACTOR_ONE : SDL_GPU_BLENDFACTOR_DST_COLOR, .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO,
            .dst_color_blendfactor = how == COVER ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : SDL_GPU_BLENDFACTOR_SRC_ALPHA, .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
            .color_blend_op = SDL_GPU_BLENDOP_ADD, .alpha_blend_op = SDL_GPU_BLENDOP_ADD, .enable_blend = true};
    bool depth = format == SDL_GPU_TEXTUREFORMAT_INVALID;
    return vertex && fragment ? SDL_CreateGPUGraphicsPipeline(device, &(SDL_GPUGraphicsPipelineCreateInfo){
        .vertex_shader = vertex, .fragment_shader = fragment, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
        .vertex_input_state = {.vertex_buffer_descriptions = (SDL_GPUVertexBufferDescription[]){{.pitch = sizeof(Point)}, {.slot = 1, .pitch = 4}}, .num_vertex_buffers = corner,
                               .vertex_attributes = (SDL_GPUVertexAttribute[]){{.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3},
                                   {.location = 1, .buffer_slot = 1, .format = SDL_GPU_VERTEXELEMENTFORMAT_BYTE4_NORM}}, .num_vertex_attributes = corner},
        .rasterizer_state = {.enable_depth_clip = true},
        .depth_stencil_state = {.compare_op = SDL_GPU_COMPAREOP_LESS, .enable_depth_test = depth || once, .enable_depth_write = depth || how == SETTLE},
        .target_info = {.color_target_descriptions = target, .num_color_targets = depth ? 0 : how == SETTLE ? 2 : 1,
                        .depth_stencil_format = depth ? SDL_GPU_TEXTUREFORMAT_D32_FLOAT : SDL_GPU_TEXTUREFORMAT_D16_UNORM, .has_depth_stencil_target = depth || once}}) : NULL;
}

bool light_init(SDL_GPUDevice *on, SDL_GPUShader *whole)
{
    device = on;
    SDL_GPUShader *cast = shader(cast_vert, sizeof(cast_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 1);
    SDL_GPUShader *nothing = shader(cast_frag, sizeof(cast_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 0, 0);
    SDL_GPUShader *person = shader(person_frag, sizeof(person_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
    SDL_GPUShader *lit = shader(light_frag, sizeof(light_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 6, 1);
    SDL_GPUShader *near = shader(rough_frag, sizeof(rough_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 4, 1);
    SDL_GPUShader *darken = shader(darken_frag, sizeof(darken_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
    SDL_GPUShader *smooth = shader(smooth_frag, sizeof(smooth_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 1);
    SDL_GPUShader *mirrored = shader(mirror_frag, sizeof(mirror_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 1);
    SDL_GPUShader *add = shader(add_frag, sizeof(add_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 4, 1);
    casting = pipeline(cast, nothing, WORLD, SDL_GPU_TEXTUREFORMAT_INVALID, REPLACE);
    marking = pipeline(cast, person, WORLD, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    SDL_GPUShader *turn = shader(turn_vert, sizeof(turn_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 1);
    SDL_GPUShader *turned = shader(turn_frag, sizeof(turn_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
    turning = pipeline(turn, turned, TURNED, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    lighting = pipeline(whole, lit, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REST);
    roughing = pipeline(whole, near, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SETTLE);
    smoothing_rest = pipeline(whole, smooth, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REST);
    smoothing = pipeline(whole, smooth, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    darkening = pipeline(whole, darken, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, MULTIPLY);
    mirroring = pipeline(whole, mirrored, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    adding = pipeline(whole, add, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, COVER);
    finishing = pipeline(whole, add, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    SDL_GPUShader *grid = shader(probes_frag, sizeof(probes_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 1);
    SDL_GPUShader *fill = shader(indirect_frag, sizeof(indirect_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 5, 1);
    probing = pipeline(whole, grid, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    indirect = pipeline(whole, fill, false, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, REPLACE);
    linear = SDL_CreateGPUSampler(device, &(SDL_GPUSamplerCreateInfo){.min_filter = SDL_GPU_FILTER_LINEAR, .mag_filter = SDL_GPU_FILTER_LINEAR,
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE, .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE});
    probes = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, 64, 64 * 12);
    if (!probing || !indirect || !linear || !probes)
        fprintf(stderr, "Advanced lighting unavailable: %s\n", SDL_GetError());
    SDL_GPUShader *all[] = {cast, nothing, person, lit, near, smooth, darken, mirrored, add, grid, fill, turn, turned};
    for (size_t i = 0; i < SDL_arraysize(all); i++)
        if (all[i])
            SDL_ReleaseGPUShader(device, all[i]);
    nearest = SDL_CreateGPUSampler(device, &(SDL_GPUSamplerCreateInfo){0});
    buffer = SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){SDL_GPU_BUFFERUSAGE_VERTEX, sizeof(corners), 0});
    transfer = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, sizeof(corners), 0});
    facing_buffer = SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){SDL_GPU_BUFFERUSAGE_VERTEX, sizeof(facings), 0});
    facing_transfer = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, sizeof(facings), 0});
    return light_works = facing_buffer && facing_transfer && casting && marking && turning && lighting && roughing && smoothing && smoothing_rest && darkening && mirroring && adding && finishing && nearest && buffer && transfer;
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

/* The same without the last one, two at a time, for the thousands of corners of a room */
typedef struct { __m128d xy[4], z[4]; } Way;
static inline void turn(double to[4], const Way *m, const float from[4])
{
    __m128d xy = _mm_setzero_pd(), z = xy;
    for (int c = 0; c < 4; c++) {
        __m128d by = _mm_set1_pd(from[c]);
        xy = _mm_add_pd(xy, _mm_mul_pd(m->xy[c], by)), z = _mm_add_sd(z, _mm_mul_sd(m->z[c], by));
    }
    _mm_storeu_pd(to, xy), _mm_storeu_pd(to + 2, z);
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
    sun.haze = 0.2 * bright;
    sun.daylight = SDL_clamp(bright, 0, 1);
}

/* High openings for diffuse daylight, and the ceiling fixture when lit.
 * Coordinates are in map space. The fourth component scales the source. */
static const struct {
    float opening[4], ceiling[4], second[4];
} sources[] = {
    [1] = {{2.9, 2.1, -0.55, 0.85}, {0.7, 2.35, -0.5, 1}, {0}},
    [2] = {{-2.45, 2.05, -0.6, 1}, {-4, 2.35, -0.77, 1}, {-6.45, 2.25, 0.65, 0.58}},
    [3] = {{3, 2.05, 5.42, 0.95}, {0.7, 2.35, 5.1, 1}, {0}},
    [4] = {{-2.05, 2.1, 4.65, 0.95}, {-2.45, 2.35, 5.4, 1}, {0}},
    [5] = {{3, 2.05, 5.42, 0.95}, {0.7, 2.35, 5.1, 1}, {0}},
    [6] = {{2.95, 2.05, -4.3, 1}, {0.7, 2.35, -4.25, 1}, {0}},
    [7] = {{-3.35, 2.15, 1.55, 1}, {-3.75, 2.35, 2.6, 1}, {0}},
    [9] = {{0}, {-2, 3, -7, 1}, {2, 3, -10, 1}},
    [11] = {{0}, {-1.5, 2.9, 1.6, 1}, {3.5, 2.9, 1.6, 1}},
    [14] = {{0}, {-1.9, 2.7, 1.9, 1}, {2.2, 2.7, 1.9, 1}},
    [15] = {{0}, {-1.9, 2.7, 1.9, 1}, {2.2, 2.7, 1.9, 1}},
    [19] = {{1, 2.1, 2.2, 1}, {1, 2.35, -0.6, 1}, {0}},
    [20] = {{-1.5, 2.1, -1.4, 0.85}, {-1.7, 2.35, -3, 1}, {0}},
    [21] = {{3, 2.45, 1.5, 0.9}, {-1.4, 2.9, 1.5, 1}, {-1.4, 2.9, -3, 1}},
    [23] = {{0}, {-1.4, 2.8, 1, 1}, {-1.4, 2.8, -3.6, 1}},
};

bool light_windows(const LightRoom *r)
{
    for (size_t i = 0; i < SDL_arraysize(windows); i++)
        if (r->map >= windows[i].first && r->map <= windows[i].last)
            return true;
    return r->advanced && (unsigned)r->map < SDL_arraysize(sources) && sources[r->map].ceiling[3] > 0;
}

/* Where the camera is: only that has distance 0. */
static bool find_eye(double eye[3], double back[4][4], const double screen[4][4])
{
    double h[4];
    if (!inverse(back, screen))
        return false;
    apply(h, back, 0, 0, 1, 0);
    for (int i = 0; i < 3; i++)
        eye[i] = h[i] / h[3];
    return true;
}

void light_camera(const float from[4][4], const LightRoom *in)
{
    Scene *s = making;
    s->room = *in;
    for (int c = 0; c < 4; c++) {
        for (int r = 0; r < 4; r++)
            s->screen[c][r] = from[c][r];
        s->screen[c][0] -= 1792 * s->screen[c][3], s->screen[c][1] -= 1824 * s->screen[c][3];       /* the picture's place on the PS2's screen */
    }
    s->seen = find_eye(s->eye, s->back, s->screen);
}

bool light_wanted(void) { return seen; }
bool light_giants(void) { return giant_light[3] > 0; }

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

/* Direct sunlight has its own shadow map. The room's diffuse light comes from overhead. */
static const double room_light[3] = {0, 1, 0};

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

/* Thin frames travel along the store's glass front. They cast direct
 * shadows, but are too narrow to sample as diffuse occluders. */
enum { STORE_FRAME = -1 };
static bool on_door_track(Uint32 first)
{
    for (Uint32 i = first; i < corner_count; i++) {
        const Point p = corners[i];
        double z = p.z + eye[2];
        if (fabs(p.x + eye[0] - 2.66) > 0.04 || z < -0.45 || z > 3 || p.y + eye[1] > 2.05)
            return false;
    }
    return true;
}

void light_model(int which, const float (*corner)[4], const float (*facing)[4], int count, const unsigned short (*triangle)[3], int triangles, const float lamp[7][4])
{
    static Point at[8192];
    static Sint8 turned[8192][4];
    Scene *s = making;
    if (!s->seen || count > 8192 || s->corner_count + triangles * 3 > CORNERS || triangles < 1 || s->model_count == MODELS)
        return;
    double back[4][4];
    memcpy(back, s->back, sizeof(back));
    Way way;
    for (int r = 0; r < 4; r++)             /* the picture's place on the PS2's screen */
        back[3][r] -= 1792 * back[0][r] + 1824 * back[1][r];
    for (int c = 0; c < 4; c++)
        way.xy[c] = _mm_loadu_pd(back[c]), way.z[c] = _mm_load_sd(&back[c][2]);
    for (int i = 0; i < count; i++) {
        double h[4];
        turn(h, &way, corner[i]);
        at[i] = (Point){h[0] - s->eye[0], h[1] - s->eye[1], h[2] - s->eye[2]};
        if (!facing)
            continue;
        turn(h, &way, facing[i]);
        double length = sqrt(h[0] * h[0] + h[1] * h[1] + h[2] * h[2]);
        for (int k = 0; k < 3; k++)
            turned[i][k] = length > 0 ? lrint(h[k] / length * 127) : 0;
    }
    Uint32 first = s->corner_count;
    for (int i = 0; i < triangles; i++)
        for (int k = 0; k < 3; k++) {
            if (triangle[i][k] >= count) {
                s->corner_count = first;
                return;
            }
            if (facing)
                memcpy(s->facings[s->corner_count], turned[triangle[i][k]], 4);
            s->corners[s->corner_count++] = at[triangle[i][k]];
        }
    Model *m = &s->models[s->model_count++];
    *m = (Model){.kind = which & 255, .who = which >> 8, .shape = count, .before = -1, .first = first, .count = s->corner_count - first};
    memcpy(m->lamp, lamp, sizeof(m->lamp));
}

/* `part` of the way from where it was, if it moves, to where it is */
static void add_model(const Model *m, float part)
{
    int kind = m->kind, who = m->who;
    const float (*lamp)[4] = m->lamp;
    if (corner_count + m->count > CORNERS || (kind == LIGHT_PERSON ? person_count == PEOPLE : run_count == RUNS))
        return;
    Uint32 first = corner_count;
    const Point *is = now->corners + m->first, *was = m->before >= 0 ? past->corners + past->models[m->before].first : NULL;
    float by[3], by_was[3];                 /* both from the eye of this picture */
    for (int k = 0; k < 3; k++)
        by[k] = now->eye[k] - eye[k], by_was[k] = past->eye[k] - eye[k];
    memcpy(facings[first], now->facings[m->first], m->count * sizeof(facings[0]));
    if (part == 1) {
        memcpy(corners + first, is, m->count * sizeof(Point));
    } else {
        for (Uint32 i = 0; i < m->count; i++) {
            Point p = {is[i].x + by[0], is[i].y + by[1], is[i].z + by[2]};
            if (was) {
                Point q = was[i];
                p.x += (q.x + by_was[0] - p.x) * (1 - part), p.y += (q.y + by_was[1] - p.y) * (1 - part), p.z += (q.z + by_was[2] - p.z) * (1 - part);
            }
            corners[first + i] = p;
        }
    }
    corner_count += m->count;
    if (kind == LIGHT_ROOM && sun.side) {   /* what is outside the windows goes. A room's models have no facings. */
        corner_count = first;
        for (Uint32 i = first; i < first + m->count; i += 3) {
            const Point *c = &corners[i];
            if ((c[0].x + eye[0]) * sun.side > sun.out && (c[1].x + eye[0]) * sun.side > sun.out && (c[2].x + eye[0]) * sun.side > sun.out)
                continue;
            if (corner_count != i)
                memmove(&corners[corner_count], c, 3 * sizeof(Point));
            corner_count += 3;
        }
    }
    if (corner_count == first)
        return;
    if (kind == LIGHT_ROOM || kind == LIGHT_PART) {
        if (kind == LIGHT_ROOM && room.map == 23 && on_door_track(first))
            kind = STORE_FRAME;
        runs[run_count++] = (Run){kind, first, corner_count - first, who};
        return;
    }
    double to[3], l[3], u[3], v[3], bright = towards(to, lamp);
    if (kind == LIGHT_PERSON) {
        memcpy(l, room_light, sizeof(l));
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
            giant_light[k] += to[k] * (m->count / 3);
        giant_light[3] += bright * (m->count / 3);
    }
}

void light_between(float part)
{
    person_count = run_count = 0, corner_count = 0, seen = now->seen;
    memset(giant_light, 0, sizeof(giant_light));
    if (!seen)
        return;
    room = now->room;
    sun_at(&room);
    if (!steady || !past->seen)
        part = 1;
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++)
            screen[c][r] = past->screen[c][r] + (now->screen[c][r] - past->screen[c][r]) * part;
    if (part == 1 || !find_eye(eye, back, screen))
        memcpy(screen, now->screen, sizeof(screen)), memcpy(back, now->back, sizeof(back)), memcpy(eye, now->eye, sizeof(eye)), part = 1;
    for (int i = 0; i < now->model_count; i++)
        add_model(&now->models[i], part);
}

/* The same models come in the same order. */
static void find_before(void)
{
    int at = 0;
    for (int i = 0; i < now->model_count; i++) {
        Model *m = &now->models[i];
        for (int k = 0; k < past->model_count; k++, at++) {
            const Model *p = &past->models[at %= past->model_count];
            if (p->kind == m->kind && p->who == m->who && p->shape == m->shape && p->count == m->count) {
                m->before = at++;
                break;
            }
        }
    }
}

void light_next(bool is_steady)
{
    Scene *last = now->seen ? past : now;       /* a picture without a camera is no step */
    if (now->seen)
        past = now;
    now = making, making = last;
    making->seen = false, making->corner_count = 0, making->model_count = 0;
    steady = is_steady;
    sampled = false, step++;
    if (steady)
        find_before();
    light_between(1);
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
    if (room.map == 23) {
        /* Include the pavement and passing people. Keep the projection fixed
         * as people cross the door, even when the street is empty. */
        for (int k = 0; k < 8; k++)
            widen(&seen_by, (Point){(k & 1 ? 9 : 2.66) - eye[0], (k & 2 ? 2 : 0) - eye[1],
                                    (k & 4 ? 7 : -9) - eye[2]}, u, v, sun.to);
        wall[0][1] = sun.daylight;
        wall[0][2] = -eye[1];
    }
    seen_by.low[2] -= 0.6, seen_by.high[2] += 12;
    *p = (Person){.kind = LIGHT_ROOM};
    look(p, seen_by, 0.1, u, v, sun.to, 1);
}

/* A room as its ceiling sees it */
static void ceiling_look(Person *p, const float at[3], const float u[3], const float v[3])
{
    const double up[3] = {0, 1, 0};
    double across[3], along[3];
    Room seen_by = nothing;
    sides(across, along, up);
    for (int k = 0; k < 8; k++)
        widen(&seen_by, (Point){at[0] + (k & 1) * u[0] - eye[0], (k & 4 ? 0 : 2.15) - eye[1], at[2] + (k >> 1 & 1) * v[2] - eye[2]}, across, along, up);
    *p = (Person){.kind = LIGHT_ROOM};
    look(p, seen_by, 0.02, across, along, up, 1);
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

/* Into one or two pictures. Whoever writes to `settled` keeps all that comes later out of these pixels. */
static SDL_GPURenderPass *settle(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *to, SDL_GPUTexture *also, SDL_GPUTexture *settled, bool first)
{
    return SDL_BeginGPURenderPass(commands, (SDL_GPUColorTargetInfo[]){
        {.texture = to, .load_op = first ? SDL_GPU_LOADOP_DONT_CARE : SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE},
        {.texture = also, .load_op = SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE}}, also ? 2 : 1,
        &(SDL_GPUDepthStencilTargetInfo){.texture = settled, .clear_depth = 1, .load_op = first ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE});
}

/* Takes the grain out along one axis. With `settled`, only for the pixels that are not. The other picture has those already. */
static void even_out(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *from, SDL_GPUTexture *depth, SDL_GPUTexture *to, SDL_GPUTexture *settled, bool down, int part, int resolution)
{
    SDL_GPURenderPass *pass = settled ? settle(commands, to, NULL, settled, false) : begin(commands, to, false, smoothing);
    if (settled)
        SDL_BindGPUGraphicsPipeline(pass, smoothing_rest);
    read_from(pass, 2, from, depth, NULL, NULL);
    SDL_PushGPUFragmentUniformData(commands, 0, (int[4]){!down, down, part, resolution}, 16);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

/* Advanced lighting. The probe grid stays fixed in room coordinates.
 * Its height map uses the bottom right of the shadow atlas, next to the offices' ceiling map. */
typedef struct {
    float above_to[16], sun_to[16], origin[4], sun[4], pane[PANES][4], wall[PANES][4], lamp[2][4];
    int count[4];
    float view[5][4];
} Grid;

static void set_source(float lamp[4], const float at[4], float power)
{
    for (int i = 0; i < 3; i++)
        lamp[i] = at[i] - eye[i];
    lamp[3] = at[3] * power;
}

static bool set_grid(Grid *g)
{
    if (!room.advanced || !probing || !indirect || !linear || !probes || person_count > PEOPLE / 2 || light_giants())
        return false;
    if (room.map == 26)
        return true;  /* The cage uses the pool and catwalk heights directly. */
    if (!light_windows(&room))
        return false;
    bool flat = room.map >= 1 && room.map <= 6;
    float x = flat ? -8.4f : -6.4f, z = room.map == 23 ? -8 : -6.4f;
    float spacing = 0.2f;
    if (room.map == 9)
        z = -17, spacing = 0.27f;
    if (room.map == 11)
        x = z = -9, spacing = 0.29f;
    if (room.map == 21)
        z = -12.5f, spacing = 0.26f;
    memcpy(g->origin, (float[4]){x - eye[0], -eye[1], z - eye[2], spacing}, 16);
    for (size_t i = 0; i < SDL_arraysize(windows); i++) {
        if (room.map < windows[i].first || room.map > windows[i].last)
            continue;
        if (g->count[0] >= PANES - flat)
            return false;
        int j = g->count[0]++;
        for (int k = 0; k < 2; k++)
            g->pane[j][k] = windows[i].z[k] - eye[2], g->pane[j][k + 2] = windows[i].y[k] - eye[1];
        g->wall[j][0] = windows[i].x - eye[0], g->wall[j][1] = sun.side;
    }
    /* The storefront spans nearly nine metres, including two sliding doors. */
    g->count[1] = room.map == 23 ? 9 : 3;
    /* Keep the shadow origins fixed while the game fades the lights.
     * The second tile can hold either an opening or an auxiliary bulb.
     * Fade the weaker one out before reusing its tile. */
    if ((unsigned)room.map < SDL_arraysize(sources)) {
        float power = room.map == 23 ? 1 : room.level[4];
        float sky = sources[room.map].opening[3] > 0 ? sun.daylight : 0;
        float extra = sources[room.map].second[3] > 0 ? power : 0;
        set_source(g->lamp[0], sources[room.map].ceiling, power);
        if (sky > extra)
            set_source(g->lamp[1], sources[room.map].opening, sky - extra);
        else
            set_source(g->lamp[1], sources[room.map].second, extra - sky);
    }
    if (!flat)
        return true;

    /* The sliding doorway carries diffuse daylight from the living room into the kitchen. */
    int j = g->count[0]++;
    memcpy(g->pane[j], (float[4]){-1.32 - eye[2], 0.12 - eye[2], 0.1 - eye[1], 1.95 - eye[1]}, 16);
    memcpy(g->wall[j], (float[4]){-1.48 - eye[0], 1, 1}, 16);
    return true;
}

static void draw_overhead(SDL_GPURenderPass *pass, SDL_GPUCommandBuffer *commands, const Person *top, int x)
{
    float to[16];
    for (int c = 0; c < 4; c++) {
        const float *f = top->to + c * 4;
        to[c * 4] = f[0] * 2 - f[3], to[c * 4 + 1] = f[3] - f[1] * 2, to[c * 4 + 2] = f[2], to[c * 4 + 3] = f[3];
    }
    SDL_SetGPUViewport(pass, &(SDL_GPUViewport){x, TILE * 2, TILE * 2, TILE * 2, 0, 1});
    SDL_SetGPUScissor(pass, &(SDL_Rect){x, TILE * 2, TILE * 2, TILE * 2});
    SDL_PushGPUVertexUniformData(commands, 0, to, sizeof(to));
    draw_corners(pass, LIGHT_ROOM, NULL);
    for (int i = 0; i < person_count; i++)
        draw_corners(pass, people[i].kind, &people[i]);
}

/* Perspective from each ceiling light. The two 1024 tiles share the lower
 * left quarter with the office ceiling, which the apartment never uses.
 * Looking down, w is the drop from the lamp. Leave 12 cm for the fixture. */
static void draw_lamp(SDL_GPURenderPass *pass, SDL_GPUCommandBuffer *commands, const float lamp[4], int i)
{
    float to[16] = {
        0.5f, 0, 0, 0,
        0, 0, -1, -1,
        0, -0.5f, 0, 0,
        -0.5f * lamp[0], 0.5f * lamp[2], lamp[1] - 0.12f, lamp[1]
    };
    SDL_SetGPUViewport(pass, &(SDL_GPUViewport){i * TILE, 2 * TILE, TILE, TILE, 0, 1});
    SDL_SetGPUScissor(pass, &(SDL_Rect){i * TILE, 2 * TILE, TILE, TILE});
    SDL_PushGPUVertexUniformData(commands, 0, to, sizeof(to));
    draw_corners(pass, LIGHT_ROOM, NULL);
    if (room.map == 23)
        draw_corners(pass, STORE_FRAME, NULL);
    for (int j = 0; j < person_count; j++)
        draw_corners(pass, people[j].kind, &people[j]);
}

/* Only what the camera sees is worked out, and AROUND metres more. True if it has moved out of that. The planes stay until then,
 * so whatever is seen is always as new as the rest. */
static bool look_around(Grid *g, double wide, double tall, int margin)
{
    static const double AROUND = 1.2, FAR = 16;
    static double planes[5][4];
    double at[5][3];
    bool out = false;
    for (int i = 0; i < 5; i++) {           /* the eye, and far away in the corners of the picture */
        double h[4];
        apply(h, back, i & 1 ? wide - margin : -margin, i & 2 ? tall : 0, 1000, 1);
        double to[3] = {h[0] / h[3] - eye[0], h[1] / h[3] - eye[1], h[2] / h[3] - eye[2]};
        double length = sqrt(to[0] * to[0] + to[1] * to[1] + to[2] * to[2]);
        for (int k = 0; k < 3; k++)
            at[i][k] = eye[k] + (i < 4 ? to[k] / length * FAR : 0);
        for (int p = 0; p < 5; p++)
            out |= !(planes[p][0] * at[i][0] + planes[p][1] * at[i][1] + planes[p][2] * at[i][2] + planes[p][3] >= 0);
    }
    if (out || !planes[4][3])
        for (int p = 0; p < 5; p++) {
            double *to = planes[p], length = 0;
            for (int c = 0; c < 4; c++) {
                const double *m = screen[c];
                to[c] = p == 0 ? m[0] + margin * m[3] : p == 1 ? (wide - margin) * m[3] - m[0] : p == 2 ? m[1] : p == 3 ? tall * m[3] - m[1] : m[3];
                length += c < 3 ? to[c] * to[c] : 0;
            }
            for (int c = 0; c < 4; c++)
                to[c] /= sqrt(length);
            to[3] += AROUND;
        }
    for (int p = 0; p < 5; p++) {
        for (int k = 0; k < 4; k++)
            g->view[p][k] = planes[p][k];
        g->view[p][3] = planes[p][0] * eye[0] + planes[p][1] * eye[1] + planes[p][2] * eye[2] + planes[p][3];
    }
    return out;
}

static void sample_grid(SDL_GPUCommandBuffer *commands, Grid *g, const Person *by_sun, double wide, double tall, int margin)
{
    if (sun.count) {
        memcpy(g->sun_to, by_sun->to, sizeof(g->sun_to));
        memcpy(g->sun, (float[4]){sun.to[0], sun.to[1], sun.to[2], by_sun->size[2]}, 16);
    }
    /* The room's light changes slowly, so two of the twelve slices are enough for a step. All are needed in another room and
     * while lamps go on or off, or the light would change in stripes. A few steps without a picture are no pause. */
    static float power[2];
    static int map = -1;
    static Uint32 last, part;
    bool all = map != room.map || step - last > 4;
    all |= look_around(g, wide, tall, margin);
    for (int i = 0; i < 2; i++)
        all |= fabsf(g->lamp[i][3] - power[i]) > 0.002f, power[i] = g->lamp[i][3];
    map = room.map, last = step, part++;
    SDL_GPURenderPass *pass = begin(commands, probes, !all, probing);
    if (!all)
        SDL_SetGPUScissor(pass, &(SDL_Rect){0, part % 6 * 128, 64, 128});
    read_from(pass, 2, shadows, sun_depths, NULL, NULL);
    SDL_PushGPUFragmentUniformData(commands, 0, g, sizeof(*g));
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

static void illuminate(SDL_GPUCommandBuffer *commands, Grid *g, const float from[16],
                       int scale, int margin, SDL_GPUTexture *color, SDL_GPUTexture *depth)
{
    struct { float back[16], view[4], origin[4], lamp[2][4], bounce[4], eye[4], pane[2][4], sun_dir[4], mood[4], glow[2][4][4]; } state = {
        .mood = {room.level[1], room.level[2], room.level[3], room.map},
        .eye = {eye[0], eye[1], eye[2], g->wall[0][0]},
        .view = {scale, margin, sun.side, sun.daylight},
        .sun_dir = {sun.to[0], sun.to[1], sun.to[2], g->wall[0][0]},
        .bounce = {sun.color[0] * 1.6f, sun.color[1] * 1.2f, sun.color[2] * 0.85f}};
    if (room.map == 1 || room.map == 2)
        memcpy(state.pane, g->pane, sizeof(state.pane));
    memcpy(state.back, from, sizeof(state.back));
    memcpy(state.origin, g->origin, sizeof(state.origin));
    memcpy(state.lamp, g->lamp, sizeof(state.lamp));
    for (size_t i = 0, n = 0; i < SDL_arraysize(glows) && n < SDL_arraysize(state.glow); i++) {
        if (room.map < glows[i].first || room.map > glows[i].last)
            continue;
        float (*to)[4] = state.glow[n++];
        for (int k = 0; k < 3; k++) {
            to[0][k] = glows[i].low[k] - eye[k], to[1][k] = glows[i].high[k] - eye[k];
            to[2][k] = glows[i].face[k], to[3][k] = glows[i].color[k] * glows[i].spill;
        }
        to[0][3] = glows[i].bright, to[1][3] = glows[i].rim, to[3][3] = glows[i].reach;
        to[2][3] = glows[i].frame - (eye[0] * glows[i].face[0] + eye[2] * glows[i].face[2]);
    }
    SDL_GPURenderPass *pass = begin(commands, before, false, indirect);
    read_from(pass, 3, color, depth, marks, NULL);
    SDL_BindGPUFragmentSamplers(pass, 3, (SDL_GPUTextureSamplerBinding[]){{probes, linear}, {light[0], nearest}}, 2);
    SDL_PushGPUFragmentUniformData(commands, 0, &state, sizeof(state));
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

/* How many pixels across have one place in air */
static int places(int scale) { return scale < 2 ? 1 : SDL_max((scale + 1) / 2, 2); }

/* To be called before the picture's commands are begun. A texture made between them can lose what they draw. */
void light_prepare(int width, int height, int scale)
{
    int part = places(scale);
    if (width != light_width || height != light_height) {
        SDL_GPUTexture *old[] = {marks, light[0], light[1], rough, done, rough_done, air[0], air[1], before, mirror[0], mirror[1]};
        for (size_t i = 0; i < SDL_arraysize(old); i++)
            if (old[i])
                SDL_ReleaseGPUTexture(device, old[i]);
        marks = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, width, height);
        for (int i = 0; i < 2; i++)
            light[i] = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, width, height),
            air[i] = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, (width + part - 1) / part, (height + part - 1) / part),
            mirror[i] = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, (width + part - 1) / part, (height + part - 1) / part);
        rough = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, (width + part - 1) / part, (height + part - 1) / part);
        done = texture(SDL_GPU_TEXTUREFORMAT_D16_UNORM, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, width, height);
        rough_done = texture(SDL_GPU_TEXTUREFORMAT_D16_UNORM, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, (width + part - 1) / part, (height + part - 1) / part);
        before = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, width, height);
        light_width = width, light_height = height;
        if (!marks || !light[0] || !light[1] || !rough || !done || !rough_done || !air[0] || !air[1] || !before || !mirror[0] || !mirror[1])
            fail("pictures");
    }
    if (!shadows)                           /* it is large, so only once it is needed */
        shadows = texture(SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, TILE * ACROSS, TILE * (PEOPLE / ACROSS)),
        sun_depths = texture(SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, SUN_TILE, SUN_TILE);
}

void light_draw(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *color, SDL_GPUTexture *depth, int width, int height, int scale, int margin)
{
    int part = places(scale);
    if (!marks || !light[0] || !light[1] || !rough || !done || !rough_done || !air[0] || !air[1] || !before || !mirror[0] || !mirror[1] || !shadows || !sun_depths)
        return;
    double wide = width / (double)scale, tall = height / (double)scale;
    giants_look(wide, tall, margin);
    /* Giants take the lower half, 2048 each. */
    for (int i = 0, giants = 0; i < person_count; i++) {
        bool giant = people[i].kind == LIGHT_GIANT;
        float tile[4] = {giant ? giants++ * TILE * 2 : i % ACROSS * TILE, giant ? TILE * 2 : i / ACROSS * TILE, giant ? TILE * 2 : TILE, 1e9f};
        for (Uint32 c = people[i].first; !giant && c < people[i].first + people[i].count; c++)
            tile[3] = SDL_min(tile[3], corners[c].y);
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
        if (light_giants()) {
            to = SDL_MapGPUTransferBuffer(device, facing_transfer, true);
            if (!to) {
                fail("giants");
                return;
            }
            memcpy(to, facings, corner_count * sizeof(*facings));
            SDL_UnmapGPUTransferBuffer(device, facing_transfer);
        }
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands);
        SDL_UploadToGPUBuffer(copy, &(SDL_GPUTransferBufferLocation){transfer, 0}, &(SDL_GPUBufferRegion){buffer, 0, corner_count * sizeof(Point)}, true);
        if (light_giants())
            SDL_UploadToGPUBuffer(copy, &(SDL_GPUTransferBufferLocation){facing_transfer, 0}, &(SDL_GPUBufferRegion){facing_buffer, 0, corner_count * sizeof(*facings)}, true);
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
        /* For diffuse light keep the surface nearest the floor, so a shoulder cannot hide a foot. */
        if (people[i].kind == LIGHT_PERSON)
            for (int c = 0; c < 4; c++)
                to[c * 4 + 2] = to[c * 4 + 3] - to[c * 4 + 2];
        const float *tile = people[i].tile;
        SDL_SetGPUViewport(pass, &(SDL_GPUViewport){tile[0], tile[1], tile[2], tile[2], 0, 1});
        SDL_SetGPUScissor(pass, &(SDL_Rect){tile[0], tile[1], tile[2], tile[2]});
        SDL_PushGPUVertexUniformData(commands, 0, to, sizeof(to));
        draw_corners(pass, people[i].kind, &people[i]);
    }
    Grid grid = {0};
    bool advanced = set_grid(&grid);
    if (advanced && room.map != 26) {
        float span = 64 * grid.origin[3];
        Person top;
        ceiling_look(&top, (float[3]){grid.origin[0] + eye[0], 0, grid.origin[2] + eye[2]},
                     (float[3]){span}, (float[3]){0, 0, span});
        memcpy(grid.above_to, top.to, sizeof(top.to));
        if (!sampled)
            draw_overhead(pass, commands, &top, TILE * 2);
        for (int i = 0; i < 2; i++)
            if (grid.lamp[i][3] > 0)
                draw_lamp(pass, commands, grid.lamp[i], i);
    }
    bool fixtures = advanced && (grid.lamp[0][3] > 0 || grid.lamp[1][3] > 0);
    int panel = -1;
    for (size_t i = 0; i < SDL_arraysize(panels); i++)
        if (panels[i].map == room.map && !fixtures)
            panel = i;
    Person above = {0};
    bool ceiling = panel >= 0 && panels[panel].ceiling && person_count <= PEOPLE / 2;       /* the lower half is free */
    if (ceiling) {
        ceiling_look(&above, panels[panel].at, panels[panel].u, panels[panel].v);
        draw_overhead(pass, commands, &above, 0);
    }
    SDL_EndGPURenderPass(pass);

    /* The room and the people as the sun sees them through the windows */
    Person by_sun = {0};
    float pane[PANES][4] = {0}, wall[PANES][4] = {0};
    if (sun.count)
        sun_look(&by_sun, pane, wall);
    /* A door rail or a passing person can briefly cover a whole bounce
     * sample. Gather the store's indirect light from the stationary room,
     * then add the moving casters to the same depth map for direct sun. */
    bool split = advanced && room.map == 23 && sun.count;
    for (int layer = 0; layer <= split; layer++) {
        pass = SDL_BeginGPURenderPass(commands, NULL, 0, &(SDL_GPUDepthStencilTargetInfo){
            .texture = sun_depths, .clear_depth = 1, .load_op = layer ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR,
            .store_op = SDL_GPU_STOREOP_STORE});
        if (sun.count) {
            float to[16];
            for (int c = 0; c < 4; c++) {
                const float *f = &by_sun.to[c * 4];
                to[c * 4] = f[0] * 2 - f[3], to[c * 4 + 1] = f[3] - f[1] * 2, to[c * 4 + 2] = f[2], to[c * 4 + 3] = f[3];
            }
            SDL_BindGPUGraphicsPipeline(pass, casting);
            SDL_BindGPUVertexBuffers(pass, 0, &(SDL_GPUBufferBinding){buffer, 0}, 1);
            SDL_PushGPUVertexUniformData(commands, 0, to, sizeof(to));
            if (!layer)
                draw_corners(pass, LIGHT_ROOM, NULL);
            if (!split || layer) {
                if (room.map == 23)
                    draw_corners(pass, STORE_FRAME, NULL);
                for (int i = 0; i < person_count; i++)
                    draw_corners(pass, people[i].kind, &people[i]);
            }
        }
        SDL_EndGPURenderPass(pass);
        if (advanced && !layer && room.map != 26 && !sampled)
            sample_grid(commands, &grid, &by_sun, wide, tall, margin), sampled = true;
    }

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
        if (i == -1 && light_giants()) {
            SDL_BindGPUGraphicsPipeline(pass, turning);
            SDL_BindGPUVertexBuffers(pass, 0, (SDL_GPUBufferBinding[]){{buffer, 0}, {facing_buffer, 0}}, 2);
        } else if (i != -1)
            SDL_BindGPUGraphicsPipeline(pass, marking);
        SDL_PushGPUFragmentUniformData(commands, 0, (float[4]){(i == -2 ? MARK_SHINES : i == -1 ? MARK_GIANT : i + 1) / 255.0f}, 16);
        draw_corners(pass, kind, &people[SDL_max(i, 0)]);
        for (int k = 0; i >= 0 && k < run_count; k++)
            if (runs[k].kind == LIGHT_PART && runs[k].who == people[i].who)
                SDL_DrawGPUPrimitives(pass, runs[k].count, 1, runs[k].first, 0);
    }
    SDL_EndGPURenderPass(pass);

    struct { float back[16], view[4], person_to[PEOPLE][16], lamp[PEOPLE][4], size[PEOPLE][4], tile[PEOPLE][4]; int part[4]; float sun_to[16], sun[4], sun_size[4], pane[PANES][4], wall[PANES][4], above_to[16], above[4], panel[3][4]; } state = {0};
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
    /* First the light for fewer places, evened out, then for every pixel, most of which are between those */
    state.part[0] = part;
    if (sun.count) {
        memcpy(state.sun_to, by_sun.to, sizeof(state.sun_to)), memcpy(state.sun_size, by_sun.size, 12);
        memcpy(state.pane, pane, sizeof(pane)), memcpy(state.wall, wall, sizeof(wall));
        for (int i = 0; i < 3; i++)
            state.sun[i] = sun.to[i];
        state.sun[3] = sun.count, state.sun_size[3] = sun.haze;
    }
    struct { float sun[4], panel[4]; } colors = {.sun = {sun.color[0], sun.color[1], sun.color[2]}};
    /* Advanced combines the direct sun and ceiling visibility with the probes.
     * Keep those channels as coverage until then. Offices retain their own panel. */
    state.part[2] = advanced;
    if (fixtures) {
        state.part[3] = 1;
        memcpy(state.panel, grid.lamp, sizeof(grid.lamp));
    }
    if (!sun.count)
        memset(colors.sun, 0, sizeof(colors.sun));
    if (panel >= 0) {
        for (int i = 0; i < 3; i++) {
            state.panel[0][i] = panels[panel].at[i] - eye[i], state.panel[1][i] = panels[panel].u[i], state.panel[2][i] = panels[panel].v[i];
            colors.panel[i] = panels[panel].color[i];
        }
        state.panel[0][3] = 1;
    }
    if (ceiling) {
        memcpy(state.above_to, above.to, sizeof(state.above_to));
        memcpy(state.above, (float[4]){above.size[0], above.size[1], above.size[2], 1}, 16);
    }
    for (int last = part == 1; last < 2; last++) {
        for (int i = 0; last && part > 1 && i < 2; i++)
            even_out(commands, i ? air[1] : rough, depth, air[1 - i], NULL, i, part, 2);
        pass = settle(commands, last ? light[0] : rough, last && part > 1 ? light[1] : NULL, last ? done : rough_done, true);
        if (last && part > 1) {
            SDL_BindGPUGraphicsPipeline(pass, roughing);
            read_from(pass, 4, depth, marks, air[0], color);
            SDL_PushGPUFragmentUniformData(commands, 0, (int[4]){part, !advanced, panel >= 0, SDL_max(scale * 2 / 3, 1)}, 16);
            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
            SDL_EndGPURenderPass(pass);
            pass = settle(commands, light[0], NULL, done, false);
        }
        SDL_BindGPUGraphicsPipeline(pass, lighting);
        read_from(pass, 5, depth, marks, shadows, last && part > 1 ? air[0] : marks);
        SDL_BindGPUFragmentSamplers(pass, 5, &(SDL_GPUTextureSamplerBinding){color, nearest}, 1);
        state.part[1] = !last;
        SDL_PushGPUFragmentUniformData(commands, 0, &state, sizeof(state));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }
    for (int i = 0; i < 2; i++)
        even_out(commands, light[i], depth, light[1 - i], done, i, 1, scale);
    if (!advanced) {
        pass = begin(commands, color, true, darkening);
        read_from(pass, 1, light[0], NULL, NULL, NULL);
        SDL_PushGPUFragmentUniformData(commands, 0, &colors, sizeof(colors));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }

    /* What the floor mirrors, and the sunlit air */
    struct { float back[16], to[16], view[4], hard[4], soft[2][4]; int part[4]; float haze[4]; } look_up = {.view = {scale, margin}, .part = {part}};
    memcpy(look_up.back, from, sizeof(from)), memcpy(look_up.to, to, sizeof(to));
    for (size_t i = 0; i < SDL_arraysize(floors); i++)
        if (floors[i].map == room.map) {
            look_up.view[2] = floors[i].high - eye[1], look_up.view[3] = floors[i].much, look_up.part[1] = 1, look_up.part[2] = floors[i].wall;
            for (int k = 0; k < 4; k++) {
                look_up.hard[k] = floors[i].hard[k] - eye[k & 2];
                look_up.soft[0][k] = floors[i].soft[0][k] - eye[k & 2], look_up.soft[1][k] = floors[i].soft[1][k] - eye[k & 2];
            }
        }
    /* The low table has only the broad window and lamp sheen in indirect.frag.
     * Screen-space rays shimmer on it as people cross the window. */
    bool mirrors = look_up.part[1];
    if (advanced)
        illuminate(commands, &grid, from, scale, margin, color, depth);
    bool over = mirrors || sun.count;
    if (advanced && !over) {
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands);
        SDL_CopyGPUTextureToTexture(copy, &(SDL_GPUTextureLocation){.texture = before}, &(SDL_GPUTextureLocation){.texture = color}, width, height, 1, false);
        SDL_EndGPUCopyPass(copy);
    }
    if (mirrors) {
        pass = begin(commands, mirror[0], false, mirroring);
        read_from(pass, 2, depth, advanced ? before : color, NULL, NULL);
        SDL_PushGPUFragmentUniformData(commands, 0, &look_up, sizeof(look_up));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
        for (int i = 0; i < 2; i++)
            even_out(commands, mirror[i], depth, mirror[1 - i], NULL, i, part, 3);
    }
    if (over) {
        for (int i = 0; i < 3; i++)
            look_up.haze[i] = sun.count ? sun.color[i] * sun.haze : 0;
        look_up.part[3] = advanced;
        pass = begin(commands, color, !advanced, advanced ? finishing : adding);
        read_from(pass, 4, light[0], depth, mirror[0], advanced ? before : marks);
        SDL_PushGPUFragmentUniformData(commands, 0, &look_up, sizeof(look_up));
        SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
        SDL_EndGPURenderPass(pass);
    }
}
