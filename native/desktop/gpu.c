/* The PS2's graphics chip (GS) on the graphics card.
 *
 * In 107000 display periods of menus, story, battle, minigame and ending the game draws into
 * three pictures that share one depth buffer, blends in three ways and never tests a
 * picture's own alpha. A card does that by itself,
 * so this is not a general GS: gs.c complains if the game asks for something else.
 * Everything between two calls of gpu_submit goes to the card at once. */
#include "gpu.h"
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
typedef struct { int page; SDL_GPUTexture *texture; bool used; } Target;
static Target targets[TARGETS], depths[TARGETS];

/* The frame being put together */
typedef struct { bool field; int page, number; GpuState state; Uint32 first, count; } Draw;
typedef struct { SDL_GPUTexture *to; SDL_GPUTransferBuffer *from; int width, height; } Upload;
static GpuVertex *vertices;
static Draw *draws;
static Upload *uploads;
static Uint32 vertex_count, vertex_room, draw_count, draw_room, upload_count, upload_room, buffer_room;
static SDL_GPUBuffer *vertex_buffer;
static SDL_GPUTransferBuffer *vertex_transfer;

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

static SDL_GPUShader *shader(const Uint32 *code, size_t size, SDL_GPUShaderStage stage, int samplers, int uniforms)
{
    return SDL_CreateGPUShader(device, &(SDL_GPUShaderCreateInfo){
        .code = (const Uint8 *)code, .code_size = size, .entrypoint = "main", .format = SDL_GPU_SHADERFORMAT_SPIRV,
        .stage = stage, .num_samplers = samplers, .num_uniform_buffers = uniforms});
}

static SDL_GPUTexture *make_texture(SDL_GPUTextureFormat format, SDL_GPUTextureUsageFlags usage, int width, int height)
{
    return SDL_CreateGPUTexture(device, &(SDL_GPUTextureCreateInfo){
        .type = SDL_GPU_TEXTURETYPE_2D, .format = format, .usage = usage, .width = width, .height = height,
        .layer_count_or_depth = 1, .num_levels = 1});
}

static SDL_GPUGraphicsPipeline *pipeline(int blend, int z_test, bool z_write, bool color_write)
{
    static const SDL_GPUCompareOp tests[4] = {SDL_GPU_COMPAREOP_NEVER, SDL_GPU_COMPAREOP_ALWAYS, SDL_GPU_COMPAREOP_GREATER_OR_EQUAL, SDL_GPU_COMPAREOP_GREATER};
    static const SDL_GPUVertexAttribute attributes[] = {
        {0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(GpuVertex, x)},
        {1, 0, SDL_GPU_VERTEXELEMENTFORMAT_UINT, offsetof(GpuVertex, z)},
        {2, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4, offsetof(GpuVertex, color)},
        {3, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(GpuVertex, at)},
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
    vertex_shader = shader(prim_vert, sizeof(prim_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 1);
    fragment_shader = shader(prim_frag, sizeof(prim_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
    SDL_GPUShader *all = shader(field_vert, sizeof(field_vert), SDL_GPU_SHADERSTAGE_VERTEX, 0, 0);
    SDL_GPUShader *half = shader(field_frag, sizeof(field_frag), SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
    sampler = SDL_CreateGPUSampler(device, &(SDL_GPUSamplerCreateInfo){
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE, .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE});
    picture = make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, PICTURE_WIDTH, PICTURE_HEIGHT);
    blank = make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, 1, 1);
    if (vertex_shader && fragment_shader && all && half && sampler && picture && blank)
        field_pipeline = SDL_CreateGPUGraphicsPipeline(device, &(SDL_GPUGraphicsPipelineCreateInfo){
            .vertex_shader = all, .fragment_shader = half, .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
            .target_info = {.color_target_descriptions = &(SDL_GPUColorTargetDescription){.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM}, .num_color_targets = 1}});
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
SDL_GPUTexture *gpu_picture(void) { return picture; }

void gpu_close(void)
{
    if (device)
        SDL_LockMutex(busy), SDL_WaitForGPUIdle(device);
}

SDL_GPUTexture *gpu_texture(int width, int height, const unsigned *pixels)
{
    SDL_LockMutex(busy);
    SDL_GPUTexture *t = make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, width, height);
    SDL_GPUTransferBuffer *from = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, width * height * 4, 0});
    void *to = from ? SDL_MapGPUTransferBuffer(device, from, false) : NULL;
    if (!t || !to)
        fail("texture");
    memcpy(to, pixels, (size_t)width * height * 4);
    SDL_UnmapGPUTransferBuffer(device, from);
    SDL_UnlockMutex(busy);
    uploads = grow(uploads, upload_count, &upload_room, sizeof(*uploads));
    uploads[upload_count++] = (Upload){t, from, width, height};
    return t;
}

void gpu_texture_free(SDL_GPUTexture *texture) { SDL_ReleaseGPUTexture(device, texture); }

static Target *find(Target *list, int page, bool depth)
{
    for (int i = 0; i < TARGETS; i++) {
        Target *t = &list[i];
        if (t->texture && t->page == page)
            return t;
        if (t->texture)
            continue;
        t->page = page;
        t->texture = depth ? make_texture(SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, WIDTH, HEIGHT) :
            make_texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, WIDTH, HEIGHT);
        if (!t->texture)
            fail("picture");
        return t;
    }
    fail("too many pictures");
}

bool gpu_is_target(int page)
{
    for (int i = 0; i < TARGETS && targets[i].texture; i++)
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
    find(targets, state->target, false), find(depths, state->depth, true);
}

void gpu_triangle(const GpuVertex *a, const GpuVertex *b, const GpuVertex *c)
{
    vertices = grow(vertices, vertex_count + 3, &vertex_room, sizeof(*vertices));
    vertices[vertex_count++] = *a, vertices[vertex_count++] = *b, vertices[vertex_count++] = *c;
    draws[draw_count - 1].count += 3;
}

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
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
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
                               &(SDL_GPUTextureRegion){.texture = u->to, .w = u->width, .h = u->height, .d = 1}, false);
        SDL_ReleaseGPUTransferBuffer(device, u->from);
    }
    SDL_EndGPUCopyPass(pass);
    upload_count = 0;
}

static SDL_GPURenderPass *pass_begin(SDL_GPUCommandBuffer *commands, const GpuState *s)
{
    Target *color = find(targets, s->target, false), *depth = find(depths, s->depth, true);
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){
        .texture = color->texture, .load_op = color->used ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE}, 1,
        &(SDL_GPUDepthStencilTargetInfo){.texture = depth->texture, .load_op = depth->used ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR,
                                         .store_op = SDL_GPU_STOREOP_STORE});
    color->used = depth->used = true;
    SDL_BindGPUVertexBuffers(pass, 0, &(SDL_GPUBufferBinding){vertex_buffer, 0}, 1);
    return pass;
}

static void draw(SDL_GPUCommandBuffer *commands, SDL_GPURenderPass *pass, const Draw *d)
{
    GpuState s = d->state;
    SDL_GPUTexture *texture = s.texture_target >= 0 ? find(targets, s.texture_target, false)->texture : s.texture ? s.texture : blank;
    /* A pixel that fails the alpha test may still be drawn, only without its depth. That
     * takes a second round. It changes nothing if such a pixel is fully clear. */
    bool failing = s.shader.alpha_test != 1 && s.alpha_fail == 1;
    if (failing && !s.z_write)
        failing = false, s.shader.alpha_test = 1;
    if (s.shader.blend && s.shader.fixed_alpha < 0 &&
        ((s.shader.alpha_test == 5 && s.shader.alpha_ref <= 1) || (s.shader.alpha_test == 6 && s.shader.alpha_ref == 0)))
        failing = false;
    SDL_SetGPUScissor(pass, &(SDL_Rect){s.left, s.top, s.right - s.left + 1, s.bottom - s.top + 1});
    SDL_BindGPUFragmentSamplers(pass, 0, &(SDL_GPUTextureSamplerBinding){texture, sampler}, 1);
    for (int i = 0; i <= failing; i++) {
        s.shader.failed = i;
        SDL_BindGPUGraphicsPipeline(pass, pipeline(s.shader.blend, s.z_test, s.z_write && !i, s.color_write));
        SDL_PushGPUFragmentUniformData(commands, 0, &s.shader, sizeof(s.shader));
        SDL_DrawGPUPrimitives(pass, d->count, 1, d->first, 0);
    }
}

void gpu_submit(void)
{
    SDL_LockMutex(busy);
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    if (!commands)
        fail("commands");
    upload(commands);
    SDL_PushGPUVertexUniformData(commands, 0, (float[4]){WIDTH, HEIGHT, 0.5f}, 16);
    SDL_GPURenderPass *pass = NULL;
    int target = -1, depth = -1;
    for (const Draw *d = draws; d < draws + draw_count; d++) {
        if (!d->field && !d->count)
            continue;
        if (pass && (d->field || d->state.target != target || d->state.depth != depth))
            SDL_EndGPURenderPass(pass), pass = NULL;
        if (d->field) {
            pass = SDL_BeginGPURenderPass(commands, &(SDL_GPUColorTargetInfo){.texture = picture, .load_op = SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE}, 1, NULL);
            SDL_BindGPUGraphicsPipeline(pass, field_pipeline);
            SDL_BindGPUFragmentSamplers(pass, 0, &(SDL_GPUTextureSamplerBinding){find(targets, d->page, false)->texture, sampler}, 1);
            SDL_PushGPUFragmentUniformData(commands, 0, (int[4]){d->number}, 16);
            SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
            SDL_EndGPURenderPass(pass), pass = NULL;
            continue;
        }
        if (!pass)
            pass = pass_begin(commands, &d->state), target = d->state.target, depth = d->state.depth;
        draw(commands, pass, d);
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
    vertex_count = draw_count = 0;
    SDL_UnlockMutex(busy);
}

bool gpu_read(unsigned *pixels)
{
    enum { SIZE = PICTURE_WIDTH * PICTURE_HEIGHT * 4 };
    SDL_GPUTransferBuffer *to = SDL_CreateGPUTransferBuffer(device, &(SDL_GPUTransferBufferCreateInfo){SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, SIZE, 0});
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(device);
    SDL_GPUCopyPass *pass = SDL_BeginGPUCopyPass(commands);
    SDL_DownloadFromGPUTexture(pass, &(SDL_GPUTextureRegion){.texture = picture, .w = PICTURE_WIDTH, .h = PICTURE_HEIGHT, .d = 1},
                               &(SDL_GPUTextureTransferInfo){.transfer_buffer = to});
    SDL_EndGPUCopyPass(pass);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    bool done = fence && SDL_WaitForGPUFences(device, true, &fence, 1);
    const void *from = done ? SDL_MapGPUTransferBuffer(device, to, false) : NULL;
    if (from)
        memcpy(pixels, from, SIZE), SDL_UnmapGPUTransferBuffer(device, to);
    if (fence)
        SDL_ReleaseGPUFence(device, fence);
    SDL_ReleaseGPUTransferBuffer(device, to);
    return from != NULL;
}
