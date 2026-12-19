#ifndef GMGAME_H
#define GMGAME_H
/* The parts of the saved game state (D_00333A30) that the free mode uses. */

/* A date, as the save stores it (gmsave.c). */
struct GmDate {
    int year, month, day, hour, min, wday;
};

typedef struct GmGameBody {
    char pad0[0x50CA0];
    long flags;                     /* +0x50CB0 gmmain.c */
    char pad50CB8[0x79D1];
    unsigned char started;          /* +0x58689 the first day has begun */
    short x5868A;
    int angel_days;                 /* +0x5868C days until the next angel */
    int angel_hour;                 /* +0x58690 */
    unsigned int angel_time;        /* +0x58694 game minutes */
    int x58698;
    char pad5869C[0x84];
    unsigned short angel_min;       /* +0x58720 */
    char pad58722[0x1E];
    unsigned short imtoday[0x400];  /* +0x58740 who was in each event today: person bits */
    unsigned short imscene[0x400];  /* +0x58F40 since the last angel */
    unsigned short imever[0x400];   /* +0x59740 */
} GmGameBody;

typedef struct GmGame {
    int header[3];
    GmGameBody body;                /* +0x10 */
} GmGame;

extern GmGame D_00333A30;

#endif
