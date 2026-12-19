#ifndef EVA2_DESKTOP_LOOP_H
#define EVA2_DESKTOP_LOOP_H

/* Host services at the boundaries of the original frame and mode loops. */
int desktop_begin_frame(void);
void desktop_end_frame(void);
int desktop_mode(const char *name, int previous);
int desktop_read_slot(int slot, void *data, int size);
void desktop_loaded_slot(int slot);

#endif
