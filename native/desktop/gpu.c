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
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const Uint32 prim_vert[] = {
#include "prim.vert.inc"
}, prim_frag[] = {
#include "prim.frag.inc"
}, field_vert[] = {
#include "field.vert.inc"
}, field_frag[] = {
#include "field.frag.inc"
};

enum { WIDTH = 512, HEIGHT = 512, TARGETS = 8 };
static SDL_GPUDevice *device;
static SDL_Mutex *busy;
static SDL_GPUShader *vertex_shader, *fragment_shader;
static SDL_GPUGraphicsPipeline *pipelines[4][4][2][2], *field_pipeline;     /* blend, depth test, depth write, color write */
static SDL_GPUSampler *sampler;
static SDL_GPUTexture *picture, *blank;
static int scale = 1, margin;               /* these, the picture and the targets' textures belong to `busy` */
typedef struct { bool known; int page; SDL_GPUTexture *texture; bool used; } Target;
static Target targets[TARGETS], depths[TARGETS];

/* The frame being put together */
typedef struct { bool field; int page, number; GpuState state; Uint32 first, count; } Draw;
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

static _Noreturn void fail(const char *what)
{
    fprintf(stderr, "Graphics card: %s: %s\n", what, SDL_GetError());
    abort();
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

static SDL_GPUGraphicsPipeline *pipeline(int blend, int z_test, bool z_write, bool color_write)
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
    };
    SDL_GPUGraphicsPipeline **p = &pipelines[blend][z_test][z_write][color_write];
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
        .vertex_shader = vertex_shader, .fragment_shader = fragment_shader, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
        .vertex_input_state = {.vertex_buffer_descriptions = &(SDL_GPUVertexBufferDescription){.pitch = sizeof(GpuVertex)},
                               .num_vertex_buffers = 1, .vertex_attributes = attributes, .num_vertex_attributes = SDL_arraysize(attributes)},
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
    fragment_shader = shader(prim_frag, sizeof(prim_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1, 1);
    SDL_GPUShader *all = shader(field_vert, sizeof(field_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 0, 0);
    SDL_GPUShader *half = shader(field_frag, sizeof(field_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 0, 1);
    sampler = SDL_CreateGPUSampler(device, &(SDL_GPUSamplerCreateInfo){         /* only for blurring; the rest reads single pixels */
        .min_filter = SDL_GPU_FILTER_LINEAR, .mag_filter = SDL_GPU_FILTER_LINEAR,
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE, .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE});
    picture = make_target(false, PICTURE_WIDTH, PICTURE_HEIGHT, 1);
    blank = make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, 1, 1);
    if (vertex_shader && fragment_shader && all && half && sampler && picture && blank)
        field_pipeline = SDL_CreateGPUGraphicsPipeline(device, &(SDL_GPUGraphicsPipelineCreateInfo){
            .vertex_shader = all, .fragment_shader = half, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
            .target_info = {.color_target_descriptions = &(SDL_GPUColorTargetDescription){.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM}, .num_color_targets = 1}});
    can_light = field_pipeline && light_init(device, all);
    if (field_pipeline && !can_light)
        fprintf(stderr, "No enhanced lighting: %s\n", SDL_GetError());
    if (all)
        SDL_ReleaseGPUShader(device, all);
    if (half)
        SDL_ReleaseGPUShader(device, half);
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
        if (targets[i].texture)
            good &= (color[i] = make_target(false, WIDTH + 2 * sides, HEIGHT, to)) != NULL;
        if (depths[i].texture)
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
            resize(commands, &targets[i].texture, color[i], HEIGHT, to, sides);
        if (depth[i])
            SDL_ReleaseGPUTexture(device, depths[i].texture), depths[i].texture = depth[i], depths[i].used = false;
    }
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

void gpu_texture_free(SDL_GPUTexture *texture) { SDL_ReleaseGPUTexture(device, texture); }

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
static Target *ready(Target *list, int page)
{
    Target *t = find(list, page);
    if (!t->texture && !(t->texture = make_target(list == depths, WIDTH + 2 * margin, HEIGHT, scale)))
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
    last->state = *state, last->first = vertex_count;
    find(targets, state->target), find(depths, state->depth);
}

void gpu_triangle(const GpuVertex *a, const GpuVertex *b, const GpuVertex *c)
{
    vertices = grow(vertices, vertex_count + 3, &vertex_room, sizeof(*vertices));
    vertices[vertex_count++] = *a, vertices[vertex_count++] = *b, vertices[vertex_count++] = *c;
    draws[draw_count - 1].count += 3;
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

static void upload(SDL_GPUCommandBuffer *commands)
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
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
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

static SDL_GPURenderPass *pass_begin(SDL_GPUCommandBuffer *commands, const GpuState *s)
{
    Target *color = ready(targets, s->target), *depth = ready(depths, s->depth);
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){
        .texture = color->texture, .load_op = color->used ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE}, 1,
        &(SDL_GPUDepthStencilTargetInfo){.texture = depth->texture, .load_op = depth->used ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR,
                                         .store_op = SDL_GPU_STOREOP_STORE});
    color->used = depth->used = true;
    SDL_BindGPUVertexBuffers(pass, 0, &(SDL_GPUBufferBinding){vertex_buffer, 0}, 1);
    SDL_BindGPUFragmentStorageBuffers(pass, 0, &lamp_buffer, 1);
    return pass;
}

static void draw(SDL_GPUCommandBuffer *commands, SDL_GPURenderPass *pass, const Draw *d)
{
    GpuState s = d->state;
    SDL_GPUTexture *texture = s.texture_target >= 0 ? ready(targets, s.texture_target)->texture : s.texture ? s.texture : blank;
    /* A pixel that fails the alpha test may still be drawn, only without its depth. That
     * takes a second round. It changes nothing if such a pixel is fully clear. */
    bool failing = s.shader.alpha_test != 1 && s.alpha_fail == 1;
    if (failing && !s.z_write)
        failing = false, s.shader.alpha_test = 1;
    if (s.shader.blend && s.shader.fixed_alpha < 0 &&
        ((s.shader.alpha_test == 5 && s.shader.alpha_ref <= 1) || (s.shader.alpha_test == 6 && s.shader.alpha_ref == 0)))
        failing = false;
    s.shader.scale = scale, s.shader.margin = margin;
    SDL_SetGPUScissor(pass, &(SDL_Rect){(s.left + margin) * scale, s.top * scale, (s.right - s.left + 1) * scale, (s.bottom - s.top + 1) * scale});
    SDL_BindGPUFragmentSamplers(pass, 0, &(SDL_GPUTextureSamplerBinding){texture, sampler}, 1);
    for (int i = 0; i <= failing; i++) {
        s.shader.failed = i;
        SDL_BindGPUGraphicsPipeline(pass, pipeline(s.shader.blend, s.z_test, s.z_write && !i, s.color_write));
        SDL_PushGPUFragmentUniformData(commands, 0, &s.shader, sizeof(s.shader));
        SDL_DrawGPUPrimitives(pass, d->count, 1, d->first, 0);
    }
}

/* The game's last step halves the scene into the two fields of a TV picture and mixes
 * neighbouring lines and columns against flicker. That would undo a higher resolution, so then
 * the scene is shown as it is. This finds it: the picture that the shown page is drawn from. */
static int find_scene(void)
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

static void show(SDL_GPUCommandBuffer *commands, int page, int field, bool whole, bool sides)
{
    SDL_GPUTexture *from = ready(targets, page)->texture;
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){.texture = picture, .load_op = SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE}, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, field_pipeline);
    SDL_BindGPUFragmentSamplers(pass, 0, &(SDL_GPUTextureSamplerBinding){from, sampler}, 1);
    SDL_PushGPUFragmentUniformData(commands, 0, (int[4]){field, scale, whole, sides ? 0 : margin * scale}, 16);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

static bool is_glow(const Draw *d) { return !d->field && d->count && d->state.shader.blend == 2 && d->state.z_test > 1; }

void gpu_submit(bool sides)
{
    SDL_LockMutex(busy);
    if (can_light && world_end && light_wanted())
        light_prepare((WIDTH + 2 * margin) * scale, HEIGHT * scale, scale);
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    if (!commands)
        fail("commands");
    upload(commands);
    const float size[4] = {WIDTH + 2 * margin, HEIGHT, 0.5f / scale, margin};
    SDL_PushGPUVertexUniformData(commands, 0, size, sizeof(size));
    SDL_GPURenderPass *pass = NULL;
    int target = -1, depth = -1, scene = find_scene(), shown = draw_count ? draws[draw_count - 1].page : 0;
    /* The glow of an A.T. Field or a blade is no surface to be darkened. It only adds light, so it can come later. */
    bool glows = can_light && light_giants();
    for (const Draw *d = draws; d < draws + draw_count; d++) {
        if (!d->field && (!d->count || (scene >= 0 && d->state.target == shown)))
            continue;
        if (pass && (d->field || d->state.target != target || d->state.depth != depth))
            SDL_EndGPURenderPass(pass), pass = NULL;
        if (d->field) {
            if (scene < 0)
                show(commands, d->page, d->number, false, sides);
            else if (d->number == 0)
                show(commands, scene, 0, true, sides);
            continue;
        }
        if (!pass)
            pass = pass_begin(commands, &d->state), target = d->state.target, depth = d->state.depth;
        if (!glows || !is_glow(d) || d >= draws + world_end)
            draw(commands, pass, d);
        if (can_light && d + 1 == draws + world_end && light_wanted()) {
            SDL_EndGPURenderPass(pass), pass = NULL;
            light_draw(commands, ready(targets, target)->texture, ready(depths, depth)->texture, (WIDTH + 2 * margin) * scale, HEIGHT * scale, scale, margin);
            SDL_PushGPUVertexUniformData(commands, 0, size, sizeof(size));     /* the lighting has its own */
            pass = pass_begin(commands, &d->state);
            for (const Draw *g = draws; glows && g <= d; g++)
                if (is_glow(g) && g->state.target == target && g->state.depth == depth)
                    draw(commands, pass, g);
        }
    }
    if (pass)
        SDL_EndGPURenderPass(pass);
    /* A slow card must not fall more than two frames behind. */
    static SDL_GPUFence *fences[2];
    static int oldest;
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    if (!fence || (fences[oldest] && !SDL_WaitForGPUFences(device, true, &fences[oldest], 1)))
        fail("submit");
    if (fences[oldest])
        SDL_ReleaseGPUFence(device, fences[oldest]);
    fences[oldest] = fence, oldest = !oldest;
    vertex_count = draw_count = world_end = 0, lamp_count = 1;
    light_forget();
    SDL_UnlockMutex(busy);
}

bool gpu_read(unsigned *pixels)
{
    const Uint32 width = (PICTURE_WIDTH + 2 * margin) * scale, height = PICTURE_HEIGHT * scale, size = width * height * 4;
    SDL_GPUTransferBuffer *to = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, size, 0});
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
    SDL_DownloadFromGPUTexture(pass, &(SDL_GPUTextureRegion){.texture = picture, .w = width, .h = height, .d = 1},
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
