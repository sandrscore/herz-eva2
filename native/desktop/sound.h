#ifndef EVA2_DESKTOP_SOUND_H
#define EVA2_DESKTOP_SOUND_H
#include <stdbool.h>

/* Play through the PC's speakers, or with no device only on sound_run. `wav`
 * records everything if it is not NULL. */
void sound_init(bool device, const char *wav);
void sound_run(int periods);            /* one display period of sound, without a device */
void sound_pause(bool on);
void sound_volume(int percent);
/* Fast-forward: the speakers are silent and the sound goes on only with sound_run, so
 * that voices and songs end after as many display periods as at normal speed. */
void sound_fast(bool on);
void sound_close(void);

/* The sound of a movie: 48 kHz, left and right. It is kept until play. */
void sound_movie(const short *samples, int count);
void sound_movie_play(bool on);         /* off: forget the rest */

#endif
