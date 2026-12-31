/* The PS2's graphics chip (GS) on the graphics card.
 *
 * In 107000 display periods of menus, story, battle, minigame and ending the game draws into
 * three pictures that share one depth buffer, blends in three ways and never tests a
 * picture's own alpha. A card does that by itself,
 * so this is not a general GS: gs.c complains if the game asks for something else.
 * Everything between two calls of gpu_submit goes to the card at once.
 *
 * All places are in PS2 pixels until the card draws them, `scale` times larger and
 * `margin` PS2 pixels further to the right. */
#include "gpu.h"
#include "light.h"
#include "motion.h"
#include "platform.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const Uint32 prim_vert[] = {
#include "prim.vert.inc"
}, move_vert[] = {
#include "move.vert.inc"
}, prim_frag[] = {
#include "prim.frag.inc"
}, whole_frag[] = {
#include "whole.frag.inc"
}, field_vert[] = {
#include "field.vert.inc"
}, mix_frag[] = {
#include "mix.frag.inc"
}, field_frag[] = {
#include "field.frag.inc"
};

enum { WIDTH = 512, HEIGHT = 512, TARGETS = 8 };
static SDL_GPUDevice *device;
static SDL_Mutex *busy;
static SDL_GPUShader *vertex_shader, *moving_shader, *fragment_shader, *whole_shader;
static SDL_GPUGraphicsPipeline *pipelines[2][4][4][2][2][2], *field_pipeline, *mix_pipeline;  /* moving, blend, depth test, depth write, color write, whole */
static SDL_GPUSampler *sampler;
static SDL_GPUTexture *picture, *between, *blank;
static int scale = 1, margin;               /* these, the picture and the targets' textures belong to `busy` */
/* The pictures in between have targets of their own, as the game may go on drawing over what it has. `start` is what was
 * there before the last picture and before the one before, if they did not begin with a clear one: the game blurs by
 * drawing the previous picture over the next. */
enum { GAME, BETWEEN };
typedef struct { bool known; int page; SDL_GPUTexture *texture[2]; bool used[2]; SDL_GPUTexture *start[2]; Uint32 started[2]; } Target;
static Target targets[TARGETS], depths[TARGETS];

/* The frame being put together */
typedef struct { bool field; int page, number; GpuState state; Uint32 first, count; int low, high; } Draw;   /* low, high: of the corners' alpha */
typedef struct { SDL_GPUTexture *to; SDL_GPUTransferBuffer *from; int x, y, width, height; } Upload;
static GpuVertex *vertices;
static Draw *draws;
static Upload *uploads;
static GpuLamps *lamps;                     /* the first is for none */
static Uint32 lamp_count = 1, lamp_room, lamp_buffer_room;
static SDL_GPUBuffer *lamp_buffer;
static SDL_GPUTransferBuffer *lamp_transfer;
static Uint32 vertex_count, vertex_room, draw_count, draw_room, upload_count, upload_room, buffer_room;
static SDL_GPUBuffer *vertex_buffer;
static SDL_GPUTransferBuffer *vertex_transfer;
static bool can_light;
static Uint32 world_end;                    /* 1 + the last draw with something solid in the 3D world, or 0 */
/* The last frame, kept for the pictures in between. These belong to `busy` too. */
static struct { Draw *draws; Uint32 draw_count, draw_room, world_end; bool sides, moves, owed, late; } kept;     /* owed: put off, late: because the card is */
bool gpu_put_off, gpu_leave_out;
static GpuFrom *from;
static Uint32 from_room, from_buffer_room;
static SDL_GPUBuffer *from_buffer;
static SDL_GPUTransferBuffer *from_transfer;
static Uint32 frame;                        /* counts them. `started` is the frame that `start` belongs to, by its last bit */
static SDL_GPUTexture **freed;              /* to be freed once no kept frame has them */
static Uint32 freed_count, freed_room;
static bool taken;                          /* gpu_take */

static _Noreturn void fail(const char *what)
{
    char text[500];
    SDL_snprintf(text, sizeof(text), "graphics card: %s: %s", what, SDL_GetError());
    platform_fail(__FILE__, __LINE__, text);
}

static void *grow(void *list, Uint32 count, Uint32 *room, size_t size)
{
    if (count < *room)
        return list;
    *room = *room ? *room * 2 : 256;
    list = realloc(list, *room * size);
    if (!list)
        fail("out of memory");
    return list;
}

static SDL_GPUShader *shader(const Uint32 *code, size_t size, SDL_GPUShaderStage stage, int samplers, int buffers, int uniforms)
{
    return SDL_CreateGPUShader(device, &(SDL_GPUShaderCreateInfo){
        .code = (const Uint8 *)code, .code_size = size, .entrypoint = "main", .format = SDL_GPU_SHADERFORMAT_SPIRV,
        .stage = stage, .num_samplers = samplers, .num_storage_buffers = buffers, .num_uniform_buffers = uniforms});
}

static SDL_GPUTexture *make_texture(SDL_GPUTextureFormat format, SDL_GPUTextureUsageFlags usage, int width, int height)
{
    return SDL_CreateGPUTexture(device, &(SDL_GPUTextureCreateInfo){
        .type = SDL_GPU_TEXTURETYPE_2D, .format = format, .usage = usage, .width = width, .height = height,
        .layer_count_or_depth = 1, .num_levels = 1});
}

static SDL_GPUTexture *make_target(bool depth, int width, int height, int by)
{
    return depth ? make_texture(SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, width * by, height * by) :
        make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, width * by, height * by);
}

static SDL_GPUGraphicsPipeline *pipeline(int set, int blend, int z_test, bool z_write, bool color_write, bool whole)
{
    static const SDL_GPUCompareOp tests[4] = {SDL_GPU_COMPAREOP_NEVER, SDL_GPU_COMPAREOP_ALWAYS, SDL_GPU_COMPAREOP_GREATER_OR_EQUAL, SDL_GPU_COMPAREOP_GREATER};
    static const SDL_GPUVertexAttribute attributes[] = {
        {0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(GpuVertex, x)},
        {1, 0, SDL_GPU_VERTEXELEMENTFORMAT_UINT, offsetof(GpuVertex, z)},
        {2, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4, offsetof(GpuVertex, color)},
        {3, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(GpuVertex, at)},
        {4, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(GpuVertex, within)},
        {5, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(GpuVertex, facing)},
        {6, 0, SDL_GPU_VERTEXELEMENTFORMAT_UINT, offsetof(GpuVertex, lamps)},
        {7, 1, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(GpuFrom, place)},
        {8, 1, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(GpuFrom, at)},
        {9, 1, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(GpuFrom, facing)},
        {10, 1, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4, offsetof(GpuFrom, color)},
    };
    SDL_GPUGraphicsPipeline **p = &pipelines[set][blend][z_test][z_write][color_write][whole];
    if (*p)
        return *p;
    /* The shader has already multiplied by the alpha. */
    SDL_GPUColorTargetDescription target = {.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, .blend_state = {
        .src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE, .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
        .dst_color_blendfactor = blend == BLEND_MIX ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : SDL_GPU_BLENDFACTOR_ONE,
        .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO,
        .color_blend_op = blend == BLEND_SUBTRACT ? SDL_GPU_BLENDOP_REVERSE_SUBTRACT : SDL_GPU_BLENDOP_ADD,
        .alpha_blend_op = SDL_GPU_BLENDOP_ADD, .enable_blend = blend != BLEND_NONE, .enable_color_write_mask = true,
        .color_write_mask = color_write ? SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G | SDL_GPU_COLORCOMPONENT_B : 0}};
    *p = SDL_CreateGPUGraphicsPipeline(device, &(SDL_GPUGraphicsPipelineCreateInfo){
        .vertex_shader = set == BETWEEN ? moving_shader : vertex_shader, .fragment_shader = whole ? whole_shader : fragment_shader, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
        .vertex_input_state = {.vertex_buffer_descriptions = (SDL_GPUVertexBufferDescription[]){{.pitch = sizeof(GpuVertex)}, {.slot = 1, .pitch = sizeof(GpuFrom)}},
                               .num_vertex_buffers = 1 + set, .vertex_attributes = attributes, .num_vertex_attributes = set == BETWEEN ? 11 : 7},
        .rasterizer_state = {.enable_depth_clip = true},
        .depth_stencil_state = {.compare_op = tests[z_test], .enable_depth_test = true, .enable_depth_write = z_write},
        .target_info = {.color_target_descriptions = &target, .num_color_targets = 1,
                        .depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT, .has_depth_stencil_target = true}});
    if (!*p)
        fail("pipeline");
    return *p;
}

bool gpu_init(void)
{
    device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, SDL_getenv("EVA2_GPU_DEBUG") != NULL, NULL);
    if (!device)
        return false;
    busy = SDL_CreateMutex();
    vertex_shader = shader(prim_vert, sizeof(prim_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 0, 1);
    moving_shader = shader(move_vert, sizeof(move_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 0, 1);
    fragment_shader = shader(prim_frag, sizeof(prim_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1, 1);
    whole_shader = shader(whole_frag, sizeof(whole_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1, 1);
    SDL_GPUShader *all = shader(field_vert, sizeof(field_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 0, 0);
    SDL_GPUShader *half = shader(field_frag, sizeof(field_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 0, 1);
    SDL_GPUShader *both = shader(mix_frag, sizeof(mix_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 0, 1);
    sampler = SDL_CreateGPUSampler(device, &(SDL_GPUSamplerCreateInfo){         /* only for blurring; the rest reads single pixels */
        .min_filter = SDL_GPU_FILTER_LINEAR, .mag_filter = SDL_GPU_FILTER_LINEAR,
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE, .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE});
    picture = make_target(false, PICTURE_WIDTH, PICTURE_HEIGHT, 1);
    blank = make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, 1, 1);
    if (vertex_shader && moving_shader && fragment_shader && whole_shader && all && half && sampler && picture && blank)
        field_pipeline = SDL_CreateGPUGraphicsPipeline(device, &(SDL_GPUGraphicsPipelineCreateInfo){
            .vertex_shader = all, .fragment_shader = half, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
            .target_info = {.color_target_descriptions = &(SDL_GPUColorTargetDescription){.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM}, .num_color_targets = 1}});
    if (field_pipeline && both)
        mix_pipeline = SDL_CreateGPUGraphicsPipeline(device, &(SDL_GPUGraphicsPipelineCreateInfo){
            .vertex_shader = all, .fragment_shader = both, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
            .target_info = {.color_target_descriptions = &(SDL_GPUColorTargetDescription){.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM}, .num_color_targets = 1}});
    can_light = field_pipeline && light_init(device, all);
    if (field_pipeline && !can_light)
        fprintf(stderr, "No enhanced lighting: %s\n", SDL_GetError());
    if (all)
        SDL_ReleaseGPUShader(device, all);
    if (half)
        SDL_ReleaseGPUShader(device, half);
    if (both)
        SDL_ReleaseGPUShader(device, both);
    if (field_pipeline)
        return true;
    SDL_DestroyGPUDevice(device);
    device = NULL;
    return false;
}

SDL_GPUDevice *gpu_device(void) { return device; }

SDL_GPUTexture *gpu_picture(int *width, int *height)
{
    *width = (PICTURE_WIDTH + 2 * margin) * scale, *height = PICTURE_HEIGHT * scale;
    return picture;
}

int gpu_margin(void) { return margin; }

static void resize(SDL_GPUCommandBuffer *commands, SDL_GPUTexture **old, SDL_GPUTexture *new, int height, int to, int sides)
{
    int both = SDL_min(margin, sides), width = WIDTH + 2 * both;
    SDL_BlitGPUTexture(commands, &(SDL_GPUBlitInfo){
        .source = {.texture = *old, .x = (margin - both) * scale, .w = width * scale, .h = height * scale},
        .destination = {.texture = new, .x = (sides - both) * to, .w = width * to, .h = height * to},
        .load_op = SDL_GPU_LOADOP_CLEAR, .filter = SDL_GPU_FILTER_LINEAR});
    SDL_ReleaseGPUTexture(device, *old);
    *old = new;
}

bool gpu_size(int to, int sides)
{
    static int refused, refused_sides;
    SDL_GPUTexture *shown, *color[TARGETS] = {NULL}, *depth[TARGETS] = {NULL};
    if ((to == scale && sides == margin) || (to == refused && sides == refused_sides))
        return false;
    SDL_LockMutex(busy);
    bool good = (shown = make_target(false, PICTURE_WIDTH + 2 * sides, PICTURE_HEIGHT, to)) != NULL;
    for (int i = 0; i < TARGETS; i++) {
        if (targets[i].texture[GAME])
            good &= (color[i] = make_target(false, WIDTH + 2 * sides, HEIGHT, to)) != NULL;
        if (depths[i].texture[GAME])
            good &= (depth[i] = make_target(true, WIDTH + 2 * sides, HEIGHT, to)) != NULL;
    }
    SDL_GPUCommandBuffer *commands = good ? SDL_AcquireGPUCommandBuffer(device) : NULL;
    if (!commands) {                    /* most likely out of memory: stay as it is */
        fprintf(stderr, "Graphics card: no %dx resolution: %s\n", to, SDL_GetError());
        refused = to, refused_sides = sides;
        SDL_ReleaseGPUTexture(device, shown);
        for (int i = 0; i < TARGETS; i++)
            SDL_ReleaseGPUTexture(device, color[i]), SDL_ReleaseGPUTexture(device, depth[i]);
        SDL_UnlockMutex(busy);
        return false;
    }
    /* The game may go on drawing over its last picture. It clears the depths every time. */
    resize(commands, &picture, shown, PICTURE_HEIGHT, to, sides);
    for (int i = 0; i < TARGETS; i++) {
        if (color[i])
            resize(commands, &targets[i].texture[GAME], color[i], HEIGHT, to, sides);
        if (depth[i])
            SDL_ReleaseGPUTexture(device, depths[i].texture[GAME]), depths[i].texture[GAME] = depth[i], depths[i].used[GAME] = false;
        SDL_GPUTexture **others[] = {&targets[i].texture[BETWEEN], &depths[i].texture[BETWEEN], &targets[i].start[0], &targets[i].start[1]};
        for (int k = 0; k < 4; k++)
            SDL_ReleaseGPUTexture(device, *others[k]), *others[k] = NULL;
        targets[i].used[BETWEEN] = depths[i].used[BETWEEN] = false;
        targets[i].started[0] = targets[i].started[1] = 0;
    }
    SDL_ReleaseGPUTexture(device, between), between = NULL;
    kept.moves = false;
    if (!SDL_SubmitGPUCommandBuffer(commands))
        fail("resolution");
    scale = to, margin = sides;
    SDL_UnlockMutex(busy);
    return true;
}

void gpu_close(void)
{
    if (device)
        SDL_LockMutex(busy), SDL_WaitForGPUIdle(device);
}

static Upload opened;

unsigned *gpu_texture_begin(int width, int height)
{
    SDL_LockMutex(busy);
    SDL_GPUTransferBuffer *from = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, width * height * 4, 0});
    void *to = from ? SDL_MapGPUTransferBuffer(device, from, false) : NULL;
    if (!to)
        fail("texture");
    SDL_UnlockMutex(busy);
    opened = (Upload){.from = from, .width = width, .height = height};
    return to;
}

SDL_GPUTexture *gpu_texture_end(bool keep)
{
    SDL_LockMutex(busy);
    SDL_UnmapGPUTransferBuffer(device, opened.from);
    if (keep) {
        opened.to = make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, opened.width, opened.height);
        if (!opened.to)
            fail("texture");
    } else {
        SDL_ReleaseGPUTransferBuffer(device, opened.from);
    }
    SDL_UnlockMutex(busy);
    if (!keep)
        return NULL;
    uploads = grow(uploads, upload_count, &upload_room, sizeof(*uploads));
    uploads[upload_count++] = opened;
    return opened.to;
}

static SDL_GPUTexture *upload_region(SDL_GPUTexture *t, int x, int y, int width, int height, const unsigned *pixels)
{
    SDL_LockMutex(busy);
    if (!t)
        t = make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER,
                         width, height);
    if (!pixels) {
        if (!t)
            fail("font page");
        SDL_UnlockMutex(busy);
        return t;
    }
    SDL_GPUTransferBuffer *from = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, width * height * 4, 0});
    void *to = from ? SDL_MapGPUTransferBuffer(device, from, false) : NULL;
    if (!t || !to)
        fail("texture");
    memcpy(to, pixels, (size_t)width * height * 4);
    SDL_UnmapGPUTransferBuffer(device, from);
    SDL_UnlockMutex(busy);
    uploads = grow(uploads, upload_count, &upload_room, sizeof(*uploads));
    uploads[upload_count++] = (Upload){t, from, x, y, width, height};
    return t;
}

SDL_GPUTexture *gpu_texture(int width, int height, const unsigned *pixels)
{
    return upload_region(NULL, 0, 0, width, height, pixels);
}

void gpu_glyph(SDL_GPUTexture *page, int x, int y, int size, const unsigned *pixels)
{
    upload_region(page, x, y, size, size, pixels);
}

void gpu_texture_free(SDL_GPUTexture *texture)
{
    freed = grow(freed, freed_count, &freed_room, sizeof(*freed));
    freed[freed_count++] = texture;
}

static Target *find(Target *list, int page)
{
    for (int i = 0; i < TARGETS; i++) {
        if (!list[i].known)
            list[i].known = true, list[i].page = page;
        if (list[i].page == page)
            return &list[i];
    }
    fail("too many pictures");
}

/* Only while drawing the frame, so that gpu_size sees either all of it or nothing */
static Target *ready(Target *list, int page, int set)
{
    Target *t = find(list, page);
    if (!t->texture[set] && !(t->texture[set] = make_target(list == depths, WIDTH + 2 * margin, HEIGHT, scale)))
        fail("picture");
    return t;
}

bool gpu_is_target(int page)
{
    for (int i = 0; i < TARGETS && targets[i].known; i++)
        if (targets[i].page == page)
            return true;
    return false;
}

static Draw *draw_add(void)
{
    draws = grow(draws, draw_count, &draw_room, sizeof(*draws));
    memset(&draws[draw_count], 0, sizeof(*draws));
    return &draws[draw_count++];
}

void gpu_state(const GpuState *state)
{
    Draw *last = draw_count ? &draws[draw_count - 1] : NULL;
    if (last && !last->field && !memcmp(&last->state, state, sizeof(*state)))
        return;
    if (!last || last->field || last->count)
        last = draw_add();
    last->state = *state, last->first = vertex_count, last->low = 255, last->high = 0;
    find(targets, state->target), find(depths, state->depth);
}

unsigned gpu_corners(void) { return vertex_count; }

void gpu_triangle(const GpuVertex *a, const GpuVertex *b, const GpuVertex *c)
{
    vertices = grow(vertices, vertex_count + 3, &vertex_room, sizeof(*vertices));
    vertices[vertex_count++] = *a, vertices[vertex_count++] = *b, vertices[vertex_count++] = *c;
    Draw *d = &draws[draw_count - 1];
    d->count += 3;
    d->low = SDL_min(d->low, SDL_min(a->color[3], SDL_min(b->color[3], c->color[3])));
    d->high = SDL_max(d->high, SDL_max(a->color[3], SDL_max(b->color[3], c->color[3])));
}

unsigned gpu_lamps(const GpuLamps *l)
{
    if (lamp_count > 1 && !memcmp(&lamps[lamp_count - 1], l, sizeof(*l)))
        return lamp_count - 1;
    lamps = grow(lamps, lamp_count, &lamp_room, sizeof(*lamps));
    lamps[lamp_count] = *l;
    return lamp_count++;
}

void gpu_world(void) { world_end = draw_count; }

void gpu_field(int page, int field)
{
    Draw *d = draw_add();
    d->field = true, d->page = page, d->number = field;
}

static void upload(SDL_GPUCommandBuffer *commands, bool moves)
{
    if (vertex_count > buffer_room) {
        if (vertex_buffer)
            SDL_ReleaseGPUBuffer(device, vertex_buffer), SDL_ReleaseGPUTransferBuffer(device, vertex_transfer);
        buffer_room = vertex_room;
        vertex_buffer = SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){SDL_GPU_BUFFERUSAGE_VERTEX, buffer_room * sizeof(GpuVertex), 0});
        vertex_transfer = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, buffer_room * sizeof(GpuVertex), 0});
    }
    if (lamp_count > lamp_buffer_room) {
        if (lamp_buffer)
            SDL_ReleaseGPUBuffer(device, lamp_buffer), SDL_ReleaseGPUTransferBuffer(device, lamp_transfer);
        lamp_buffer_room = SDL_max(lamp_room, 256);
        lamp_buffer = SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, lamp_buffer_room * sizeof(GpuLamps), 0});
        lamp_transfer = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, lamp_buffer_room * sizeof(GpuLamps), 0});
        if (!lamp_buffer || !lamp_transfer)
            fail("lamps");
    }
    if (moves && vertex_count > from_buffer_room) {
        if (from_buffer)
            SDL_ReleaseGPUBuffer(device, from_buffer), SDL_ReleaseGPUTransferBuffer(device, from_transfer);
        from_buffer_room = vertex_room;
        from_buffer = SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){SDL_GPU_BUFFERUSAGE_VERTEX, from_buffer_room * sizeof(GpuFrom), 0});
        from_transfer = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, from_buffer_room * sizeof(GpuFrom), 0});
    }
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
    if (moves) {
        void *to = from_transfer ? SDL_MapGPUTransferBuffer(device, from_transfer, true) : NULL;
        if (!to || !from_buffer)
            fail("corners in between");
        memcpy(to, from, vertex_count * sizeof(GpuFrom));
        SDL_UnmapGPUTransferBuffer(device, from_transfer);
        SDL_UploadToGPUBuffer(pass, &(SDL_GPUTransferBufferLocation){from_transfer, 0},
                              &(SDL_GPUBufferRegion){from_buffer, 0, vertex_count * sizeof(GpuFrom)}, true);
    }
    if (lamp_count > 1) {
        void *to = SDL_MapGPUTransferBuffer(device, lamp_transfer, true);
        if (!to)
            fail("lamps");
        memcpy(to, lamps, lamp_count * sizeof(GpuLamps));
        SDL_UnmapGPUTransferBuffer(device, lamp_transfer);
        SDL_UploadToGPUBuffer(pass, &(SDL_GPUTransferBufferLocation){lamp_transfer, 0},
                              &(SDL_GPUBufferRegion){lamp_buffer, 0, lamp_count * sizeof(GpuLamps)}, true);
    }
    if (vertex_count) {
        void *to = vertex_transfer ? SDL_MapGPUTransferBuffer(device, vertex_transfer, true) : NULL;
        if (!to || !vertex_buffer)
            fail("vertices");
        memcpy(to, vertices, vertex_count * sizeof(GpuVertex));
        SDL_UnmapGPUTransferBuffer(device, vertex_transfer);
        SDL_UploadToGPUBuffer(pass, &(SDL_GPUTransferBufferLocation){vertex_transfer, 0},
                              &(SDL_GPUBufferRegion){vertex_buffer, 0, vertex_count * sizeof(GpuVertex)}, true);
    }
    for (Upload *u = uploads; u < uploads + upload_count; u++) {
        SDL_UploadToGPUTexture(pass, &(SDL_GPUTextureTransferInfo){.transfer_buffer = u->from},
                               &(SDL_GPUTextureRegion){.texture = u->to, .x = u->x, .y = u->y, .w = u->width, .h = u->height, .d = 1}, false);
        SDL_ReleaseGPUTransferBuffer(device, u->from);
    }
    SDL_EndGPUCopyPass(pass);
    upload_count = 0;
}

static SDL_GPURenderPass *pass_begin(SDL_GPUCommandBuffer *commands, const GpuState *s, int set)
{
    Target *color = ready(targets, s->target, set), *depth = ready(depths, s->depth, set);
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){
        .texture = color->texture[set], .load_op = color->used[set] ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE}, 1,
        &(SDL_GPUDepthStencilTargetInfo){.texture = depth->texture[set], .load_op = depth->used[set] ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR,
                                         .store_op = SDL_GPU_STOREOP_STORE});
    color->used[set] = depth->used[set] = true;
    SDL_BindGPUVertexBuffers(pass, 0, (SDL_GPUBufferBinding[]){{vertex_buffer, 0}, {from_buffer, 0}}, 1 + set);
    SDL_BindGPUFragmentStorageBuffers(pass, 0, &lamp_buffer, 1);
    return pass;
}

/* The least and greatest alpha that any pixel of it can have, as prim.frag works it out */
static void alpha_range(const Draw *d, int *low, int *high)
{
    const GpuState *s = &d->state;
    *low = d->low, *high = d->high;
    if (!s->shader.textured || !s->shader.has_alpha)
        return;
    switch (s->shader.function) {
    case 0: *low = *low * s->low >> 7, *high = *high * s->high >> 7; break;
    case 2: *low += s->low, *high += s->high; break;
    default: *low = s->low, *high = s->high;
    }
    *low = SDL_min(*low, 255), *high = SDL_min(*high, 255);
}

/* A pixel in between has a color between these. */
static void widen_ranges(void)
{
    for (Draw *d = draws; d < draws + draw_count; d++)
        for (Uint32 i = d->first; !d->field && d->state.shader.alpha_test != 1 && i < d->first + d->count; i++)
            if (from[i].distance >= 0)
                d->low = SDL_min(d->low, from[i].color[3]), d->high = SDL_max(d->high, from[i].color[3]);
}

static void draw(SDL_GPUCommandBuffer *commands, SDL_GPURenderPass *pass, const Draw *d, int set)
{
    GpuState s = d->state;
    SDL_GPUTexture *texture = s.texture_target >= 0 ? ready(targets, s.texture_target, set)->texture[set] : s.texture ? s.texture : blank;
    /* A pixel that fails the alpha test may still be drawn, only without its depth. That
     * takes a second round. It changes nothing if such a pixel is fully clear. */
    bool failing = s.shader.alpha_test != 1 && s.alpha_fail == 1;
    if (failing && !s.z_write)
        failing = false, s.shader.alpha_test = 1;
    if (s.shader.blend && s.shader.fixed_alpha < 0 &&
        ((s.shader.alpha_test == 5 && s.shader.alpha_ref <= 1) || (s.shader.alpha_test == 6 && s.shader.alpha_ref == 0)))
        failing = false;
    /* Often no pixel can pass the test, or none can fail it. Then one of the rounds would work out all of them for nothing. */
    int low, high, first = 0, reference = s.shader.alpha_ref + (s.shader.alpha_test == 6);
    alpha_range(d, &low, &high);
    if (s.shader.alpha_test == 5 || s.shader.alpha_test == 6) {
        if (low >= reference)
            failing = false, s.shader.alpha_test = 1;
        else if (high < reference)
            first = 1;
    }
    if (first > failing)
        return;
    /* Mixed in full, nothing is left of what was there. */
    if (s.shader.blend == BLEND_MIX && (s.shader.fixed_alpha < 0 ? low == 128 && high == 128 : s.shader.fixed_alpha == 128))
        s.shader.blend = BLEND_NONE;
    s.shader.scale = scale, s.shader.margin = margin, s.shader.even = s.low == s.high;
    SDL_SetGPUScissor(pass, &(SDL_Rect){(s.left + margin) * scale, s.top * scale, (s.right - s.left + 1) * scale, (s.bottom - s.top + 1) * scale});
    SDL_BindGPUFragmentSamplers(pass, 0, &(SDL_GPUTextureSamplerBinding){texture, sampler}, 1);
    for (int i = first; i <= failing; i++) {
        s.shader.failed = i;
        SDL_BindGPUGraphicsPipeline(pass, pipeline(set, s.shader.blend, s.z_test, s.z_write && !i, s.color_write, s.shader.alpha_test == 1));
        SDL_PushGPUFragmentUniformData(commands, 0, &s.shader, sizeof(s.shader));
        SDL_DrawGPUPrimitives(pass, d->count, 1, d->first, 0);
    }
}

/* The game's last step halves the scene into the two fields of a TV picture and mixes
 * neighbouring lines and columns against flicker. That would undo a higher resolution, so then
 * the scene is shown as it is. This finds it: the picture that the shown page is drawn from. */
static int find_scene(const Draw *draws, Uint32 draw_count)
{
    int page = -1;
    for (const Draw *d = draws + draw_count; scale > 1 && d-- > draws;) {
        if (d->field)
            page = d->page;
        else if (d->count && d->state.target == page && d->state.texture_target >= 0)
            return d->state.texture_target;
    }
    return -1;
}

static void show(SDL_GPUCommandBuffer *commands, int page, int field, bool whole, bool sides, int set)
{
    SDL_GPUTexture *from = ready(targets, page, set)->texture[set];
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){.texture = set == BETWEEN ? between : picture, .load_op = SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE}, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, field_pipeline);
    SDL_BindGPUFragmentSamplers(pass, 0, &(SDL_GPUTextureSamplerBinding){from, sampler}, 1);
    SDL_PushGPUFragmentUniformData(commands, 0, (int[4]){field, scale, whole, sides ? 0 : margin * scale}, 16);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

static bool is_glow(const Draw *d) { return !d->field && d->count && d->state.shader.blend == 2 && d->state.z_test > 1; }

/* Draws the kept frame: as it is, or in between */
static void play(SDL_GPUCommandBuffer *commands, int set, float part)
{
    const Draw *draws = kept.draws, *end = draws + kept.draw_count;
    const Uint32 world_end = kept.world_end;
    const float size[8] = {WIDTH + 2 * margin, HEIGHT, 0.5f / scale, margin, part, scale};
    SDL_PushGPUVertexUniformData(commands, 0, size, set == BETWEEN ? 32 : 16);
    SDL_GPURenderPass *pass = NULL;
    int target = -1, depth = -1, scene = find_scene(draws, kept.draw_count), shown = kept.draw_count ? end[-1].page : 0;
    /* The glow of an A.T. Field or a blade is no surface to be darkened. It only adds light, so it can come later. */
    bool glows = can_light && light_giants();
    for (const Draw *d = draws; d < end; d++) {
        if (!d->field && (!d->count || (scene >= 0 && d->state.target == shown)))
            continue;
        if (pass && (d->field || d->state.target != target || d->state.depth != depth))
            SDL_EndGPURenderPass(pass), pass = NULL;
        if (d->field) {
            if (scene < 0)
                show(commands, d->page, d->number, false, kept.sides, set);
            else if (d->number == 0)
                show(commands, scene, 0, true, kept.sides, set);
            continue;
        }
        if (!pass)
            pass = pass_begin(commands, &d->state, set), target = d->state.target, depth = d->state.depth;
        if (!glows || !is_glow(d) || d >= draws + world_end)
            draw(commands, pass, d, set);
        if (can_light && d + 1 == draws + world_end && light_wanted()) {
            SDL_EndGPURenderPass(pass), pass = NULL;
            light_draw(commands, &ready(targets, target, set)->texture[set], ready(depths, depth, set)->texture[set], (WIDTH + 2 * margin) * scale, HEIGHT * scale, scale, margin);
            SDL_PushGPUVertexUniformData(commands, 0, size, set == BETWEEN ? 32 : 16);     /* the lighting has its own */
            pass = pass_begin(commands, &d->state, set);
            for (const Draw *g = draws; glows && g <= d; g++)
                if (is_glow(g) && g->state.target == target && g->state.depth == depth)
                    draw(commands, pass, g, set);
        }
    }
    if (pass)
        SDL_EndGPURenderPass(pass);
}

/* Whether the frame begins by filling this picture or something of the one before shows through */
enum { NOT_USED, CLEAR, KEEPS };
static int beginning(const Draw *draws, Uint32 draw_count, int page, bool depth)
{
    int scene = find_scene(draws, draw_count), shown = draw_count ? draws[draw_count - 1].page : 0;
    for (const Draw *d = draws; d < draws + draw_count; d++) {
        const GpuState *s = &d->state;
        if (d->field || !d->count || (scene >= 0 && s->target == shown))       /* as in play */
            continue;
        if (!depth && s->texture_target == page)
            return KEEPS;
        if ((depth ? s->depth : s->target) != page)
            continue;
        float low[2] = {1e9f, 1e9f}, high[2] = {-1e9f, -1e9f};
        for (const GpuVertex *v = vertices + d->first; v < vertices + d->first + 6; v++)
            low[0] = SDL_min(low[0], v->x), high[0] = SDL_max(high[0], v->x), low[1] = SDL_min(low[1], v->y), high[1] = SDL_max(high[1], v->y);
        bool fills = d->count >= 6 && low[0] <= -margin && high[0] >= PICTURE_WIDTH + margin && low[1] <= 0 && high[1] >= PICTURE_HEIGHT &&
            s->left <= -margin && s->right >= PICTURE_WIDTH + margin - 1 && s->top <= 0 && s->bottom >= PICTURE_HEIGHT - 1 &&
            s->z_test == 1 && s->shader.alpha_test == 1 && (depth ? s->z_write : s->color_write && !s->shader.blend && !s->shader.textured);
        return fills ? CLEAR : KEEPS;
    }
    return NOT_USED;
}

static void copy_texture(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *a, SDL_GPUTexture *b)
{
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
    SDL_CopyGPUTextureToTexture(pass, &(SDL_GPUTextureLocation){.texture = a}, &(SDL_GPUTextureLocation){.texture = b},
                                (WIDTH + 2 * margin) * scale, HEIGHT * scale, 1, false);
    SDL_EndGPUCopyPass(pass);
}

/* What the pictures in between begin with. False if that cannot be had. */
static bool keep_starts(SDL_GPUCommandBuffer *commands)
{
    for (int i = 0; i < TARGETS; i++) {
        Target *t = &targets[i];
        if (depths[i].known && depths[i].used[GAME] && beginning(draws, draw_count, depths[i].page, true) == KEEPS)
            return false;
        if (!t->known || !t->used[GAME] || beginning(draws, draw_count, t->page, false) != KEEPS)
            continue;
        SDL_GPUTexture **start = &t->start[frame & 1];
        if (!*start && !(*start = make_target(false, WIDTH + 2 * margin, HEIGHT, scale)))
            return false;
        copy_texture(commands, t->texture[GAME], *start);
        t->started[frame & 1] = frame;
    }
    return true;
}

/* What was put off, before its corners and lights make way for the next */
static void draw_owed(void)
{
    if (!kept.owed)
        return;
    kept.owed = false;
    light_between(1);
    if (can_light && kept.world_end && light_wanted())
        light_prepare((WIDTH + 2 * margin) * scale, HEIGHT * scale, scale);
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    if (!commands)
        fail("commands");
    play(commands, GAME, 1);
    kept.late = false;
    if (!SDL_SubmitGPUCommandBuffer(commands))
        fail("submit");
}

void gpu_finish(void)
{
    SDL_LockMutex(busy);
    draw_owed();
    SDL_UnlockMutex(busy);
}

/* Whether something of the last frame shows in this one, or may in a later one */
static bool needs_last(void)
{
    for (int i = 0; i < 2 * TARGETS; i++) {
        const Target *t = i < TARGETS ? &targets[i] : &depths[i - TARGETS];
        if (!t->known)
            continue;
        int now = beginning(draws, draw_count, t->page, i >= TARGETS);
        if (now == KEEPS || (now == NOT_USED && beginning(kept.draws, kept.draw_count, t->page, i >= TARGETS) != NOT_USED))
            return true;
    }
    return !draw_count;
}

static void begin_between(SDL_GPUCommandBuffer *commands, Target *t, float part)
{
    SDL_GPUTexture *to = ready(targets, t->page, BETWEEN)->texture[BETWEEN], *now = t->start[frame & 1], *before = t->start[~frame & 1];
    t->used[BETWEEN] = true;
    if (t->started[~frame & 1] != frame - 1 || !mix_pipeline) {
        copy_texture(commands, now, to);
        return;
    }
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){.texture = to, .load_op = SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE}, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, mix_pipeline);
    SDL_BindGPUFragmentSamplers(pass, 0, (SDL_GPUTextureSamplerBinding[]){{before, sampler}, {now, sampler}}, 2);
    SDL_PushGPUFragmentUniformData(commands, 0, (float[4]){part}, 16);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

void gpu_submit(bool sides)
{
    bool moves = false, wanted = motion_on;
    from = grow(from, vertex_count, &from_room, sizeof(*from));
    while (from_room < vertex_count)
        from = grow(from, from_room, &from_room, sizeof(*from));
    moves = motion_finish(vertices, vertex_count, from);
    if (moves)
        widen_ranges();
    SDL_LockMutex(busy);
    if (needs_last())
        draw_owed();
    light_next(motion_steady());
    if (can_light && world_end && light_wanted())
        light_prepare((WIDTH + 2 * margin) * scale, HEIGHT * scale, scale);
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    if (!commands)
        fail("commands");
    frame++;
    if (wanted && !keep_starts(commands))
        moves = false;
    upload(commands, moves);
    Draw *old = kept.draws;
    Uint32 room = kept.draw_room;
    kept.draws = draws, kept.draw_count = draw_count, kept.draw_room = draw_room;
    kept.world_end = world_end, kept.sides = sides, kept.moves = moves;
    draws = old, draw_room = room;
    /* A slow card must not fall more than two frames behind. Rather than have the game wait for it, leave some out:
     * showing a picture waits for the card too, so once it still has the last one to draw. */
    static SDL_GPUFence *fences[2];
    static int oldest, left_out;
    kept.late = gpu_leave_out && !gpu_put_off && left_out < 3 && fences[!oldest] && !SDL_QueryGPUFence(device, fences[!oldest]);
    left_out = kept.late ? left_out + 1 : 0;
    kept.owed = kept.late || (moves && gpu_put_off);
    if (!kept.owed)
        play(commands, GAME, 1);
    if (kept.late) {
        if (!SDL_SubmitGPUCommandBuffer(commands))
            fail("submit");
    } else {
        SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
        if (!fence || (fences[oldest] && !SDL_WaitForGPUFences(device, true, &fences[oldest], 1)))
            fail("submit");
        if (fences[oldest])
            SDL_ReleaseGPUFence(device, fences[oldest]);
        fences[oldest] = fence, oldest = !oldest;
    }
    vertex_count = draw_count = world_end = 0, lamp_count = 1;
    while (freed_count && !taken)       /* the picture put aside may have them */
        SDL_ReleaseGPUTexture(device, freed[--freed_count]);
    SDL_UnlockMutex(busy);
}

struct GpuKept {
    Target targets[TARGETS], depths[TARGETS];
    SDL_GPUTexture *picture;
    GpuVertex *vertices;
    Draw *draws;
    GpuLamps *lamps;
    Uint32 vertex_count, vertex_room, draw_count, draw_room, lamp_count, lamp_room, world_end;
    int scale, margin;
};

static void swap_out(GpuKept *k)
{
    memcpy(k->targets, targets, sizeof(targets)), memcpy(k->depths, depths, sizeof(depths));
    memset(targets, 0, sizeof(targets)), memset(depths, 0, sizeof(depths));
    k->picture = picture, k->scale = scale, k->margin = margin;
    k->vertices = vertices, k->vertex_count = vertex_count, k->vertex_room = vertex_room;
    k->draws = draws, k->draw_count = draw_count, k->draw_room = draw_room;
    k->lamps = lamps, k->lamp_count = lamp_count, k->lamp_room = lamp_room, k->world_end = world_end;
    vertices = NULL, draws = NULL, lamps = NULL;
    vertex_count = vertex_room = draw_count = draw_room = lamp_room = world_end = 0, lamp_count = 1;
}

/* No picture in between shows what there was before a change like this. */
static void forget_kept(void)
{
    kept.moves = kept.owed = kept.late = false, kept.draw_count = kept.world_end = 0;
    motion_forget();
}

GpuKept *gpu_take(void)
{
    if (!device)
        return NULL;
    GpuKept *k = calloc(1, sizeof(*k));
    if (!k)
        fail("out of memory");
    SDL_LockMutex(busy);
    draw_owed();
    swap_out(k);
    if (!(picture = make_target(false, PICTURE_WIDTH + 2 * margin, PICTURE_HEIGHT, scale)))
        fail("picture");
    forget_kept();
    taken = true;
    SDL_UnlockMutex(busy);
    return k;
}

static void drop(GpuKept *k)
{
    for (int i = 0; i < 2 * TARGETS; i++) {
        Target *t = i < TARGETS ? &k->targets[i] : &k->depths[i - TARGETS];
        for (int n = 0; n < 2; n++)
            SDL_ReleaseGPUTexture(device, t->texture[n]), SDL_ReleaseGPUTexture(device, t->start[n]);
    }
    SDL_ReleaseGPUTexture(device, k->picture);
    free(k->vertices), free(k->draws), free(k->lamps), free(k);
    taken = false;
}

void gpu_drop(GpuKept *k)
{
    if (!k)
        return;
    SDL_LockMutex(busy);
    drop(k);
    SDL_UnlockMutex(busy);
}

void gpu_give(GpuKept *k, bool drawing)
{
    if (!k)
        return;
    GpuKept *now = calloc(1, sizeof(*now));
    if (!now)
        fail("out of memory");
    SDL_LockMutex(busy);
    swap_out(now);
    memcpy(targets, k->targets, sizeof(targets)), memcpy(depths, k->depths, sizeof(depths));
    picture = k->picture, scale = k->scale, margin = k->margin;
    vertices = k->vertices, vertex_room = k->vertex_room, draws = k->draws, draw_room = k->draw_room, lamps = k->lamps, lamp_room = k->lamp_room;
    if (drawing)
        vertex_count = k->vertex_count, draw_count = k->draw_count, lamp_count = k->lamp_count, world_end = k->world_end;
    for (Uint32 i = 0; i < vertex_count; i++)
        vertices[i].source = vertices[i].other = 0;         /* their numbers are gone */
    forget_kept();
    SDL_ReleaseGPUTexture(device, between), between = NULL;     /* it may have another size */
    free(k);
    drop(now);
    SDL_UnlockMutex(busy);
}

bool gpu_left_out(void)
{
    SDL_LockMutex(busy);
    bool late = kept.late;
    SDL_UnlockMutex(busy);
    return late;
}

bool gpu_moves(void)
{
    SDL_LockMutex(busy);
    bool moves = kept.moves;
    SDL_UnlockMutex(busy);
    return moves;
}

static SDL_GPUFence *drawn[2];             /* the last two pictures in between, the older one first */

bool gpu_behind(void)
{
    SDL_LockMutex(busy);
    bool behind = drawn[0] && !SDL_QueryGPUFence(device, drawn[0]);
    SDL_UnlockMutex(busy);
    return behind;
}

SDL_GPUTexture *gpu_between(float part)
{
    SDL_LockMutex(busy);
    if (kept.moves && !between && !(between = make_target(false, PICTURE_WIDTH + 2 * margin, PICTURE_HEIGHT, scale)))
        kept.moves = false;
    if (!kept.moves) {
        SDL_UnlockMutex(busy);
        return NULL;
    }
    light_between(part);
    if (can_light && kept.world_end && light_wanted())
        light_prepare((WIDTH + 2 * margin) * scale, HEIGHT * scale, scale);
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    if (!commands)
        fail("commands");
    for (int i = 0; i < TARGETS; i++)
        if (targets[i].known && targets[i].started[frame & 1] == frame)
            begin_between(commands, &targets[i], part);
    play(commands, BETWEEN, part);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    if (!fence)
        fail("submit");
    if (drawn[0])
        SDL_ReleaseGPUFence(device, drawn[0]);
    drawn[0] = drawn[1], drawn[1] = fence;
    SDL_UnlockMutex(busy);
    return between;
}

bool gpu_read(SDL_GPUTexture *which, unsigned *pixels)
{
    const Uint32 width = (PICTURE_WIDTH + 2 * margin) * scale, height = PICTURE_HEIGHT * scale, size = width * height * 4;
    SDL_GPUTransferBuffer *to = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, size, 0});
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
    SDL_DownloadFromGPUTexture(pass, &(SDL_GPUTextureRegion){.texture = which ? which : picture, .w = width, .h = height, .d = 1},
                               &(SDL_GPUTextureTransferInfo){.transfer_buffer = to});
    SDL_EndGPUCopyPass(pass);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    bool done = fence && SDL_WaitForGPUFences(device, true, &fence, 1);
    const void *from = done ? SDL_MapGPUTransferBuffer(device, to, false) : NULL;
    if (from)
        memcpy(pixels, from, size), SDL_UnmapGPUTransferBuffer(device, to);
    if (fence)
        SDL_ReleaseGPUFence(device, fence);
    SDL_ReleaseGPUTransferBuffer(device, to);
    return from != NULL;
}
