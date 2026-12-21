#ifndef GMGAME_H
#define GMGAME_H
/* The parts of the saved game state (D_00333A30) that the free mode uses. */

/* A date, as the save stores it (gmsave.c). */
struct GmDate {
    int year, month, day, hour, min, wday;
};

/* How often an event was done by the player, to the player, and without the player. */
enum ImCount { IMCOUNT_ACT, IMCOUNT_PAS, IMCOUNT_NPC, IMCOUNT_KINDS = 4 };

typedef struct GmGameFree {
    char pad0[0x5867C];
    unsigned char x58688;
    unsigned char started;          /* +0x58689 the first day has begun */
    unsigned short event_min;       /* +0x5868A minutes spent in events today */
    int angel_days;                 /* +0x5868C days until the next angel */
    int angel_hour;                 /* +0x58690 */
    unsigned int angel_time;        /* +0x58694 game minutes */
    int next_angel;                 /* +0x58698 set by a script */
    struct GmStage {
        unsigned char battles, total, events, flags, character, sub[3];
    } stage[16];                    /* +0x5869C */
    char pad5871C[4];
    unsigned short angel_min;       /* +0x58720 */
    unsigned char entry[3];         /* +0x58722 today's events */
    char pad58725[0x1B];
    unsigned short imtoday[0x400];  /* +0x58740 who was in each event today: person bits */
    unsigned short imscene[0x400];  /* +0x58F40 since the last angel */
    unsigned short imever[0x400];   /* +0x59740 */
    char pad59F40[0x1124];
    int imcount[1000 * IMCOUNT_KINDS];  /* +0x5B064 how often each event was: ImCount */
} GmGameFree;

typedef struct GmGame {
    int header[3];
    GmGameFree free;                /* +0xC */
} GmGame;

extern GmGame D_00333A30;

#endif
