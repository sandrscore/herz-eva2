#ifndef EVA2_DESKTOP_ACHIEVEMENTS_H
#define EVA2_DESKTOP_ACHIEVEMENTS_H
#include "pages.h"

/* The achievements. The game reports what happens with desktop_notice (desktop_notice.h). What is earned stays in a file of its own,
 * for all saves together. Nothing counts in a playthrough with cheats, or while a scene or battle from the Extras page runs. */
enum { ACHIEVEMENTS = 40 };
typedef struct {
    Text name, goal;                        /* "???" and a hint while it is hidden */
    bool earned;
    int done, need;                         /* need: 0 if there is nothing to count */
} Achievement;
Achievement achievement(int i);
int achievement_at(int place);              /* on the page: the hidden ones come last */
int achievements_earned(void);
void achievements_load(const char *path);   /* and keeps them there from now on. NULL: only until the program ends */
const char *achievements_note(void);        /* what there is to say of all of them */
/* Where the cards' pictures come from: a file of the player's disc, and its member if it is an archive. HERZ has none of its own.
 * Without this, or without the file, a hexagon stands in. */
extern SDL_Surface *(*achievement_picture)(const char *file, const char *member);
/* A gold card with a picture and the name, both darker until it is earned. news: says that it has just been earned. shine: 0 to 1, a light
 * that goes across it once */
enum { CARD_WIDTH = 287, CARD_HIGH = 46 };
void achievement_card(int i, SDL_FRect r, bool news, float shine);
/* The card that slides in at the lower right when one has been earned. Between ui_begin and ui_end */
void achievements_draw(float view);

#endif
