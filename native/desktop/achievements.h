#ifndef EVA2_DESKTOP_ACHIEVEMENTS_H
#define EVA2_DESKTOP_ACHIEVEMENTS_H
#include "pages.h"

/* The achievements. The game reports what happens with desktop_notice (desktop_notice.h). What is earned stays in a file of its own,
 * for all saves together. Nothing counts in a playthrough with cheats, or while a scene or battle from the Extras page runs. */
enum { ACHIEVEMENTS = 39 };
typedef struct {
    Text name, goal;                        /* "???" while it is hidden */
    bool earned;
    int done, need;                         /* need: 0 if there is nothing to count */
} Achievement;
Achievement achievement(int i);
int achievements_earned(void);
void achievements_load(const char *path);   /* and keeps them there from now on. NULL: only until the program ends */
/* The strip in the corner that says one has been earned, if there is a new one. Between ui_begin and ui_end */
void achievements_draw(float view);

#endif
