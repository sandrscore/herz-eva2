#ifndef EVA2_DESKTOP_LIGHT_H
#define EVA2_DESKTOP_LIGHT_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* Enhanced lighting: the shadows of people, Evas and angels, and darker corners where things meet. It darkens the finished
 * 3D world by what its depths show, before the see-through effects, the HUD and the menus come over it.
 * On the drawing thread, except light_init. */
extern bool light_works;            /* the card can do it */
bool light_init(SDL_GPUDevice *device, SDL_GPUShader *whole);   /* whole: field.vert */
void light_camera(const float screen[4][4]);
/* As in desktop_light.h. The data is used at once. */
void light_model(int kind, const float (*corner)[4], int corners, const unsigned short (*triangle)[3], int triangles, const float lamp[7][4]);
bool light_wanted(void);                    /* the picture has a camera */
bool light_giants(void);                    /* it is an attack scene */
/* Sizes in pixels. Between two passes. */
void light_prepare(int width, int height, int scale);
void light_draw(SDL_GPUCommandBuffer *commands, SDL_GPUTexture *color, SDL_GPUTexture *depth, int width, int height, int scale, int margin);
void light_forget(void);                    /* the picture is done */

#endif
