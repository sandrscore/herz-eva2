#ifndef EVA2_DESKTOP_RENDER_H
#define EVA2_DESKTOP_RENDER_H
#include "platform.h"
#include <stdbool.h>

void render_init(void);

/* The picture on display, 4 bytes per pixel (red first), or NULL before the
 * first one. */
const unsigned *render_picture(int *width, int *height);

/* From now on, take the game's textures but draw nothing. For tests. */
void render_skip(bool skip);

/* Transfers the game starts. Their data is copied, so to the game they are done at once. */
CROSS void desktop_gif_send(const void *packet, int qwc);
CROSS void desktop_gif_chain(const void *tag);
CROSS void desktop_vif_chain(int unit, const void *tag);
/* The finished frame: the packets that copy its even and odd lines to the screen. */
CROSS void desktop_present(const void *even, const void *odd, int qwc);
CROSS void desktop_vu0(int address, float *out, float (*in)[4], int count);

#endif
