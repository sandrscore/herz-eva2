/* The settings menu: Escape, or both sticks clicked. */
#include "overlay.h"
#include "input.h"
#include "options.h"
#include "desktop_pointer.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef enum { MAIN, PICTURE, SOUND, CONTROLS, FAST, BUTTONS, KEYBOARD, LEAVE, PAGES } Page;
typedef enum { GO, CHOICE, PERCENT, TIMES, BIND, RESET, BACK, QUIT } Kind;
typedef struct { Kind kind; const char *label; int *value, page; const char *const *choices; const char *hint; int max; } Row;

static const char *const off_on[] = {"Off", "On"};
static const char *const smooth_sharp[] = {"Smooth", "Sharp"};
static const char *const card[] = {"Processor", "Graphics card"};
static const char *const resolution[] = {"Match screen", "Original", "2x", "3x", "4x"};
static const char *const hud[] = {"Screen edges", "4:3 area"};
static const char *const stills[] = {"Fill screen", "Show whole"};
static const char *const confirm[] = {"Circle", "Cross"};
static const char *const hold_press[] = {"Hold", "Press once"};

static const Row main_rows[] = {
    {.kind = BACK, .label = "Continue", .hint = "Back to the game."},
    {.kind = GO, .label = "Picture", .page = PICTURE, .hint = "Fullscreen, widescreen and resolution."},
    {.kind = GO, .label = "Sound", .page = SOUND, .hint = "Volume."},
    {.kind = GO, .label = "Controls", .page = CONTROLS, .hint = "Buttons, keys, sticks and vibration."},
    {.kind = GO, .label = "Fast-forward", .page = FAST, .hint = "Speed, and how its button works."},
    {.kind = GO, .label = "Quit the game", .page = LEAVE, .hint = "Unsaved progress will be lost."},
};
static const Row picture_rows[] = {
    {.kind = CHOICE, .label = "Fullscreen", .value = &options.fullscreen, .choices = off_on, .max = 1, .hint = "F11 also switches."},
    {.kind = CHOICE, .label = "Widescreen", .value = &options.widescreen, .choices = off_on, .max = 1, .hint = "Fills a wide window. Movies stay 4:3."},
    {.kind = CHOICE, .label = "HUD in widescreen", .value = &options.hud_middle, .choices = hud, .max = 1, .hint = "Where the A.T. bars, clock and small map go."},
    {.kind = CHOICE, .label = "Story backgrounds", .value = &options.whole_stills, .choices = stills, .max = 1, .hint = "Whole: nothing cut off, but black sides."},
    {.kind = CHOICE, .label = "Vsync", .value = &options.vsync, .choices = off_on, .max = 1, .hint = "Even motion, without torn pictures."},
    {.kind = CHOICE, .label = "Scaling", .value = &options.sharp, .choices = smooth_sharp, .max = 1, .hint = "Sharp keeps the pixels' edges."},
    {.kind = CHOICE, .label = "Resolution", .value = &options.resolution, .choices = resolution, .max = 4, .hint = "You see it once you go back to the game."},
    {.kind = CHOICE, .label = "Drawn by", .value = &options.card, .choices = card, .max = 1, .hint = "Processor: only the original size, in 4:3."},
    {.kind = BACK, .label = "Back"},
};
static const Row sound_rows[] = {
    {.kind = PERCENT, .label = "Volume", .value = &options.volume, .max = 100},
    {.kind = BACK, .label = "Back"},
};
static const Row control_rows[] = {
    {.kind = CHOICE, .label = "Confirm with", .value = &options.cross_confirms, .choices = confirm, .max = 1,
     .hint = "On a controller. The other one cancels."},
    {.kind = PERCENT, .label = "Stick dead zone", .value = &options.dead_zone, .max = 40, .hint = "Raise it if you walk by yourself."},
    {.kind = PERCENT, .label = "Vibration", .value = &options.vibration, .max = 100},
    {.kind = GO, .label = "Controller buttons", .page = BUTTONS},
    {.kind = GO, .label = "Keyboard keys", .page = KEYBOARD},
    {.kind = BACK, .label = "Back"},
};
static const Row fast_rows[] = {
    {.kind = TIMES, .label = "Speed", .value = &options.fast_speed, .max = 4, .hint = "Busy scenes may not reach the higher ones."},
    {.kind = CHOICE, .label = "Button", .value = &options.fast_toggle, .choices = hold_press, .max = 1, .hint = "Choose the button under Controls."},
    {.kind = BACK, .label = "Back"},
};
static const Row leave_rows[] = {
    {.kind = BACK, .label = "Keep playing", .hint = "Unsaved progress will be lost if you quit."},
    {.kind = QUIT, .label = "Quit", .hint = "Unsaved progress will be lost."},
};
static const struct { const char *title; const Row *rows; int count; } pages[PAGES] = {
#define ROWS(r) r, SDL_arraysize(r)
    [MAIN] = {"PAUSED", ROWS(main_rows)}, [PICTURE] = {"PICTURE", ROWS(picture_rows)}, [SOUND] = {"SOUND", ROWS(sound_rows)},
    [CONTROLS] = {"CONTROLS", ROWS(control_rows)}, [FAST] = {"FAST-FORWARD", ROWS(fast_rows)}, [LEAVE] = {"QUIT THE GAME?", ROWS(leave_rows)},
    [BUTTONS] = {"CONTROLLER BUTTONS", NULL, PAD_PRESSES + 2}, [KEYBOARD] = {"KEYBOARD KEYS", NULL, KEY_ACTIONS + 2},
};
static const Page parents[PAGES] = {[BUTTONS] = CONTROLS, [KEYBOARD] = CONTROLS};

static Page page;
static int rows[PAGES];                 /* the chosen row of each page */
static bool catching;                   /* the next key or button is bound */
static bool stick_out;                  /* the stick has moved the choice */
static SDL_GamepadButton held;          /* repeats */
static Uint64 repeat_at;
static int tops[PAGES];                 /* the first row shown */
static bool mouse;                      /* used last */
static bool lit;                        /* without it: the chosen row is highlighted */
static float mouse_x, mouse_y, view = 640;
enum { WIDTH = 560, TOP = 96, STEP = 24, SHOWN = 12 };
static OverlayState state;

static const char *const key_hints[KEY_ACTIONS] = {
    "Walk and choose. The arrow keys always work too.", "Walk and choose. The arrow keys always work too.",
    "Walk and choose. The arrow keys always work too.", "Walk and choose. The arrow keys always work too.",
    "Hold it to run, or to walk while always running.", "Press once to run without holding a key.",
    "Also Enter, and the left mouse button.", "Hold it to skip. Also Backspace and the right mouse button.",
    "Status, secrets and the game's own options.", "In a battle: the whole map, or the UN forces.",
    "On the battle map: go to the next Eva.", "Speed and hold or toggle are under Fast-forward.",
};

static Row row_at(int i)
{
    if (pages[page].rows)
        return pages[page].rows[i];
    if (i < pages[page].count - 2)
        return (Row){.kind = BIND, .label = page == KEYBOARD ? action_names[i] : press_names[i],
                     .hint = page == KEYBOARD ? key_hints[i] : "Taken buttons and keys change places."};
    return i == pages[page].count - 1 ? (Row){.kind = BACK, .label = "Back"} :
        (Row){.kind = RESET, .label = "Reset all", .hint = page == KEYBOARD ? "The keys from the start." : "The buttons from the start."};
}

void overlay_open(void)
{
    page = MAIN, state = OVERLAY_OPEN;
    memset(rows, 0, sizeof(rows)), memset(tops, 0, sizeof(tops));
    mouse = false, lit = desktop_using() == USING_PAD;
    catching = stick_out = false, held = SDL_GAMEPAD_BUTTON_INVALID;
}

static void back(void)
{
    if (page == MAIN)
        state = OVERLAY_CLOSED;
    page = parents[page];
}

static void change(int by)
{
    Row r = row_at(rows[page]);
    if (r.kind == CHOICE)
        *r.value = (*r.value + by + r.max + 1) % (r.max + 1);
    if (r.kind == PERCENT)
        *r.value = SDL_clamp(*r.value + by * 5, 0, r.max);
    if (r.kind == TIMES)
        *r.value = SDL_clamp(*r.value + by, 2, r.max);
}

static void choose(void)
{
    Row r = row_at(rows[page]);
    switch (r.kind) {
    case GO: page = r.page, rows[page] = tops[page] = 0; break;
    case CHOICE: change(1); break;
    case BIND: catching = true; break;
    case RESET:
        if (page == KEYBOARD)
            memcpy(options.key, options_default.key, sizeof(options.key));
        else
            memcpy(options.pad, options_default.pad, sizeof(options.pad));
        break;
    case BACK: back(); break;
    case QUIT: state = OVERLAY_QUIT; break;
    default: break;
    }
}

static void scroll(int to) { tops[page] = SDL_clamp(to, 0, SDL_max(pages[page].count - SHOWN, 0)); }

static void move(int by)
{
    rows[page] = (rows[page] + by + pages[page].count) % pages[page].count;
    scroll(rows[page] - SHOWN / 2);
}

/* The row under the pointer, or -1 */
static int pointed(void)
{
    float left = (view - WIDTH) / 2;
    int i = (int)floorf((mouse_y - TOP) / STEP);
    return mouse_x >= left && mouse_x < left + WIDTH && i >= 0 && i < SHOWN && tops[page] + i < pages[page].count ? tops[page] + i : -1;
}

/* As in the game: with the mouse only the row under it is highlighted. */
static bool highlighted(void) { return mouse ? pointed() >= 0 : lit; }

static bool adjustable(Kind kind) { return kind == CHOICE || kind == PERCENT || kind == TIMES; }

/* The rows with a value have an arrow on both sides of it. A click left of the middle of the two
 * goes back, one anywhere else on the row goes on. */
static float value_left(const char *value) { return (view + WIDTH) / 2 - 8 - 16 * (strlen(value) + 4.0f); }
static void value_of(Row row, int i, char *value, size_t size);

static void click(int i)
{
    char value[64];
    Row r = row_at(i);
    rows[page] = i;
    value_of(r, i, value, sizeof(value));
    float x = value_left(value), end = (view + WIDTH) / 2;
    if (adjustable(r.kind))
        change(mouse_x >= x - 8 && mouse_x < (x + end) / 2 ? -1 : 1);
    else
        choose();
}

static void mouse_event(const SDL_Event *e)
{
    if (e->type == SDL_EVENT_MOUSE_MOTION)
        mouse_x = e->motion.x, mouse_y = e->motion.y;
    if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        mouse_x = e->button.x, mouse_y = e->button.y;
    if (e->type == SDL_EVENT_MOUSE_MOTION)      /* a click does not bring the pointer back */
        mouse = true;
    if (catching) {                             /* a click elsewhere is no key */
        if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            catching = false;
        return;
    }
    if (e->type == SDL_EVENT_MOUSE_WHEEL) {
        int by = e->wheel.y > 0 ? 1 : e->wheel.y < 0 ? -1 : 0;
        Kind kind = row_at(rows[page]).kind;
        if (pages[page].count > SHOWN)
            scroll(tops[page] - by);
        else if (mouse && pointed() == rows[page] && (kind == PERCENT || kind == TIMES))
            change(by);
    }
    int i = mouse ? pointed() : -1;
    if (i >= 0)
        rows[page] = i;
    if (e->type != SDL_EVENT_MOUSE_BUTTON_DOWN)
        return;
    if (e->button.button == SDL_BUTTON_RIGHT || e->button.button == SDL_BUTTON_X1)
        back();
    else if (e->button.button == SDL_BUTTON_LEFT && i >= 0)
        click(i);
}

bool overlay_pointer(float *x, float *y)
{
    *x = mouse_x, *y = mouse_y;
    return mouse;
}

static void button(SDL_GamepadButton b)
{
    /* The buttons that confirm and cancel in the game's own menus, before any rebinding */
    SDL_GamepadButton yes = options.cross_confirms ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST;
    SDL_GamepadButton no = options.cross_confirms ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH;
    switch (b) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: move(-1); break;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: move(1); break;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: change(-1); break;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: change(1); break;
    case SDL_GAMEPAD_BUTTON_START: state = OVERLAY_CLOSED; break;
    default:
        if (b == yes)
            choose();
        else if (b == no)
            back();
    }
}

static void press(SDL_GamepadButton b)
{
    bool arrow = b >= SDL_GAMEPAD_BUTTON_DPAD_UP && b <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
    held = arrow ? b : SDL_GAMEPAD_BUTTON_INVALID;
    repeat_at = SDL_GetTicks() + 400;
    button(b);
}

static void bind_pad(int input)
{
    options_bind(options.pad, PAD_PRESSES, rows[page], input);
    catching = false;
}

OverlayState overlay_event(const SDL_Event *e)
{
    SDL_Scancode key = e->type == SDL_EVENT_KEY_DOWN ? e->key.scancode : SDL_SCANCODE_UNKNOWN;
    const int *mine = options.key;
    if (e->type == SDL_EVENT_MOUSE_MOTION || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN || e->type == SDL_EVENT_MOUSE_WHEEL) {
        mouse_event(e);
        return state;
    }
    if (key || e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        lit = highlighted() || catching, mouse = false;
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        lit = true;
    if (key && !lit && key != SDL_SCANCODE_ESCAPE && key != SDL_SCANCODE_BACKSPACE && (int)key != mine[DO_BACK]) {
        lit = true;                             /* the first key only shows what is chosen */
        return state;
    }
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        if (catching && page == BUTTONS)
            bind_pad(e->gbutton.button);
        else if (!catching)
            press(e->gbutton.button);
    } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_UP) {
        if (e->gbutton.button == held)
            held = SDL_GAMEPAD_BUTTON_INVALID;
    } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION) {
        bool trigger = e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || e->gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
        if (trigger && catching && page == BUTTONS && e->gaxis.value >= 16384)
            bind_pad(PAD_TRIGGER + e->gaxis.axis);
        if (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY && SDL_abs(e->gaxis.value) < 8000)
            stick_out = false, held = SDL_GAMEPAD_BUTTON_INVALID;
        else if (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY && SDL_abs(e->gaxis.value) > 20000 && !stick_out && !catching)
            stick_out = true, press(e->gaxis.value < 0 ? SDL_GAMEPAD_BUTTON_DPAD_UP : SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    } else if (catching && key) {
        if (e->key.repeat)
            return state;
        if (key != SDL_SCANCODE_ESCAPE && (page != KEYBOARD || key == SDL_SCANCODE_F10 || key == SDL_SCANCODE_F11))
            return state;
        if (key != SDL_SCANCODE_ESCAPE)
            options_bind(options.key, KEY_ACTIONS, rows[page], key);
        catching = false;
    } else if (key == SDL_SCANCODE_UP || key == SDL_SCANCODE_DOWN) {
        move(key == SDL_SCANCODE_UP ? -1 : 1);
    } else if (key == SDL_SCANCODE_LEFT || key == SDL_SCANCODE_RIGHT) {
        change(key == SDL_SCANCODE_LEFT ? -1 : 1);
    } else if (!e->key.repeat && (key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER)) {
        choose();
    } else if (!e->key.repeat && (key == SDL_SCANCODE_ESCAPE || key == SDL_SCANCODE_BACKSPACE)) {
        back();
    } else if (key && ((int)key == mine[DO_UP] || (int)key == mine[DO_DOWN])) {
        move((int)key == mine[DO_UP] ? -1 : 1);
    } else if (key && ((int)key == mine[DO_LEFT] || (int)key == mine[DO_RIGHT])) {
        change((int)key == mine[DO_LEFT] ? -1 : 1);
    } else if (key && !e->key.repeat && (int)key == mine[DO_CONFIRM]) {
        choose();
    } else if (key && !e->key.repeat && (int)key == mine[DO_BACK]) {
        back();
    }
    return state;
}

static const char *pad_name(int input)
{
    static const char *const names[SDL_GAMEPAD_BUTTON_COUNT] = {
        "Bottom button", "Right button", "Left button", "Top button", "Back", "Guide", "Start", "Left stick click", "Right stick click",
        "Left bumper", "Right bumper", "D-pad up", "D-pad down", "D-pad left", "D-pad right", "Extra button",
        "Right paddle 1", "Left paddle 1", "Right paddle 2", "Left paddle 2", "Touchpad"};
    static const char *const labels[] = {NULL, "A", "B", "X", "Y", "Cross", "Circle", "Square", "Triangle"};
    SDL_Gamepad *pad = desktop_gamepad(0);
    if (input >= PAD_TRIGGER)
        return input - PAD_TRIGGER == SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? "Left trigger" : "Right trigger";
    if (input < 0 || input >= SDL_GAMEPAD_BUTTON_COUNT)
        return "-";
    unsigned label = pad ? SDL_GetGamepadButtonLabel(pad, input) : 0;
    return label && label < SDL_arraysize(labels) ? labels[label] : names[input] ? names[input] : "Extra button";
}

static void text(SDL_Renderer *r, float size, float x, float y, const char *s)
{
    SDL_SetRenderScale(r, size, size);
    SDL_RenderDebugText(r, x / size, y / size, s);
    SDL_SetRenderScale(r, 1, 1);
}

static void orange(SDL_Renderer *r) { SDL_SetRenderDrawColor(r, 255, 144, 0, 255); }

static void value_of(Row row, int i, char *value, size_t size)
{
    value[0] = 0;
    if (row.kind == CHOICE)
        snprintf(value, size, "%s", row.choices[*row.value]);
    if (row.kind == PERCENT)
        snprintf(value, size, "%d%%", *row.value);
    if (row.kind == TIMES)
        snprintf(value, size, "%dx", *row.value);
    if (row.kind == BIND)
        snprintf(value, size, "%s", catching && i == rows[page] ? "press now..." :
                 page == KEYBOARD ? SDL_GetScancodeName(options.key[i]) : pad_name(options.pad[i]));
}

void overlay_draw(SDL_Renderer *r)
{
    int wide = 640;
    SDL_GetRenderLogicalPresentation(r, &wide, NULL, NULL);
    view = wide;
    const float LEFT = (view - WIDTH) / 2;
    int count = pages[page].count, chosen = highlighted() || catching ? rows[page] : -1;
    int first = tops[page];
    char value[64];
    if (held != SDL_GAMEPAD_BUTTON_INVALID && SDL_GetTicks() >= repeat_at)
        repeat_at = SDL_GetTicks() + 80, button(held);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 200);
    SDL_RenderFillRect(r, NULL);
    orange(r);
    SDL_RenderFillRect(r, &(SDL_FRect){LEFT, 72, WIDTH, 3});
    SDL_RenderFillRect(r, &(SDL_FRect){LEFT, 400, WIDTH, 3});
    text(r, 3, LEFT, 40, pages[page].title);
    if (first > 0)
        text(r, 1, LEFT + WIDTH / 2 - 16, TOP - 12, "more");
    if (first + SHOWN < count)
        text(r, 1, LEFT + WIDTH / 2 - 16, TOP + SHOWN * STEP + 2, "more");
    for (int i = first; i < count && i < first + SHOWN; i++) {
        Row row = row_at(i);
        float y = TOP + (i - first) * STEP;
        value_of(row, i, value, sizeof(value));
        orange(r);
        if (i == chosen) {
            SDL_RenderFillRect(r, &(SDL_FRect){LEFT, y, WIDTH, STEP - 2});
            SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        } else {
            SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
        }
        text(r, 2, LEFT + 8, y + 3, row.label);
        text(r, 2, LEFT + WIDTH - 8 - 16 * (float)strlen(value) - (mouse && adjustable(row.kind) ? 32 : 0), y + 3, value);
        if (mouse && adjustable(row.kind)) {
            text(r, 2, value_left(value), y + 3, "<");
            text(r, 2, LEFT + WIDTH - 24, y + 3, ">");
        }
    }
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    const char *hint = catching ? page == KEYBOARD ? "Press a key. Escape cancels." : "Press a button. Escape on the keyboard cancels." : chosen < 0 ? NULL : row_at(chosen).hint;
    if (hint)
        text(r, 1.5f, LEFT, 414, hint);
    SDL_SetRenderDrawColor(r, 160, 160, 160, 255);
    if (mouse)
        snprintf(value, sizeof(value), "Click: choose   Right click: back   %s", count > SHOWN ? "Wheel: more" : "< >: change");
    else if (desktop_gamepad(0))
        snprintf(value, sizeof(value), "%s: choose   %s: back   Start: play",
                 pad_name(options.cross_confirms ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST),
                 pad_name(options.cross_confirms ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH));
    else
        snprintf(value, sizeof(value), "%s: choose   Escape: back   Arrows: change", SDL_GetScancodeName(options.key[DO_CONFIRM]));
    text(r, strlen(value) > 46 ? 1 : 1.5f, LEFT, 438, value);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
}
