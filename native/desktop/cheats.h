#ifndef EVA2_DESKTOP_CHEATS_H
#define EVA2_DESKTOP_CHEATS_H
#include "platform.h"

/* What the Extras page does in the running game (cheats.c, game side). Characters are numbered as in the game, from Shinji (1) to
 * Pen Pen (16), and Evas from Unit-00 (1) to Unit-04 (5). */
typedef enum {
    CHEAT_MONEY,                /* yen, up to 999,999 */
    CHEAT_AT,                   /* 0 to 100 */
    CHEAT_SKILL,                /* which: 1 to 4. 0 to 99 */
    CHEAT_FRIENDSHIP, CHEAT_LOVE, CHEAT_AFFECTION,      /* which: towards whom. -100 to 100 */
    CHEAT_SECRET,               /* which: 1 to 24. 0 to 3 */
    CHEAT_EVA,                  /* who: the Eva. Its health in percent, or EVA_AWAY or EVA_LOST */
    CHEAT_ANGEL,                /* who: the Angel, numbered as in the game. 1 if it is defeated */
    CHEAT_NEXT_ANGEL,           /* the one that comes next, or 0 if the story chooses */
    CHEAT_ANGEL_HOURS,          /* until then */
    CHEAT_EPISODE,
} Cheat;
enum { EVA_AWAY = -1, EVA_LOST = -2, CHEAT_PEOPLE = 16, CHEAT_SKILLS = 4, CHEAT_SECRETS = 24, CHEAT_EVAS = 5, CHEAT_ITEMS = 62, CHEAT_BAG = 16 };
CROSS int cheat_get(Cheat what, int who, int which);
CROSS void cheat_set(Cheat what, int who, int which, int value);

typedef enum {
    DEED_REST,                  /* a: who. All needs are met */
    DEED_ITEM,                  /* a: who, b: the item */
    DEED_FILL,                  /* a: who. The rest of the bag, with one of each item from b on */
    DEED_SECRETS,               /* a: who. Knows all of them */
    DEED_NEW_EVAS, DEED_NEW_WEAPONS, DEED_DOGMA, DEED_SCENARIOS,
    /* The rest needs free roam with the player's character standing free, and happens once the game goes on. */
    DEED_WAITS,
    DEED_GO = DEED_WAITS,       /* a: the room */
    DEED_TIME,                  /* a: minutes to go by */
    DEED_PLACES,                /* anyone may do anything anywhere, until the next battle */
    DEED_MENU,                  /* the developers' own menu */
    DEED_CAMERA,                /* the player moves the camera, and time stands still. This is no cheat */
    DEED_SWITCH,                /* only for cheat_can. a: who, for SHOW_SWITCH */
} Deed;
CROSS int cheat_can(Deed deed, int a);          /* now? */
CROSS void cheat_do(Deed deed, int a, int b);
CROSS int cheat_bag(int who);                   /* how many items they carry */
CROSS int cheat_player(void);
CROSS int cheat_used(void);                     /* this playthrough has had a cheat. Its saves say so, too */

/* What is going on. Nothing of it changes the game. */
typedef enum {
    LOOK_PLACE,                 /* the room somebody is in, or one of the following */
    LOOK_DOING,                 /* a text */
    LOOK_NEED,                  /* which: 1 to 5. 0 to 100 */
    LOOK_WISH,                  /* which: 1 to 16 */
    LOOK_MOOD,                  /* which: 1 to 7 */
    LOOK_KNOWS,                 /* which: whom */
    LOOK_NOW,                   /* the game's clock in minutes. A day has 1440 */
    LOOK_MEMORIES,              /* how many there can be. For the rest, which: from 0 on */
    LOOK_WHEN,                  /* -1 if there is none */
    LOOK_FROM, LOOK_TO,         /* who did it to whom, a bit for each */
    LOOK_WHERE,                 /* the room */
    LOOK_TAG,                   /* what: an action of free roam below 1000, something in a battle below 2000, or from before the game */
    LOOK_WHAT,                  /* a text, in free roam */
    LOOK_AT, LOOK_FRIENDSHIP, LOOK_LOVE, LOOK_AFFECTION,        /* what it does to them: -1, 0 or 1 */
} Look;
enum { PLACE_AWAY = 0, PLACE_HOSPITAL = -1, PLACE_GONE = -2, LOOK_NEEDS = 5, LOOK_WISHES = 16, LOOK_MOODS = 7 };
CROSS int cheat_look(Look what, int who, int which);            /* of a text: its length, and cheat_letter has its bytes, in Shift-JIS */
CROSS int cheat_letter(int at);
CROSS int cheat_roams(void);                    /* free roam is running */
typedef enum {
    NOW_SCENARIO,
    NOW_SCENE,                  /* 1: a scene of the story is running */
    NOW_ANGEL, NOW_EVA,         /* in a battle: whom it is against, and the player's Eva. 0 if there is none */
} Now;
CROSS int cheat_now(Now what);                  /* not before a scenario has begun */

/* What stays on, asked for in every step of the game */
enum {                                          /* the game's own bits */
    HOLD_NO_BRIEFING = 0x1, HOLD_EVAS_LIVE = 0x2, HOLD_POWER = 0x20, HOLD_NO_ATTACK_SCENES = 0x40, HOLD_VISIBLE = 0x80, HOLD_EVAS_STILL = 0x100,
    HOLD_ANGEL_STILL = 0x200, HOLD_UN_STILL = 0x400, HOLD_CITY_STILL = 0x800, HOLD_NO_ARRIVAL = 0x1000, HOLD_NO_LAUNCH = 0x4000, HOLD_NO_BERSERK = 0x8000,
    HOLD_ALL = 0xDFE3, HOLD_SCENES = HOLD_NO_BRIEFING | HOLD_NO_ATTACK_SCENES | HOLD_NO_ARRIVAL | HOLD_NO_LAUNCH
};
CROSS int desktop_cheats_on(void);              /* game.c */
CROSS int desktop_clock_speed(void);            /* frames in a minute of the game, or 0 for the player's setting */

/* The free camera (cheats.c): how far it goes in this step, in metres and in 1/65536 of a turn. Not 0: the player is done. As long as
 * it asks, the game finds nothing pressed. */
enum { FLY_ASIDE, FLY_UP, FLY_AHEAD, FLY_TURN, FLY_TILT, FLY_COUNT };
CROSS int desktop_fly(float *go);                /* input.c */

/* A scene or a battle to look at, in a game of its own that begins with a copy of the running one */
typedef enum {
    SHOW_NOTHING, SHOW_EVENT, SHOW_OPENING, SHOW_ARRIVAL, SHOW_ENDING, SHOW_BATTLE,
    /* These take the place of the running game. */
    SHOW_SWITCH,                /* the same game, as `who` */
    SHOW_SCENARIO,              /* id: 1 to 27. As `who`, or as the one it is about if that is 0 */
} ShowKind;
typedef struct Show {
    int kind, id, more;         /* more: an Angel or a variation */
    int who, episode, city, evas;       /* for a battle. city: percent that still stands. evas: a bit for each */
} Show;
enum { SAVED_AT = 0x333A30, SAVED_SIZE = 0x66EE8 };             /* all that a save holds */
CROSS void desktop_show(Show *out, void *save);                 /* game.c: what is to be shown, and that copy */
int cheat_show(void);                           /* shows it. The mode that follows, or 0 when it is over */

#endif
