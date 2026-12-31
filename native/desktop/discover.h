#ifndef EVA2_DESKTOP_DISCOVER_H
#define EVA2_DESKTOP_DISCOVER_H
#include <SDL3/SDL.h>
#include <stdbool.h>

/* Mods from the internet: a list of them, and getting one into the mods folder. The list is a file in a repository of its own on GitHub,
 * where everybody can propose a mod (notes/MODS.md). Nothing is asked before the player opens the page.
 * All of this is for one thread. The downloads are on another. */
enum { DISCOVER_MOST = 200, DISCOVER_PARTS = 16 };
typedef struct {
    char *id, *name, *version, *author, *about;
    int format;                             /* as in mod.json */
    Sint64 size;                            /* of the archive, which may be in several parts */
    char digest[65];                        /* and its SHA-256 */
    struct { char *address; Sint64 size; } part[DISCOVER_PARTS];
    int parts;
} Offer;
extern Offer offers[DISCOVER_MOST];
extern int offers_count;

typedef enum { LIST_NOTHING, LIST_ASKING, LIST_THERE, LIST_FAILED } ListState;
typedef enum {
    OFFER_NEW, OFFER_UPDATE, OFFER_INSTALLED, OFFER_TOO_NEW,        /* it needs a newer HERZ */
    OFFER_WAITING, OFFER_LOADING, OFFER_NO_ANSWER, OFFER_NO_ROOM, OFFER_WRONG,      /* WRONG: not the file it should be */
} OfferState;

/* server: another address for the list, for tests, or NULL. folder: where archives go, or NULL. Before mods_look_in, since
 * it also removes what an update has replaced */
void discover_start(const char *server, const char *folder);
void discover_look(void);                   /* gets the list, if there is none or it is old */
ListState discover_list(void);              /* THERE also while a new one is on its way */
OfferState discover_offer(int i);
int discover_percent(void);                 /* of the one that is loading */
bool discover_choose(int i);                /* get it, or stop getting it. What is there stays for the next time. False: not possible */
bool discover_poll(void);                   /* often. True once after a mod has come */
bool discover_finish(void);                 /* at the end of the program. False if a download could not be stopped in time */

#endif
