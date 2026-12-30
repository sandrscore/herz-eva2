#ifndef EVA2_DESKTOP_RENDER_H
#define EVA2_DESKTOP_RENDER_H
#include "platform.h"
#include <stdbool.h>

void render_init(void);

/* The picture on display, 4 bytes per pixel (red first), or NULL before the
 * first one. */
const unsigned *render_picture(int *width, int *height);

bool render_left_out(void);             /* whether that is an older one, as the game is late (gpu_leave_out). Not on the card */

int render_count(void);                 /* how many were drawn so far, not skipped */

/* Draw on the graphics card from the next picture on, if gpu_init succeeded. Then
 * render_picture gives NULL and sets on_card, and the picture is gpu_picture(). */
void render_use_card(bool on);
extern bool render_on_card;

/* Enhanced lighting, on the graphics card only */
extern int render_lighting;
CROSS int desktop_lighting(void);
CROSS void desktop_light_room(int map, float minute, const float *level);
CROSS int desktop_light_windows(void);
CROSS void desktop_light_camera(const float (*screen)[4]);
CROSS void desktop_light_model(int kind, const float (*corner)[4], const float (*facing)[4], int corners, const unsigned short (*triangle)[3], int triangles, const float (*lamp)[4]);

/* Frame interpolation (motion.h), on the graphics card only */
extern bool render_motion;
CROSS int desktop_motion(void);

/* From now on, take the game's textures but draw nothing. For tests. */
void render_skip(bool skip);

bool render_draws_on_card(void);         /* the picture being made. While the threads rest */
/* Waits until the drawing threads have done everything, so that they rest until the next transfer. Then render_keep
 * may be called, and gpu_take and the like. */
void render_rest(void);
struct Keep;
void render_keep(struct Keep *k);

/* Transfers the game starts. Their data is copied, so to the game they are done at once. */
CROSS void desktop_gif_send(const void *packet, int qwc);
CROSS void desktop_gif_chain(const void *tag);
CROSS void desktop_vif_chain(int unit, const void *tag);
/* The finished frame: the packets that copy its even and odd lines to the screen. */
CROSS void desktop_present(const void *even, const void *odd, int qwc);
CROSS void desktop_vu0(int address, float *out, float (*in)[4], int count);

#endif
