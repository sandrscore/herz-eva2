#ifndef EVA2_DESKTOP_MENU_H
#define EVA2_DESKTOP_MENU_H
#include "platform.h"

/* One modal selector. The slot picker must be called inside a HiG task. */
CROSS int desktop_choose_slot(int start);
CROSS void desktop_menu_open(void);
CROSS void desktop_menu_reset(void);
CROSS int desktop_menu_row(void); /* -1 when closed */
CROSS const char *desktop_menu_label(int row);

#endif
