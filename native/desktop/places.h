#ifndef EVA2_DESKTOP_PLACES_H
#define EVA2_DESKTOP_PLACES_H
#include <stdbool.h>

/* Where the player's files are: "saves", "settings" or "mods" in the player's own folder, or beside the program if
 * portable.txt is there. The folder is made if needed. Ends with a slash, for SDL_free. NULL if it can't be made. */
char *place_of(const char *what);
bool places_portable(void);

#endif
