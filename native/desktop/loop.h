#ifndef EVA2_DESKTOP_LOOP_H
#define EVA2_DESKTOP_LOOP_H
#include "platform.h"

/* Host services at the boundaries of the original frame and mode loops. */
CROSS int desktop_begin_frame(void);
CROSS void desktop_end_frame(void);
CROSS int desktop_mode(const char *name, int previous);
CROSS int desktop_read_slot(int slot, void *data, int size);
CROSS void desktop_loaded_slot(int slot);

#endif
