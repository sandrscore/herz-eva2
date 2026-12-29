#ifndef EVA2_DESKTOP_MENU_ENTRY_H
#define EVA2_DESKTOP_MENU_ENTRY_H
#include <stdbool.h>
#include <stddef.h>

/* The program in the applications menu of a Linux desktop. The AppImage and the portable folder can add themselves, through
 * settings_in_menu. icon: a PNG of 128x128 pixels, which has to stay. */
void menu_entry_find(bool portable, const void *icon, size_t size);
void menu_entry_sync(void);         /* does what the setting says, if it changed */

#endif
