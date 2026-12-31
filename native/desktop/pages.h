#ifndef EVA2_DESKTOP_PAGES_H
#define EVA2_DESKTOP_PAGES_H
#include "settings.h"

/* What a full screen with tabs consists of. settings.c draws and works all of them, and has the settings' own. */
typedef struct { const char *en, *ja; } Text;
#define SAY(t) (settings_japanese ? (t).ja : (t).en)

typedef enum {
    CHOICE, PERCENT, BIND_PAD, BIND_KEY, RESET, MOD, FOLDER, UPDATE,
    NUMBER,                 /* between two arrows. With a high one, holding the key goes faster */
    PICK,                   /* a choice between two arrows, and then Confirm does something with it */
    ACTION,                 /* Confirm does something. Its name stands on the right */
    TOGGLE,                 /* ON or OFF in a list. `count` is its bit in the value */
    DISCOVER, OFFER, BACK,  /* the page of mods to get, one of them, and back to the mods that are there */
    LINE,                   /* only to be read, in a list. The name of its choice stands on the right */
} Kind;
typedef struct { Text name; int value; } Choice;       /* beside its row it stands in capitals */
typedef struct {
    Kind kind;
    Text label, hint;
    int *value;
    const Choice *choices;
    int count;              /* of choices, or the highest percentage or number */
    const bool *only;       /* it is there only if this is set */
    bool below_on;          /* its first choice stands in the middle below ON */
    int least, step;        /* of a number */
    Text unit;              /* and what follows it */
    int id;                 /* for `changed` and `done` */
} Row;

#define CHOICES(...) .choices = (const Choice[]){__VA_ARGS__}, .count = SDL_arraysize(((const Choice[]){__VA_ARGS__}))
#define SWITCH CHOICES({{"ON", "ＯＮ"}, 1}, {{"OFF", "ＯＦＦ"}, 0})

typedef struct {
    Text name;
    const Row *rows;
    int count;
    bool list;                              /* one of the game's lists, for long pages */
    bool mods;                              /* before its rows it has one for each mod */
    bool cards;                             /* the achievements, side by side */
    const Row *foot;                        /* a setting below the list */
} Tab;
typedef struct {
    const char *title, *corner;             /* in the two gold bars */
    const Tab *tabs;
    int count;
    float room;                             /* what the tabs may take of the width. If they need more, arrows lead to the others */
    void (*changed)(const Row *row);        /* its value */
    bool (*done)(const Row *row);           /* Confirm. False: not possible now */
    const char *(*note)(const Row *row);    /* in place of its hint, or NULL */
    bool foot_shut;                         /* the setting below a list is dark and cannot be chosen */
} Book;
#define ROWS(r) .rows = r, .count = SDL_arraysize(r)
#define MODS_TAB {"MODS", "ＭＯＤ"}, NULL, 2, .list = true, .mods = true

void book_open(const Book *book);
void book_leave(void);                          /* as when the player goes back */

#endif
