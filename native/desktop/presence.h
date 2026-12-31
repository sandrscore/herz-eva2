#ifndef EVA2_DESKTOP_PRESENCE_H
#define EVA2_DESKTOP_PRESENCE_H
#include <stdbool.h>

/* What the player's friends see in Discord while HERZ runs. It goes to the Discord app on this PC, never to the internet from here, and
 * nothing happens without that app. */

/* What the game is at. Numbers as in cheats.h, 0 for what is not known */
typedef struct {
    enum { AT_TITLE, AT_EXTRAS, AT_FREE_ROAM, AT_BATTLE, AT_SCENE, AT_MINIGAME } at;
    int player, scenario, place, eva, angel;
} Presence;

/* From the main thread, about once a second. off: Discord shows nothing of HERZ. The first call that is not off starts the thread. */
void presence_tell(const Presence *now, bool off);
/* At the end of the program. False if the thread did not stop in time */
bool presence_finish(void);

#endif
