#ifndef EVA2_DESKTOP_GPU_H
#define EVA2_DESKTOP_GPU_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* Drawing on the graphics card. gs.c feeds it, on the drawing thread. */

enum { PICTURE_WIDTH = 512, PICTURE_HEIGHT = 448 };

/* On the main thread. The device is NULL if the card can't be used. */
bool gpu_init(void);
SDL_GPUDevice *gpu_device(void);
/* The size of the picture: pixels across and down for each of the PS2's, and how many more
 * PS2 pixels it shows left and right. True if the picture is a new texture. */
enum { SCALE_MAX = 8, MARGIN_MAX = 428 };
bool gpu_size(int scale, int margin);
int gpu_margin(void);
SDL_GPUTexture *gpu_picture(int *width, int *height);       /* what gpu_submit drew last */
bool gpu_read(unsigned *pixels);            /* the same, for tests */
void gpu_close(void);                       /* stops the drawing thread at its next call */

typedef struct {
    int target;                             /* the picture's first page in the PS2's memory */
    int depth;                              /* the same for its depths */
    int z_test, z_write, color_write;
    int left, top, right, bottom;           /* inclusive */
    SDL_GPUTexture *texture;
    int texture_target;                     /* or draw from this picture, -1 for neither */
    struct {                                /* as in prim.frag */
        int width, height, wrap_u, wrap_v, min_u, max_u, min_v, max_v;
        int alpha_test, alpha_ref, failed, blend;
        int textured, function, has_alpha, linear;
        int fog[4];
        int fixed_alpha, picture_alpha, black_clear, scale, margin, glyph, artwork, unused;
    } shader;
    int alpha_fail;
} GpuState;
enum { BLEND_NONE, BLEND_MIX, BLEND_ADD, BLEND_SUBTRACT };

/* The lamps of a model: the way to each and its colour, the light that comes from everywhere, and the way its highlight
 * is seen from. As in prim.frag. */
typedef struct { float to[3][4], color[3][4], ambient[4], half[4]; } GpuLamps;

/* within: the least and greatest texture position, the same for a whole primitive
 * facing: as in prim.frag. lamps: from gpu_lamps, or 0 if the color is lit already */
typedef struct { float x, y; unsigned z; unsigned char color[4]; float at[4], within[4], facing[4]; unsigned lamps; } GpuVertex;

/* Memory for the pixels of a new texture. Only write to it: reading can be very slow. Then end
 * makes the texture, or drops the memory and returns NULL. */
unsigned *gpu_texture_begin(int width, int height);
SDL_GPUTexture *gpu_texture_end(bool keep);
/* Pass NULL pixels for a blank page to be filled one glyph at a time. */
SDL_GPUTexture *gpu_texture(int width, int height, const unsigned *pixels);
void gpu_glyph(SDL_GPUTexture *page, int x, int y, int size, const unsigned *pixels);
void gpu_texture_free(SDL_GPUTexture *texture);
bool gpu_is_target(int page);
void gpu_state(const GpuState *state);
unsigned gpu_lamps(const GpuLamps *lamps);  /* until gpu_submit */
void gpu_triangle(const GpuVertex *a, const GpuVertex *b, const GpuVertex *c);
void gpu_world(void);                       /* what was just drawn is solid and in the 3D world, for light.h */
void gpu_field(int page, int field);        /* the target becomes every other line of the picture */
void gpu_submit(bool sides);                /* or black where the PS2 shows nothing */

#endif
