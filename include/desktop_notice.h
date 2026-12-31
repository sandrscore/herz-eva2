#ifndef DESKTOP_NOTICE_H
#define DESKTOP_NOTICE_H

/* What the achievements want to know of the game. The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
#include "platform.h"

typedef enum {
    NOTICE_ENEMY,               /* defeated. By its number, 6 to 30 */
    NOTICE_ENDING,              /* seen, 0 to 5. 0 is also the one after a game over */
    NOTICE_SCENARIO,            /* finished, 1 to 27 */
    NOTICE_SCENE,               /* a scene of the story, seen to its end */
    NOTICE_KNOWN,               /* one of the next ones, perhaps from long ago. It shows a hidden achievement */
    NOTICE_ITEM,                /* in the player's bag, 1 to 62 */
    NOTICE_SECRETS,             /* how many the player knows completely */
    NOTICE_DEED,                /* one of the following */
} Notice;
enum { SHIBAMURATIC = 10 };                          /* a scenario */
enum { KNOWN_KAJI = 14, KNOWN_KAWORU = 41,          /* the scenes that introduce them */
       KNOWN_SCENARIOS = 1000,                      /* there are more than the first */
       KNOWN_HARDEST,                               /* Shibamuratic Balance is one of them */
       KNOWN_ENDING };                              /* an achievement for one of them is earned. Nobody has to report it */
enum { DEED_JET_ALONE, DEED_KISS, DEED_RAN_AWAY, DEED_FORGED_TRIP, DEED_HACKED, DEED_UNHURT, DEED_LOW_AT, DEED_EVERYONE,
       DEED_RICH, DEED_RESCUED, DEED_QUIT, DEED_PILOT, DEED_FEAST };
extern CROSS void desktop_notice(int what, int which);      /* achievements.c */

/* notice.c, game side */
extern void notice_deed(int who, int deed);         /* if `who` is the player */
extern void notice_enemy(int uid);
extern void notice_victory(int uid, void *work);    /* at the end of a battle, before anybody remembers it */
extern void notice_scene_begins(int type);
extern void notice_scenes_end(void);
extern void notice_battle(void *work);               /* it begins, or NULL: it is over */
extern int notice_in_scene(void), notice_opponent(void), notice_eva(void);     /* for cheat_now */
extern void notice_scene_over(int type, int number, int result, int days);
extern void notice_action(int number, int act);        /* begins */
extern void notice_forged(int who, int item);
extern void notice_trip(int item);                  /* that needed it */
extern void notice_ending(int kind, int finished);
extern void notice_frame(void);
#endif

#endif
