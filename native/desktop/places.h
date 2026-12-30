#ifndef EVA2_DESKTOP_PLACES_H
#define EVA2_DESKTOP_PLACES_H
#include <stdbool.h>

/* Where the player's files are: "saves", "settings" or "mods" in the player's own folder, or beside the program if
 * portable.txt is there. The folder is made if needed. Ends with a slash, for SDL_free. NULL if it can't be made. */
char *place_of(const char *what);
bool places_portable(void);
/* The file the updater may replace, for SDL_free: the AppImage, or the program the Windows installer made. NULL for any other. */
char *place_of_program(void);
/* The folder of a version that was only unpacked, with a slash at the end, for SDL_free. NULL if this is none, or it can't be written to. */
char *place_of_unpacked(void);

#endif
