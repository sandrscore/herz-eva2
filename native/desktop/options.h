#ifndef EVA2_DESKTOP_OPTIONS_H
#define EVA2_DESKTOP_OPTIONS_H
#include <stdbool.h>

/* What the player can press. The first 16 are the controller's buttons in the order
 * of the game's bits. Sticks are only bound on the keyboard. */
enum {
    PRESS_L2, PRESS_R2, PRESS_L1, PRESS_R1, PRESS_TRIANGLE, PRESS_CIRCLE, PRESS_CROSS, PRESS_SQUARE,
    PRESS_SELECT, PRESS_L3, PRESS_R3, PRESS_START, PRESS_UP, PRESS_RIGHT, PRESS_DOWN, PRESS_LEFT,
    PRESS_FAST, PAD_PRESSES,
    STICK_LEFT = PAD_PRESSES, STICK_RIGHT, STICK_UP, STICK_DOWN,
    STICK2_LEFT, STICK2_RIGHT, STICK2_UP, STICK2_DOWN, PRESSES
};
enum { PAD_TRIGGER = 0x100 };           /* added to an SDL axis, in Options.pad */

typedef struct {
    int fullscreen, vsync, sharp, card;      /* card: the graphics card draws */
    int resolution;                     /* its pixels for each of the PS2's, 0 to match the screen */
    int widescreen;                     /* as wide as the window */
    int hud_middle;                     /* in widescreen, the HUD stays in the 4:3 middle */
    int whole_stills;                   /* and story backgrounds are not cut, with black sides */
    int volume;                         /* percent */
    int cross_confirms;                 /* on a controller */
    int dead_zone, vibration;           /* percent */
    int fast_speed, fast_toggle;
    int key[PRESSES];                   /* SDL_Scancode */
    int pad[PAD_PRESSES];               /* SDL_GamepadButton, or a trigger */
} Options;

extern Options options;
extern const Options options_default;
extern const char *const press_names[PRESSES];

/* A text file of `name = value` lines. Lines it cannot use keep their default. */
void options_load(const char *path);
bool options_save(const char *path);

/* Bind an input. The action that had it takes over the old one, so none gets lost. */
void options_bind(int *list, int count, int press, int input);

#endif
