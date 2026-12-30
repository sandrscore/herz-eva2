#ifndef EVA2_DESKTOP_UPDATE_H
#define EVA2_DESKTOP_UPDATE_H
#include <stdbool.h>

/* New versions, from the project's releases on GitHub. The AppImage and the portable versions replace themselves, and an installed HERZ on
 * Windows runs the new installer when the player quits. Where that is not possible it only opens the page. A download counts only if it has the SHA-256 GitHub lists. */
typedef enum { UPDATE_UNKNOWN, UPDATE_CHECKING, UPDATE_NEWEST, UPDATE_FOUND, UPDATE_LOADING, UPDATE_READY, UPDATE_FAILED } UpdateState;

/* server: instead of GitHub's address for the newest release, for tests, or NULL */
void update_start(const char *server, bool check);
void update_go(void);                   /* what comes next: check, download or open the page */
UpdateState update_state(void);
const char *update_version(void);       /* the new one, once it is found */
int update_percent(void);
bool update_by_hand(void);              /* the player has to replace the program, from the page */
/* At the end of the program: runs the installer if one is ready. It starts the new version if `restart`. False if a download could not be
 * stopped in time, so the program should end without cleaning up. */
bool update_finish(bool restart);
/* The very last thing, instead: starts the new version with the same arguments, unless the installer does. May not return */
void update_restart(char **arguments);

#endif
