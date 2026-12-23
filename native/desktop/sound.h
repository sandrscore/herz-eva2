#ifndef EVA2_DESKTOP_SOUND_H
#define EVA2_DESKTOP_SOUND_H
#include <stdbool.h>

/* Play through the PC's speakers, or with no device only on sound_run. `wav`
 * records everything if it is not NULL. */
void sound_init(bool device, const char *wav);
void sound_run(int periods);            /* one display period of sound, without a device */
void sound_pause(bool on);
void sound_close(void);

/* The sound of a movie: 48 kHz, left and right. It is kept until play. */
void sound_movie(const short *samples, int count);
void sound_movie_play(bool on);         /* off: forget the rest */

#endif
