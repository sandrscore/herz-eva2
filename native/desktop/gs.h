#ifndef EVA2_DESKTOP_GS_H
#define EVA2_DESKTOP_GS_H

#include <stdbool.h>

typedef unsigned long long GsWord;

void gs_init(void);
/* Draw on the graphics card (gpu.h) or, as always, in memory. Between two frames. */
void gs_use_card(bool on);
void gs_card_field(int field);          /* the shown lines are done */
void gs_card_frame(void);               /* and both fields are */
extern bool gs_skip;                    /* take uploads but draw nothing */
extern bool gs_hud_middle;              /* PLACE_HUD_LEFT and _RIGHT stay in the 4:3 middle */
extern bool gs_whole_stills;            /* PLACE_FILL cuts nothing */
extern bool gs_far;                     /* the 3D world comes with corners beyond the PS2's 4096 pixels */
extern bool gs_whole;                   /* set by the game's thread: also keep what the PS2 drops in its own part of the picture, for the free camera */
extern bool gs_world;                   /* what comes now is the 3D world, not a flat picture */
/* For each corner to come from now on: which way it faces and how strongly, as in prim.frag, its fog
 * without the highlight or -1, and its color without the light of gs_lamps (from gpu_lamps). Or NULL. */
extern const float *gs_highlight;
extern unsigned gs_lamps;
extern float gs_exact_x, gs_exact_y, gs_exact_z;    /* the next vertex's place, also where the PS2 cannot have it. For motion.h. */
void gs_register(int address, GsWord value);
/* The packed forms of vertex registers. */
void gs_vertex(float x16, float y16, unsigned z, int fog, int draw);    /* x16, y16: 1/16 pixels */
void gs_image(const void *data, unsigned bytes);                        /* for the transfer in progress */
void gs_finish(void);
extern bool gs_late;                    /* in memory: leave this picture out, unless something later needs it */
void gs_next_picture(void);
struct Keep;
void gs_keep(struct Keep *k);
/* Copy a 32-bit buffer out. Row y goes to out + y * stride. */
void gs_read32(unsigned page, unsigned width64, int w, int h, unsigned *out, int stride);

#endif
