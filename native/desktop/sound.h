#ifndef EVA2_DESKTOP_SOUND_H
#define EVA2_DESKTOP_SOUND_H

/* Play through the PC's speakers, or with no device only on sound_run. `wav`
 * records everything if it is not NULL. */
void sound_init(bool device, const char *wav);
void sound_run(int periods);            /* one display period of sound, without a device */
void sound_close(void);

#endif
