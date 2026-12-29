#ifndef EVA2_DESKTOP_SOUND_H
#define EVA2_DESKTOP_SOUND_H
#include <stdbool.h>
#include "keep.h"

/* Play through the PC's speakers, or with no device only on sound_run. `wav`
 * records everything if it is not NULL. */
void sound_init(bool device, const char *wav);
void sound_run(int periods);            /* one display period of sound, without a device */
void sound_pause(bool on);
void sound_volume(int percent);
void sound_parts(int voices, int sounds, int music);     /* percent, each within that */
void sound_level(float to);             /* of the game alone, 0 to 1. The bar and the settings stay as loud */
void sound_cut(void);                   /* the same to 0, at once */
/* Fast-forward: the speakers are silent and the sound goes on only with sound_run, so
 * that voices and songs end after as many display periods as at normal speed. */
void sound_fast(bool on);
void sound_close(void);
void sound_aside(bool on);              /* the game's sound waits where it is */
void sound_effect(int track, int number, int volume, int pan);     /* one of the game's, by itself */
void sound_keep(Keep *k);

/* The sound of a movie: 48 kHz, left and right. It is kept until play. */
void sound_movie(const short *samples, int count);
void sound_movie_play(bool on);         /* off: forget the rest */

#endif
