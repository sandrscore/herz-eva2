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
    HOT_ITEM,                       /* something the menu itself can highlight */
    HOT_BUBBLE,                     /* one of the four choices, highlighted by pointer.c */
    HOT_LIST,                       /* the list these belong to: back to it */
    HOT_MAP,                        /* the battle map: the pointer is its cursor, the direction keys still move it */
    HOT_SCROLL,                     /* the arrows of a list */
    HOT_FLOOR                       /* a room or a battle, to walk there: right click opens the choices */
};
enum { USING_PAD, USING_KEYS, USING_MOUSE };

/* A rectangle in the PS2's pixels, and the buttons a click on it presses. Returns 0, 1 with the
 * pointer over it, or 2 if it is clicked and presses nothing. */
extern CROSS int desktop_hot(int kind, int press, int x, int y, int w, int h);
/* Whether a menu may highlight what is chosen in it; `over` is whether the pointer is on one of its
 * things. With a controller always, with the mouse only then, and with the keyboard once a key has
 * been pressed in the menu. That first key only shows the highlight. */
extern CROSS int desktop_lit(int over);
extern CROSS int desktop_menu_opens(void);  /* the same for a new menu: only with a controller */
extern CROSS int desktop_using(void);                 /* what the player used last */
extern CROSS int desktop_wheel(void);                 /* lines turned down; otherwise it presses up and down */
/* The four choices take the keys for themselves. Returns the buttons they would press. */
extern CROSS int desktop_choice(void);
extern CROSS void desktop_arrow(int way, int x, int y, int alpha); /* the symbol on a choice: right, down, left, up */
extern CROSS void desktop_key(int symbol, int x, int y, int bright); /* a symbol in a text: circle, cross, square, triangle */
extern CROSS void desktop_stick_read(void);           /* the direction keys are the stick now */
extern CROSS int desktop_walk(int room);              /* and walk: 1 in a room, slowly unless the player runs, 2 in a battle. Returns the picture's number */
extern CROSS int desktop_running(void);               /* whether the player runs */
extern CROSS int desktop_click_held(void);            /* the number of the click while the left button is down, or 0 */
/* Walking to where the player clicked (walk.c). Whatever takes the player out of walking stops it. */
extern void desktop_walk_frame(void);
extern void desktop_walk_hand(int radius);
extern void desktop_walk_stick(int *angle, short *radius);
extern void desktop_walk_stop(void);
/* What a click is on: while `on`, hhmodel.c looks for the nearest model at a place of the screen. */
typedef struct DesktopPick {
    int on, seen;                   /* seen: a picture was drawn since */
    int skip;                       /* not this person */
    float x, y, w;                  /* w: the distance */
    int who;                        /* the person it is, or 0 */
    float corner[3][3];             /* the triangle: x, y and w of its corners, x and y times w */
    float screen[4][4];             /* the camera */
} DesktopPick;
extern DesktopPick desktop_aim;
/* What to call Start in a text. 0: as it is, 1: the name of a button, 2: of a key */
extern CROSS int desktop_start_name(char *name, int size);
/* Where the pointer is. 0 if the mouse is not in use. */
extern CROSS int desktop_pointer(int *x, int *y);
extern int desktop_answer(int sel, int cursor, int x, int y, int cw, int h); /* unk_205c98.c */
extern void desktop_choice_back(int slot);      /* unk_209240.c: the choice that means no, or CHOICE_LEAVE */
#define CHOICE_LEAVE 4
/* Battles (btviewer.c). In every frame in which the player can move the Eva, desktop_steer_frame. Then
 * desktop_steer is the stick, or the pointer while the left button is down. */
struct BtEnv;
struct BtUnit;
struct BtPos;
extern void desktop_steer_frame(void);
extern int desktop_steer(struct BtEnv *env, struct BtUnit *unit, int *angle, float *push);
/* The map: with the mouse, puts `mover` under the pointer and returns 1. The view then stays
 * (desktop_map_view, given where it would look). A click is Circle there. */
extern int desktop_map_aim(struct BtEnv *env, struct BtUnit *mover);
extern void desktop_map_view(struct BtEnv *env, struct BtPos *pos);
#define DESKTOP_STEER_FRAME() desktop_steer_frame()
#define DESKTOP_STEER(env, unit, angle, push) desktop_steer(env, unit, angle, push)
#define MAP_AIM(env, mover) desktop_map_aim(env, mover)
#define MAP_VIEW(env, pos) desktop_map_view(env, pos)
#define DESKTOP_BACK(slot) desktop_choice_back(slot)
#define DESKTOP_NEXT() desktop_hot(HOT_NEXT, 0x20, -300, 0, 1112, 448)
#define DESKTOP_WALK(room) desktop_walk(room)
#define DESKTOP_WALK_FRAME() desktop_walk_frame()
#define DESKTOP_WALK_HAND(stick) desktop_walk_hand((stick)->radius)
#define DESKTOP_WALK_STICK(stick) desktop_walk_stick(&(stick)->angle, &(stick)->radius)
#define DESKTOP_WALK_STOP() desktop_walk_stop()
#else
#define DESKTOP_BACK(slot) ((void)0)
#define DESKTOP_NEXT() ((void)0)
#define DESKTOP_WALK(room) ((void)0)
#define DESKTOP_WALK_FRAME() ((void)0)
#define DESKTOP_WALK_HAND(stick) ((void)0)
#define DESKTOP_WALK_STICK(stick) ((void)0)
#define DESKTOP_WALK_STOP() ((void)0)
#define DESKTOP_STEER_FRAME() ((void)0)
#define DESKTOP_STEER(env, unit, angle, push) func_battle_01F3E670((BtMapView *) (angle), (int) (push))
#define MAP_AIM(env, mover) 0
#define MAP_VIEW(env, pos) ((void)0)
#endif

#endif
