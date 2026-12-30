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
/* Draws the picture as it is part of the way (0 to 1) from the one before to the last one, into a texture of its own of
 * the same size. NULL if nothing moves in between: then it is gpu_picture. On the main thread. */
SDL_GPUTexture *gpu_between(float part);
bool gpu_behind(void);                      /* whether the card still has the last two of those to draw */
extern bool gpu_put_off;                    /* do not draw the picture itself yet, as those in between are shown instead */
void gpu_finish(void);                      /* now it is needed */
extern bool gpu_leave_out;                  /* the game is late: leave a picture out if the card is busy, unless a later one needs it */
bool gpu_left_out(void);                    /* whether that was the last one: gpu_picture is older */
bool gpu_moves(void);                       /* or it would be NULL */
/* Puts aside the picture being drawn, the last ones and what the game may still use of them, and begins without any.
 * Giving it back ends what was drawn since, and dropping it frees it. While no drawing thread is at work (render_rest). */
typedef struct GpuKept GpuKept;
GpuKept *gpu_take(void);
void gpu_give(GpuKept *kept, bool drawing);     /* drawing: on the graphics card */
void gpu_drop(GpuKept *kept);
bool gpu_read(SDL_GPUTexture *which, unsigned *pixels);      /* for tests. NULL: gpu_picture */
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
        int fixed_alpha, picture_alpha, black_clear, scale, margin, glyph, artwork, even;
    } shader;
    int alpha_fail;
    int low, high;                          /* the least and greatest alpha that the texture can give */
} GpuState;
enum { BLEND_NONE, BLEND_MIX, BLEND_ADD, BLEND_SUBTRACT };

/* The lamps of a model: the way to each and its colour, the light that comes from everywhere, and the way its highlight
 * is seen from. As in prim.frag. */
typedef struct { float to[3][4], color[3][4], ambient[4], half[4]; } GpuLamps;

/* within: the least and greatest texture position, the same for a whole primitive
 * facing: as in prim.frag. lamps: from gpu_lamps, or 0 if the color is lit already
 * source: from motion_corner, or 0 if it is flat. With a part it is that much on the way to `other`. */
typedef struct { float x, y; unsigned z; unsigned char color[4]; float at[4], within[4], facing[4]; unsigned lamps;
    unsigned source, other; float part; } GpuVertex;
/* Where it was one step of the game before, for the pictures in between: as in move.vert. */
typedef struct { float place[4], at[2], fog, distance, facing[4]; unsigned char color[4]; } GpuFrom;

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
unsigned gpu_corners(void);                 /* how many there are so far */
void gpu_triangle(const GpuVertex *a, const GpuVertex *b, const GpuVertex *c);
void gpu_world(void);                       /* what was just drawn is solid and in the 3D world, for light.h */
void gpu_field(int page, int field);        /* the target becomes every other line of the picture */
void gpu_submit(bool sides);                /* or black where the PS2 shows nothing */

#endif
