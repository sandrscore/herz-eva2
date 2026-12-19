#ifndef EVA2_DESKTOP_MENU_H
#define EVA2_DESKTOP_MENU_H

/* One modal selector. The slot picker must be called inside a HiG task. */
int desktop_choose_slot(int start);
void desktop_menu_open(void);
void desktop_menu_reset(void);
int desktop_menu_row(void); /* -1 when closed */
const char *desktop_menu_label(int row);

#endif
