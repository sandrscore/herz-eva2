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
} Deed;
CROSS int cheat_can(Deed deed, int a);          /* now? */
CROSS void cheat_do(Deed deed, int a, int b);
CROSS int cheat_bag(int who);                   /* how many items they carry */
CROSS int cheat_player(void);
CROSS int cheat_used(void);                     /* this playthrough has had a cheat. Its saves say so, too */

/* What stays on, asked for in every step of the game */
enum {                                          /* the game's own bits */
    HOLD_NO_BRIEFING = 0x1, HOLD_EVAS_LIVE = 0x2, HOLD_POWER = 0x20, HOLD_NO_ATTACK_SCENES = 0x40, HOLD_VISIBLE = 0x80, HOLD_EVAS_STILL = 0x100,
    HOLD_ANGEL_STILL = 0x200, HOLD_UN_STILL = 0x400, HOLD_CITY_STILL = 0x800, HOLD_NO_ARRIVAL = 0x1000, HOLD_NO_LAUNCH = 0x4000, HOLD_NO_BERSERK = 0x8000,
    HOLD_ALL = 0xDFE3, HOLD_SCENES = HOLD_NO_BRIEFING | HOLD_NO_ATTACK_SCENES | HOLD_NO_ARRIVAL | HOLD_NO_LAUNCH
};
CROSS int desktop_cheats_on(void);              /* game.c */
CROSS int desktop_clock_speed(void);            /* frames in a minute of the game, or 0 for the player's setting */

/* A scene or a battle to look at, in a game of its own that begins with a copy of the running one */
typedef enum { SHOW_NOTHING, SHOW_EVENT, SHOW_OPENING, SHOW_ARRIVAL, SHOW_ENDING, SHOW_BATTLE } ShowKind;
typedef struct Show {
    int kind, id, more;         /* more: an Angel or a variation */
    int who, episode, city, evas;       /* for a battle. city: percent that still stands. evas: a bit for each */
} Show;
enum { SAVED_AT = 0x333A30, SAVED_SIZE = 0x66EE8 };             /* all that a save holds */
CROSS void desktop_show(Show *out, void *save);                 /* game.c: what is to be shown, and that copy */
int cheat_show(void);                           /* shows it. The mode that follows, or 0 when it is over */

#endif
