#ifndef EVA2_DESKTOP_OPTIONS_H
#define EVA2_DESKTOP_OPTIONS_H
#include <stdbool.h>

/* What a controller can press. The first 16 are the buttons in the order of the game's bits. */
enum {
    PRESS_L2, PRESS_R2, PRESS_L1, PRESS_R1, PRESS_TRIANGLE, PRESS_CIRCLE, PRESS_CROSS, PRESS_SQUARE,
    PRESS_SELECT, PRESS_L3, PRESS_R3, PRESS_START, PRESS_UP, PRESS_RIGHT, PRESS_DOWN, PRESS_LEFT,
    PRESS_FAST, PAD_PRESSES
};
/* What the keyboard does. input.c turns it into buttons and the stick, depending on where the game is. */
enum {
    DO_UP, DO_LEFT, DO_DOWN, DO_RIGHT, DO_RUN, DO_ALWAYS_RUN, DO_CONFIRM, DO_BACK, DO_STATUS, DO_MAP, DO_NEXT, DO_FAST, KEY_ACTIONS
};
enum { PAD_TRIGGER = 0x100 };           /* added to an SDL axis, in Options.pad */

enum { LIGHTING_ORIGINAL, LIGHTING_ENHANCED, LIGHTING_ADVANCED, LIGHTING_COUNT };

typedef struct {
    int fullscreen, vsync, sharp, card;      /* card: the graphics card draws */
    int resolution;                     /* its pixels for each of the PS2's, 0 to match the screen */
    int widescreen;                     /* as wide as the window */
    int hud_middle;                     /* in widescreen, the HUD stays in the 4:3 middle */
    int whole_stills;                   /* and story backgrounds are not cut, with black sides */
    int hd;                             /* the HD pack's textures, if there is one */
    int lighting;                       /* LIGHTING_*, on the graphics card */
    int motion;                         /* pictures between the game's steps for a fast screen, on the graphics card */
    int volume, voices, sounds, music;  /* percent. volume: of all of it */
    int mono;
    int time_speed;                     /* of the game's clock: 0 normal, 1 fast, 2 slow */
    int cross_confirms;                 /* on a controller */
    int prompts;                        /* the buttons shown: PROMPTS_AUTO and so on, in prompts.h */
    int rumble;                         /* vibration, on or off */
    int dead_zone, vibration;           /* percent. vibration: how strong */
    int fast_speed, fast_toggle;
    int caps_walks;                     /* with Caps Lock on the player walks, and runs with it off */
    int skip_opening;                   /* the program starts at the title screen */
    int notices;                        /* a card for each achievement, when it is earned */
    int discord;                        /* what the player is doing is shown there */
    int updates;                        /* look for a new version at each start */
    int extras;                         /* the Extras page has more than the mods: cheats and the like. Off at every start, so not in the file */
    int cheats;                         /* what it keeps on: HOLD_* in cheats.h. Nothing without `extras` */
    int developers;                     /* and it has the developers' own menu. Only in the file */
    int key[KEY_ACTIONS];               /* SDL_Scancode */
    int pad[PAD_PRESSES];               /* SDL_GamepadButton, or a trigger */
} Options;

extern Options options;
extern const Options options_default;
extern const char *const press_names[PAD_PRESSES], *const action_names[KEY_ACTIONS];

/* A text file of `name = value` lines. Lines it cannot use keep their default. */
void options_load(const char *path);
bool options_save(const char *path);

/* Bind an input. The action that had it takes over the old one, so none gets lost. */
void options_bind(int *list, int count, int press, int input);

#endif
