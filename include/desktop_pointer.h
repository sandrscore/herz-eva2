#ifndef DESKTOP_POINTER_H
#define DESKTOP_POINTER_H

/* The mouse and the keyboard in the game's menus (native/desktop/pointer.c, input.c). A menu says
 * in every frame what can be clicked, after hhTaskTrans and before it reads the buttons. A click
 * there then arrives as a button of the controller, so the menu's own code does the rest. While
 * something can be clicked, a click elsewhere does nothing. The PS2 build has none of it. */
#ifdef EVA2_DESKTOP
#include "platform.h"

enum {
    HOT_NONE,
    HOT_NEXT,                       /* anywhere: a message waits */
    HOT_ROW,                        /* a line of a list */
    HOT_ANSWER,                     /* yes or no */
    HOT_BUBBLE,                     /* one of the four choices */
    HOT_TITLE,                      /* the title menu */
    HOT_PLATE,                      /* a save or a scenario */
    HOT_OPTION, HOT_VALUE,          /* a line of the options, and one of its values */
    HOT_PLACE,                      /* a place to travel to */
    HOT_BUTTON,                     /* use, discard, a level of information */
    HOT_LIST,                       /* the list these belong to: back to it */
    HOT_PILOT, HOT_COMMAND,         /* before a battle */
    HOT_UNIT,                       /* something on the battle map */
    HOT_MAP,                        /* its ground: the direction keys still move the cursor */
    HOT_UP, HOT_DOWN,               /* scroll */
    HOT_FOCUS = 0x100               /* added: chosen with the keyboard, shown like the mouse's */
};
enum { USING_PAD, USING_KEYS, USING_MOUSE };

/* A rectangle in the PS2's pixels, and the buttons a click on it presses. Returns 0, 1 with the
 * pointer over it, or 2 if it is clicked and presses nothing. */
extern CROSS int desktop_hot(int kind, int press, int x, int y, int w, int h);
extern CROSS int desktop_using(void);                 /* what the player used last */
extern CROSS int desktop_wheel(void);                 /* lines turned down; otherwise it presses up and down */
/* The four choices: the keyboard moves a highlight there instead of pressing buttons. Returns the
 * buttons it would press. */
extern CROSS int desktop_choice(void);
extern CROSS void desktop_arrow(int way, int x, int y, int alpha); /* over a button's symbol: right, down, left, up */
extern CROSS void desktop_key(int button, int x, int y, int size, int alpha); /* over a symbol in a text: circle, cross, square, triangle */
extern CROSS void desktop_stick_read(void);           /* the direction keys are the stick now */
extern CROSS void desktop_walk(int room);             /* and walk: in a room, slowly unless the player runs */
/* Where the pointer is. 0 if the mouse is not in use. */
extern CROSS int desktop_pointer(int *x, int *y);
extern int desktop_answer(int sel, int x, int y, int cw, int h); /* unk_205c98.c */
extern void desktop_choice_back(int slot);      /* unk_209240.c: the choice that means no, or CHOICE_LEAVE */
#define CHOICE_LEAVE 4
/* The battle map (btviewer.c). desktop_map_unit says what can be clicked, and returns what was: kinds
 * are those of func_battle_01F0F788. A click on the ground sends `mover` there with MAP_STICK, as
 * the stick would; the picture's edges push it too. MAP_ARRIVED is true once when it is there. */
struct BtEnv;
struct BtUnit;
extern struct BtUnit *desktop_map_unit(struct BtEnv *env, int kinds);
extern int desktop_map_stick(struct BtEnv *env, struct BtUnit *mover, int *angle, float *push);
extern int desktop_map_arrived(void);
#define MAP_STICK(env, mover, angle, push) desktop_map_stick(env, mover, angle, push)
#define MAP_ARRIVED() desktop_map_arrived()
#define DESKTOP_BACK(slot) desktop_choice_back(slot)
#define DESKTOP_NEXT() desktop_hot(HOT_NEXT, 0x20, -300, 0, 1112, 448)
#define DESKTOP_WALK(room) desktop_walk(room)
#else
#define DESKTOP_BACK(slot) ((void)0)
#define DESKTOP_NEXT() ((void)0)
#define DESKTOP_WALK(room) ((void)0)
#define MAP_STICK(env, mover, angle, push) func_battle_01F3E670((BtMapView *) (angle), (int) (push))
#define MAP_ARRIVED() 0
#endif

#endif
