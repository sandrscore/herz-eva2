/* The player's settings and their file. */
#include "options.h"
#include "prompts.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

#define DEFAULTS { \
    .vsync = 1, .card = 1, .hd = 1, .widescreen = 1, .whole_stills = 1, .volume = 100, .voices = 100, .sounds = 100, .music = 100, .rumble = 1, .notices = 1, .discord = 1, .updates = 1, .vibration = 100, .fast_speed = 2, \
    .key = {SDL_SCANCODE_W, SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_LSHIFT, SDL_SCANCODE_CAPSLOCK, \
            SDL_SCANCODE_SPACE, SDL_SCANCODE_Q, SDL_SCANCODE_TAB, SDL_SCANCODE_M, SDL_SCANCODE_E, SDL_SCANCODE_F}, \
    .pad = {PAD_TRIGGER + SDL_GAMEPAD_AXIS_LEFT_TRIGGER, PAD_TRIGGER + SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, \
            SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_NORTH, \
            SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_BACK, \
            SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK, SDL_GAMEPAD_BUTTON_START, \
            SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_DOWN, \
            SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1}, \
}
Options options = DEFAULTS;
const Options options_default = DEFAULTS;

const char *const press_names[PAD_PRESSES] = {
    "L2", "R2", "L1", "R1", "Triangle", "Circle", "Cross", "Square", "Select", "L3", "R3", "Start",
    "Up", "Right", "Down", "Left", "Fast-forward",
};
const char *const action_names[KEY_ACTIONS] = {
    "Up", "Left", "Down", "Right", "Run", "Always run", "Confirm", "Back, skip", "Status menu", "Whole map", "Next Eva", "Fast-forward",
};

static const struct { const char *name; int *value, min, max; } numbers[] = {
    {"fullscreen", &options.fullscreen, 0, 1},
    {"vsync", &options.vsync, 0, 1},
    {"sharp picture", &options.sharp, 0, 1},
    {"graphics card", &options.card, 0, 1},
    {"resolution", &options.resolution, 0, 4},
    {"widescreen", &options.widescreen, 0, 1},
    {"hud in the middle", &options.hud_middle, 0, 1},
    {"whole story backgrounds", &options.whole_stills, 0, 1},
    {"hd textures", &options.hd, 0, 1},
    {"enhanced lighting", &options.lighting, 0, LIGHTING_COUNT - 1},
    {"frame interpolation", &options.motion, 0, 1},
    {"volume", &options.volume, 0, 100},
    {"voices", &options.voices, 0, 100},
    {"sounds", &options.sounds, 0, 100},
    {"music", &options.music, 0, 100},
    {"mono", &options.mono, 0, 1},
    {"passage of time", &options.time_speed, 0, 2},
    {"cross confirms", &options.cross_confirms, 0, 1},
    {"button prompts", &options.prompts, 0, PROMPTS_COUNT - 1},
    {"stick dead zone", &options.dead_zone, 0, 40},
    {"vibration on", &options.rumble, 0, 1},
    {"vibration", &options.vibration, 0, 100},
    {"fast-forward speed", &options.fast_speed, 2, 4},
    {"fast-forward toggles", &options.fast_toggle, 0, 1},
    {"caps lock walks", &options.caps_walks, 0, 1},
    {"skip opening", &options.skip_opening, 0, 1},
    {"achievement pop-ups", &options.notices, 0, 1},
    {"discord status", &options.discord, 0, 1},
    {"look for updates", &options.updates, 0, 1},
    {"cheats", &options.cheats, 0, 0xFFFF},
    {"developers' menu", &options.developers, 0, 1},
};

static void set(const char *name, const char *value)
{
    char *end;
    long n = SDL_strtol(value, &end, 10);
    for (unsigned i = 0; i < SDL_arraysize(numbers); i++)
        if (!strcmp(name, numbers[i].name) && end != value && n >= numbers[i].min && n <= numbers[i].max)
            *numbers[i].value = n;
    /* "key", not "keyboard", was for the keys until 2026-12-27, which were named after buttons. */
    SDL_Scancode key = SDL_GetScancodeFromName(value);
    for (int i = 0; i < KEY_ACTIONS; i++)
        if (!strncmp(name, "keyboard ", 9) && !strcmp(name + 9, action_names[i]) && key != SDL_SCANCODE_UNKNOWN)
            options.key[i] = key;
    for (int i = 0; i < PAD_PRESSES; i++) {
        if (strncmp(name, "pad ", 4) || strcmp(name + 4, press_names[i]))
            continue;
        SDL_GamepadButton button = SDL_GetGamepadButtonFromString(value);
        SDL_GamepadAxis axis = SDL_GetGamepadAxisFromString(value);
        if (button != SDL_GAMEPAD_BUTTON_INVALID)
            options.pad[i] = button;
        else if (axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
            options.pad[i] = PAD_TRIGGER + axis;
    }
}

void options_load(const char *path)
{
    char *text = path ? SDL_LoadFile(path, NULL) : NULL, *rest = text;
    options = options_default;
    for (char *line; rest && (line = SDL_strtok_r(rest, "\r\n", &rest));) {
        char *value = strstr(line, " = ");
        if (value)
            *value = 0, set(line, value + 3);
    }
    SDL_free(text);
}

bool options_save(const char *path)
{
    SDL_IOStream *to = path ? SDL_IOFromFile(path, "wb") : NULL;
    if (!to)
        return false;
    for (unsigned i = 0; i < SDL_arraysize(numbers); i++)
        SDL_IOprintf(to, "%s = %d\n", numbers[i].name, *numbers[i].value);
    for (int i = 0; i < KEY_ACTIONS; i++)
        SDL_IOprintf(to, "keyboard %s = %s\n", action_names[i], SDL_GetScancodeName(options.key[i]));
    for (int i = 0; i < PAD_PRESSES; i++)
        SDL_IOprintf(to, "pad %s = %s\n", press_names[i], options.pad[i] >= PAD_TRIGGER ?
                     SDL_GetGamepadStringForAxis(options.pad[i] - PAD_TRIGGER) : SDL_GetGamepadStringForButton(options.pad[i]));
    return SDL_CloseIO(to);
}

void options_bind(int *list, int count, int press, int input)
{
    for (int i = 0; i < count; i++)
        if (list[i] == input)
            list[i] = list[press];
    list[press] = input;
}
