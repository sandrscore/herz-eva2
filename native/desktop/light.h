#ifndef EVA2_DESKTOP_LIGHT_H
#define EVA2_DESKTOP_LIGHT_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* Enhanced lighting: the shadows of people, Evas and angels, sunlight through windows, and hard floors that mirror. It changes the
 * finished 3D world by what its depths show, before the see-through effects, the HUD and the menus come over it.
 * On the drawing thread, except light_init. */
extern bool light_works;            /* the card can do it */
bool light_init(SDL_GPUDevice *device, SDL_GPUShader *whole);   /* whole: field.vert */
/* As in desktop_light.h. 32 bytes. */
typedef struct { int map; float minute, level[5]; int advanced; } LightRoom;
bool light_windows(const LightRoom *room);  /* on any thread */
void light_camera(const float screen[4][4], const LightRoom *room);
/* As in desktop_light.h. The data is used at once. */
void light_model(int kind, const float (*corner)[4], const float (*facing)[4], int corners, const unsigned short (*triangle)[3], int triangles, const float lamp[7][4]);
bool light_wanted(void);                    /* the picture has a camera */
bool light_giants(void);                    /* it is an attack scene */
/* Sizes in pixels. Between two passes. */
void light_prepare(int width, int height, int scale);
/* May exchange the target with an identical texture holding the finished picture. */
void light_draw(SDL_GPUCommandBuffer *commands, SDL_GPUTexture **target, SDL_GPUTexture *depth, int width, int height, int scale, int margin);
/* The picture is complete: what follows is about it, no longer about the one before. steady: as motion_steady. */
void light_next(bool steady);
void light_between(float part);             /* or about one in between, 0 to 1. On any thread, but one at a time. */

#endif
