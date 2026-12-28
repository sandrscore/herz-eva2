/* The names of a controller's buttons, by the kind of controller. */
#include "prompts.h"
#include "desktop_pointer.h"
#include "input.h"
#include "options.h"
#include <string.h>

enum { LETTERS = 10 };                          /* bottom, right, left, top, L1, R1, L2, R2, start, back */
static const char *const names[PROMPTS_KEYS][LETTERS] = {
    [PROMPTS_PLAYSTATION] = {"Cross", "Circle", "Square", "Triangle", "L1", "R1", "L2", "R2", "Start", "Select"},
    [PROMPTS_XBOX] = {"A", "B", "X", "Y", "LB", "RB", "LT", "RT", "Menu", "View"},
    [PROMPTS_STEAM] = {"A", "B", "X", "Y", "L1", "R1", "L2", "R2", "Menu", "View"},
    [PROMPTS_SWITCH] = {"B", "A", "Y", "X", "L", "R", "ZL", "ZR", "+", "-"},
};

static int style_of(SDL_Gamepad *pad)
{
    switch (SDL_GetGamepadType(pad)) {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5:
        return PROMPTS_PLAYSTATION;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
        return PROMPTS_SWITCH;
    case SDL_GAMEPAD_TYPE_STEAM:
        return PROMPTS_STEAM;
    default:                                    /* others mostly copy Xbox */
        return SDL_GetGamepadVendor(pad) == 0x28DE ? PROMPTS_STEAM : PROMPTS_XBOX;
    }
}

int prompts_pad_style(void)
{
    static int last = PROMPTS_PLAYSTATION;      /* it stays when the controller is unplugged */
    SDL_Gamepad *pad = desktop_gamepad_used();
    if (options.prompts != PROMPTS_AUTO && options.prompts != PROMPTS_KEYS)
        return options.prompts;
    if (pad)
        last = style_of(pad);
    return last;
}

int prompts_style(void)
{
    if (options.prompts == PROMPTS_KEYS || (options.prompts == PROMPTS_AUTO && desktop_using() != USING_PAD))
        return PROMPTS_KEYS;
    return prompts_pad_style();
}

static int letter_of(int input)
{
    static const int inputs[LETTERS] = {
        SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_NORTH,
        SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PAD_TRIGGER + SDL_GAMEPAD_AXIS_LEFT_TRIGGER,
        PAD_TRIGGER + SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_BACK};
    for (int i = 0; i < LETTERS; i++)
        if (inputs[i] == input)
            return i;
    return -1;
}

const char *prompts_name(int input)
{
    static const char *const others[SDL_GAMEPAD_BUTTON_COUNT] = {
        [SDL_GAMEPAD_BUTTON_GUIDE] = "Guide", [SDL_GAMEPAD_BUTTON_LEFT_STICK] = "Left stick click",
        [SDL_GAMEPAD_BUTTON_RIGHT_STICK] = "Right stick click", [SDL_GAMEPAD_BUTTON_DPAD_UP] = "D-pad up",
        [SDL_GAMEPAD_BUTTON_DPAD_DOWN] = "D-pad down", [SDL_GAMEPAD_BUTTON_DPAD_LEFT] = "D-pad left",
        [SDL_GAMEPAD_BUTTON_DPAD_RIGHT] = "D-pad right", [SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1] = "Right paddle 1",
        [SDL_GAMEPAD_BUTTON_LEFT_PADDLE1] = "Left paddle 1", [SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2] = "Right paddle 2",
        [SDL_GAMEPAD_BUTTON_LEFT_PADDLE2] = "Left paddle 2", [SDL_GAMEPAD_BUTTON_TOUCHPAD] = "Touchpad"};
    int i = letter_of(input);
    if (i >= 0)
        return names[prompts_pad_style()][i];
    if (input < 0 || input >= SDL_GAMEPAD_BUTTON_COUNT)
        return "-";
    return others[input] ? others[input] : "Extra button";
}

const char *prompts_mark(int input)
{
    static const char *const signs[] = {"x", "o", "s", "t"};
    int i = letter_of(input), style = prompts_pad_style();
    if (i >= 0 && i < 4 && style == PROMPTS_PLAYSTATION)
        return signs[i];
    if (i >= 8 && style != PROMPTS_SWITCH)
        return i == 8 ? "=" : "-";
    if (i >= 0)
        return names[style][i];
    switch (input) {
    case SDL_GAMEPAD_BUTTON_LEFT_STICK: return "L3";
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return "R3";
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return "^";
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return "v";
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return "<";
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return ">";
    case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: return "R4";
    case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: return "L4";
    case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: return "R5";
    case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: return "L5";
    }
    return "";
}

/* A text that says START. Returns 0 to leave it, 1 for the name of a button and 2 for a key. */
CROSS int desktop_start_name(char *name, int size)
{
    int style = prompts_style(), input = options.pad[PRESS_START];
    if (style == PROMPTS_KEYS) {
        SDL_strlcpy(name, SDL_GetScancodeName(options.key[DO_STATUS]), size);
        SDL_strupr(name);
        return 2;
    }
    if (style == PROMPTS_PLAYSTATION && input == SDL_GAMEPAD_BUTTON_START)
        return 0;
    SDL_strlcpy(name, prompts_name(input), size);
    if (input == SDL_GAMEPAD_BUTTON_START)
        SDL_strupr(name);
    return 1;
}
