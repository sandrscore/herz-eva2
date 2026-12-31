#include "input.h"
#include "cheats.h"
#include "options.h"
#include "platform.h"
#include "pointer.h"
#include "desktop_pointer.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef EVA2_GAME
/* Game storage normally supplied by the EE image. */
PadState D_00215BC0[PAD_MAX];
unsigned short D_00215804, D_00215808, D_0021580A, D_00215814, D_00215816;
unsigned short D_0021580C = 0x1234, D_00215806 = 0x2345;
unsigned short D_0021580E = 0x3456, D_00215820 = 0x4567;
float D_00215810, D_00215818;
int D_0021581C, D_00215824;
int D_001D3A30 = 88, D_001D3A34 = 168;
float D_001D39B0[32] = {
    1.0f, 1.0f, 0.9921879768f, 0.9825919867f,
    0.9713999629f, 0.9607349634f, 0.944896996f, 0.9299159646f,
    0.9062539935f, 0.8849519491f, 0.8571189642f, 0.8381729722f,
    0.8081309795f, 0.801707983f, 0.8093469739f, 0.8052539825f,
    0.8037079573f, 0.8081819415f, 0.8165179491f, 0.8324199915f,
    0.860976994f, 0.8861339688f, 0.9054939747f, 0.9249999523f,
    0.9465429783f, 0.9592149854f, 0.9727469683f, 0.9830309749f,
    0.9921879768f, 1.0f, 1.0f, 1.0f,
};
#endif

extern CROSS void func_00105868(void); /* advance both ports and publish buttons */
extern CROSS void func_00105C28(PadState *pad);

#ifndef EVA2_GAME       /* the game has math.c */
CROSS float func_001B5378(float y, float x) { return atan2f(y, x); }
#endif

#ifdef EVA2_GAME
extern int D_001DCCC8[4];       /* the buttons of the choice bubbles: right, bottom, left, top */
#endif

/* Bit i stands for press i of options.h. The first 16 are the bits of PadState. */
enum {
    TRIANGLE = 1 << PRESS_TRIANGLE, CIRCLE = 1 << PRESS_CIRCLE, CROSS_ = 1 << PRESS_CROSS, SQUARE = 1 << PRESS_SQUARE,
    START = 1 << PRESS_START, UP = 1 << PRESS_UP, RIGHT = 1 << PRESS_RIGHT, DOWN = 1 << PRESS_DOWN, LEFT = 1 << PRESS_LEFT,
    FAST = 1 << PRESS_FAST
};

/* Keyboard and mouse: bit i stands for action i of options.h, and two more. */
enum { DO_CLICK = KEY_ACTIONS, DO_CLICK_BACK, ACTIONS };
#define DO(action) (1u << DO_##action)
enum { WAYS = 1 << DO_UP | 1 << DO_LEFT | 1 << DO_DOWN | 1 << DO_RIGHT };

/* The buttons of the actions. The directions are the stick where the game reads it. */
static const unsigned buttons[ACTIONS] = {
    [DO_UP] = UP, [DO_LEFT] = LEFT, [DO_DOWN] = DOWN, [DO_RIGHT] = RIGHT, [DO_CONFIRM] = CIRCLE, [DO_BACK] = CROSS_,
    [DO_STATUS] = START, [DO_MAP] = TRIANGLE, [DO_NEXT] = SQUARE, [DO_CLICK_BACK] = CROSS_,
};

/* These keys work as well, unless the player gives them something else to do. */
static const struct { SDL_Scancode key; int action; } also[] = {
    {SDL_SCANCODE_UP, DO_UP}, {SDL_SCANCODE_LEFT, DO_LEFT}, {SDL_SCANCODE_DOWN, DO_DOWN}, {SDL_SCANCODE_RIGHT, DO_RIGHT},
    {SDL_SCANCODE_RETURN, DO_CONFIRM}, {SDL_SCANCODE_KP_ENTER, DO_CONFIRM}, {SDL_SCANCODE_BACKSPACE, DO_BACK},
    {SDL_SCANCODE_RSHIFT, DO_RUN},
};

static SDL_Gamepad *pads[PAD_MAX];
static bool keyboard_enabled, focused;
static bool taken;                      /* the bar has all input, and the game none */
static bool keys[SDL_SCANCODE_COUNT];
static unsigned clicks;                 /* the mouse buttons held, as actions */
static int click_number;
static struct { int at; float x, y, turn, tilt; unsigned keys, taps, pad; bool done; } fly = {.at = -1000};    /* the free camera. at: when it last asked */
static unsigned taps, pad_taps[PAD_MAX];
static unsigned stale;                  /* actions held since the game was somewhere else */
static unsigned click_press;            /* what the held click presses */
static bool always_run;
static int using;                       /* USING_PAD and so on */
static int pad_used;                    /* its port */
static unsigned script;                 /* the buttons a test holds */
static int reads, stick_at, walk_at, choice_at, room;   /* when the game last asked, in pad reads; room: desktop_walk's */
static unsigned choice_press;
static bool lit;                        /* the keyboard has shown what is chosen in the menu */
static int items_at;                    /* when there last was a menu that highlights */
static unsigned ignored[PAD_MAX];       /* held since the menu closed */
static struct { unsigned char small, large; Uint64 again; } motors[PAD_MAX];

enum { LONG_AGO = -1000 };

/* A key goes on from what the mouse or a controller had highlighted. */
static void use(int what)
{
    if (what == USING_KEYS && using != USING_KEYS)
        lit = using == USING_PAD ? reads - items_at < 2 : pointer_on_item();
    using = what;
    if (what != USING_MOUSE)
        pointer_sleep();
}

static void use_pad(SDL_JoystickID id)
{
    for (int i = 0; i < PAD_MAX; i++)
        if (pads[i] && SDL_GetGamepadID(pads[i]) == id)
            pad_used = i;
    use(USING_PAD);
}

static int action_of(SDL_Scancode key)
{
    for (int i = 0; i < KEY_ACTIONS; i++)
        if (options.key[i] == (int)key)
            return i;
    for (unsigned i = 0; i < SDL_arraysize(also); i++)
        if (also[i].key == key)
            return also[i].action;
    return -1;
}

static void let_go(void)
{
    memset(keys, 0, sizeof(keys));
    taps = clicks = click_press = stale = 0;
}

/* With Caps Lock, the light on the keyboard says it, or the opposite if the player likes. */
static void check_lock(void)
{
    if (options.key[DO_ALWAYS_RUN] == SDL_SCANCODE_CAPSLOCK)
        always_run = ((SDL_GetModState() & SDL_KMOD_CAPS) != 0) != options.caps_walks;
}

static void attach(SDL_JoystickID id)
{
    for (int i = 0; i < PAD_MAX; i++)
        if (pads[i] && SDL_GetGamepadID(pads[i]) == id)
            return;
    for (int i = 0; i < PAD_MAX; i++) {
        if (!pads[i]) {
            pads[i] = SDL_OpenGamepad(id);
            return;
        }
    }
}

static void discover(void)
{
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    for (int i = 0; i < count; i++)
        attach(ids[i]);
    SDL_free(ids);
}

void desktop_input_init(bool keyboard)
{
    keyboard_enabled = keyboard;
    focused = true;
    memset(D_00215BC0, 0, sizeof(D_00215BC0));
    for (int i = 0; i < PAD_MAX; i++) {
        D_00215BC0[i].port = i;
        func_00105C28(&D_00215BC0[i]);
    }
    discover();
    let_go();
    pointer_reset();
    reads = 0, stick_at = walk_at = choice_at = items_at = LONG_AGO, room = 1, lit = false;
    using = keyboard && !pads[0] ? USING_KEYS : USING_PAD;
    always_run = false, script = 0;
    check_lock();
}

void desktop_input_close(void)
{
    for (int i = 0; i < PAD_MAX; i++) {
        if (pads[i])
            SDL_CloseGamepad(pads[i]);
        pads[i] = NULL;
        pad_taps[i] = ignored[i] = 0;
    }
    memset(motors, 0, sizeof(motors));
    let_go();
}

SDL_Gamepad *desktop_gamepad(int port) { return pads[port]; }
SDL_Gamepad *desktop_gamepad_used(void) { return pads[pad_used] ? pads[pad_used] : pads[0] ? pads[0] : pads[1]; }

const char *desktop_gamepad_name(int port)
{
    return port >= 0 && port < PAD_MAX && pads[port] ? SDL_GetGamepadName(pads[port]) : NULL;
}

void desktop_input_event(const SDL_Event *e)
{
    switch (e->type) {
    case SDL_EVENT_GAMEPAD_ADDED:
        attach(e->gdevice.which);
        break;
    case SDL_EVENT_GAMEPAD_REMOVED:
        for (int i = 0; i < PAD_MAX; i++) {
            if (pads[i] && SDL_GetGamepadID(pads[i]) == e->gdevice.which) {
                SDL_CloseGamepad(pads[i]);
                pads[i] = NULL;
                pad_taps[i] = 0;
                discover();
                break;
            }
        }
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
        focused = false;
        memset(pad_taps, 0, sizeof(pad_taps));
        let_go();
        break;
    case SDL_EVENT_WINDOW_FOCUS_GAINED:
        focused = true;
        check_lock();
        break;
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
        if (!focused || !keyboard_enabled || e->key.repeat ||
            (unsigned)e->key.scancode >= SDL_SCANCODE_COUNT)
            break;
        if (taken) {
            use(USING_KEYS);
            break;
        }
        keys[e->key.scancode] = e->type == SDL_EVENT_KEY_DOWN;
        if (e->type == SDL_EVENT_KEY_DOWN && action_of(e->key.scancode) >= 0) {
            int action = action_of(e->key.scancode);
            taps |= 1u << action;
            if (action == DO_ALWAYS_RUN)
                always_run = !always_run;
            if (using != USING_MOUSE || !(1u << action & (DO(RUN) | DO(ALWAYS_RUN))))   /* they go with a click too */
                use(USING_KEYS);
        }
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
        unsigned action = e->button.button == SDL_BUTTON_LEFT ? DO(CLICK) :
            e->button.button == SDL_BUTTON_RIGHT || e->button.button == SDL_BUTTON_X1 ? DO(CLICK_BACK) : 0;
        if (!focused || taken || !keyboard_enabled || !action)
            break;
        clicks &= ~action;
        if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            clicks |= action, taps |= action, click_number++, use(USING_MOUSE);
        break;
    }
    case SDL_EVENT_MOUSE_WHEEL:
        if (!focused || taken || !keyboard_enabled)
            break;
        pointer_wheel(e->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? e->wheel.y : -e->wheel.y);
        use(USING_MOUSE);
        break;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        if (SDL_abs(e->gaxis.value) > 16384)
            use_pad(e->gaxis.which);
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        for (int i = 0; focused && !taken && i < PAD_MAX; i++)
            if (pads[i] && SDL_GetGamepadID(pads[i]) == e->gbutton.which)
                for (int k = 0; k < PAD_PRESSES; k++)
                    if (options.pad[k] == e->gbutton.button)
                        pad_taps[i] |= 1u << k;
        use_pad(e->gbutton.which);
        break;
    }
}

static bool flies(void) { return reads - fly.at < 4; }
bool desktop_input_flies(void) { return flies(); }
CROSS int desktop_flies(void) { return flies(); }
void desktop_input_land(void) { fly.done = true; }

bool desktop_input_camera(const SDL_Event *e)
{
    if (e->type == SDL_EVENT_KEY_DOWN)
        return e->key.scancode == SDL_SCANCODE_F7 && !e->key.repeat && action_of(SDL_SCANCODE_F7) < 0;
    if (e->type != SDL_EVENT_GAMEPAD_BUTTON_DOWN || !focused || taken)
        return false;
    const int now = e->gbutton.button, other = now == SDL_GAMEPAD_BUTTON_LEFT_STICK ? SDL_GAMEPAD_BUTTON_RIGHT_STICK : SDL_GAMEPAD_BUTTON_LEFT_STICK;
    return (now == SDL_GAMEPAD_BUTTON_LEFT_STICK || now == SDL_GAMEPAD_BUTTON_RIGHT_STICK) && SDL_GetGamepadButton(SDL_GetGamepadFromID(e->gbutton.which), other);
}

void desktop_input_mouse(float x, float y)
{
    if (!focused || taken || !keyboard_enabled)
        return;
    if (flies() && clicks & DO(CLICK))
        fly.turn += x - fly.x, fly.tilt += y - fly.y;
    fly.x = x, fly.y = y;
    pointer_move(x, y);
    if (pointer_awake())
        using = USING_MOUSE;
}

void desktop_input_back(void) { taps |= DO(BACK); }

void desktop_input_script(unsigned pressed, bool down)
{
    script = down ? script | pressed : script & ~pressed;
    use(USING_PAD);
}

/* What the game's menus and rooms say (desktop_pointer.h) */
CROSS int desktop_using(void) { return using; }
CROSS int desktop_lit(int over)
{
    return using == USING_PAD || (using == USING_MOUSE ? over : lit && reads - items_at < 20);
}
CROSS int desktop_menu_opens(void)
{
    lit = false;
    return using == USING_PAD;
}
CROSS void desktop_stick_read(void) { stick_at = reads; }
CROSS int desktop_walk(int in_room)
{
    walk_at = reads, room = in_room;
    return reads;
}
CROSS int desktop_choice(void)
{
    choice_at = reads;
    unsigned press = choice_press;
    choice_press = 0;
    return press;
}

void desktop_input_step(void)
{
    func_00105868();
}

CROSS int scePadGetState(int port, int slot)
{
    if (slot != 0 || (unsigned)port >= PAD_MAX)
        return 0;
    return (port == 0 && keyboard_enabled) || pads[port] ? 6 : 0;
}

CROSS int func_00194B90(int port, int slot) { return scePadGetState(port, slot) == 6; }
CROSS int scePadInfoMode(int port, int slot, int term, int offset)
{
    return term == 1 && !offset && scePadGetState(port, slot) ? 7 : 0;
}

CROSS int scePadSetMainMode(int port, int slot, int offset, int lock)
{
    (void)offset;
    (void)lock;
    return func_00194B90(port, slot);
}

static unsigned pad_held(SDL_Gamepad *pad)
{
    unsigned held = 0;
    for (int k = 0; pad && k < PAD_PRESSES; k++) {
        int from = options.pad[k];
        if (from >= PAD_TRIGGER ? SDL_GetGamepadAxis(pad, from - PAD_TRIGGER) >= 16384 : SDL_GetGamepadButton(pad, from))
            held |= 1u << k;
    }
    return held;
}

static unsigned keys_held(void)
{
    unsigned held = clicks;
    for (int k = 0; k < KEY_ACTIONS; k++)
        if (keys[options.key[k]])
            held |= 1u << k;
    for (unsigned i = 0; i < SDL_arraysize(also); i++)
        if (keys[also[i].key])
            held |= 1u << action_of(also[i].key);
    return held;
}

bool desktop_input_walks(void) { return room; }
CROSS int desktop_click_held(void) { return clicks & DO(CLICK) ? click_number : 0; }
CROSS int desktop_running(void) { return !(keys_held() & DO(RUN)) == always_run; }

bool desktop_input_fast(void)
{
    unsigned held = 0;
    if (!focused || taken)
        return false;
    if (keyboard_enabled)
        held = (keys_held() | taps) & DO(FAST) ? FAST : 0, taps &= ~DO(FAST);
    for (int i = 0; i < PAD_MAX; i++)
        held |= (pad_held(pads[i]) & ~ignored[i]) | pad_taps[i], pad_taps[i] &= ~FAST;
    return held & FAST;
}

/* The motors run until the game changes them. SDL wants a duration, so they are set again
 * now and then, and stop by themselves when the game no longer reads the controller. */
static void rumble(int port, bool now)
{
    if (!pads[port] || (!now && (SDL_GetTicks() < motors[port].again || !(motors[port].small | motors[port].large))))
        return;
    motors[port].again = SDL_GetTicks() + 500;
    SDL_RumbleGamepad(pads[port], motors[port].large * 257 * options.vibration / 100,
                      motors[port].small ? 0xFFFF * options.vibration / 100 : 0, 1000);
}

void desktop_input_pause(void)
{
    for (int i = 0; i < PAD_MAX; i++)
        if (pads[i])
            SDL_RumbleGamepad(pads[i], 0, 0, 0);
}

void desktop_input_resume(void)
{
    taps = click_press = 0, stale = keys_held();
    check_lock();
    for (int i = 0; i < PAD_MAX; i++)
        pad_taps[i] = 0, ignored[i] = pad_held(pads[i]), motors[i].again = 0;
}

void desktop_input_take(bool on)
{
    if (on) {
        let_go(), pointer_sleep(), script = 0;
        memset(pad_taps, 0, sizeof(pad_taps));
    } else {
        desktop_input_resume();
    }
    taken = on;
}

void input_keep(Keep *k)
{
    KEEP(k, reads), KEEP(k, stick_at), KEEP(k, walk_at), KEEP(k, choice_at), KEEP(k, items_at), KEEP(k, room);
    KEEP(k, choice_press), KEEP(k, lit), KEEP(k, motors), KEEP(k, fly);
    pointer_keep(k);
}

/* The game asks how many motors there are, says which byte drives which (0 the small
 * one, on or off, and 1 the large one) and then sends the bytes. */
CROSS int scePadInfoAct(int port, int slot, int act, int term)
{
    (void)term;
    return act == -1 && scePadGetState(port, slot) ? 2 : 0;
}

CROSS int scePadSetActAlign(int port, int slot, const unsigned char *data)
{
    (void)data;
    return scePadGetState(port, slot) != 0;
}

CROSS int scePadSetActDirect(int port, int slot, const unsigned char *data)
{
    if (!scePadGetState(port, slot))
        return 0;
    motors[port].small = data[0], motors[port].large = data[1];
    rumble(port, true);
    return 1;
}

/* The game expects a DualShock 2, whose stick reaches further on the diagonals: it
 * shortens them (D_001D39B0), so a round stick pushed all the way would only walk.
 * PCSX2's scale makes up for that. The limit is square and keeps the direction. */
static void stick(SDL_Gamepad *pad, SDL_GamepadAxis first, unsigned char *data)
{
    float at[2] = {0}, reach = 1.33f;
    if (options.dead_zone && pad) {     /* the rest of the way still covers the whole range */
        float dead = options.dead_zone / 100.0f;
        float far = hypotf(SDL_GetGamepadAxis(pad, first), SDL_GetGamepadAxis(pad, first + 1)) / 32767;
        reach *= far <= dead ? 0 : (far - dead) / (1 - dead) / far;
    }
    for (int i = 0; pad && i < 2; i++)
        at[i] = SDL_GetGamepadAxis(pad, first + i) / 32767.0f * reach;
    float far = fmaxf(1, fmaxf(fabsf(at[0]), fabsf(at[1])));
    for (int i = 0; i < 2; i++)
        data[i] = 128 + (int)floorf(at[i] / far * 127.5f);
}

/* The direction keys as the left stick. Someone in a room runs when it is 115 or more out; the
 * game shortens the diagonals to about 0.805. */
static void keys_stick(unsigned held, bool slow, unsigned char *data)
{
    int x = !!(held & DO(RIGHT)) - !!(held & DO(LEFT)), y = !!(held & DO(DOWN)) - !!(held & DO(UP));
    int out = !slow ? 127 : x && y ? 94 : 108;
    if (x || y)
        data[0] = 128 + x * out, data[1] = 128 + y * out;
}

/* What the keyboard and the mouse press. Where the game reads the stick, the directions go there
 * instead, and `back` does nothing while walking: like any button it would open the actions. The right
 * mouse button does open them, as the left one is for walking. */
static unsigned typed(unsigned char *left_stick)
{
    unsigned raw = keys_held(), tapped = taps, press = 0;
    PointerFrame pointer = pointer_frame(tapped & DO(CLICK));
    bool choice = reads - choice_at < 2, stick_now = !choice && !pointer.menu && !D_00215BC0[0].cfg && reads - stick_at < 30;
    bool walks = room && reads - walk_at < 3;   /* a left click there is for walk.c or btviewer.c */
    if (pointer.map)
        room = 0;
    static bool stick_was, opening;
    taps &= DO(FAST);
    stale &= raw;
    if (stick_was && !stick_now)
        stale |= raw & WAYS & ~tapped;
    stick_was = stick_now;
    if (tapped & DO(CLICK))
        click_press = pointer.hit ? pointer.press : pointer.menu || walks ? 0 : CIRCLE;
    if (choice) {
        for (int k = 0; k < ACTIONS; k++)
            if (tapped & 1u << k)
                choice_press |= buttons[k];
        stale |= raw & ~DO(RUN);
        return 0;
    }
    choice_press = 0;
    unsigned held = (raw & ~stale) | tapped;
    if (pointer.items) {
        if (reads - items_at >= 20)             /* another menu */
            lit = false;
        items_at = reads;
        const unsigned choosing = WAYS | DO(CONFIRM);
        if (using == USING_KEYS && !lit) {      /* the first key only shows what is chosen */
            lit = tapped & choosing;
            stale |= raw & choosing, held &= ~choosing;
        }
    }
    opening = raw & DO(CLICK_BACK) && opening;
    if (stick_now) {
        bool slow = room == 1 && reads - walk_at < 30 && !(held & DO(RUN)) == !always_run;
        opening |= walks && tapped & DO(CLICK_BACK);    /* not when it is still held from skipping something */
        keys_stick(held | (raw & WAYS), slow, left_stick);
        held &= ~WAYS;
        if (reads - walk_at < 30)
            held &= ~(DO(BACK) | DO(CLICK_BACK));
        press |= opening ? CIRCLE : 0;
    }
    for (int k = 0; k < ACTIONS; k++)
        if (held & 1u << k)
            press |= k == DO_CLICK ? click_press : buttons[k];
    if (pointer.wheel)
        press |= pointer.wheel < 0 ? UP : DOWN;
    return press;
}

/* W, A, S and D or the left stick move, Space and C or R1 and L1 go up and down. The mouse with its left button held, the arrow keys
 * or the right stick turn it. Whatever goes back ends it. */
CROSS int desktop_fly(float *go)
{
    enum { GONE = DO(BACK) | DO(CLICK_BACK), PAD_GONE = CIRCLE | CROSS_, TURN = 182, PER_PIXEL = 30 };
    static const float slow = 0.05f, fast = 0.2f;
    const bool first = !flies();
    const bool typing = keyboard_enabled && focused && !taken;
    const unsigned held = typing ? keys_held() : 0;
    unsigned char sticks[4] = {128, 128, 128, 128};
    float at[4];
    unsigned pad = script & 0xFFFF;
    const bool arrow[4] = {keys[SDL_SCANCODE_LEFT], keys[SDL_SCANCODE_RIGHT], keys[SDL_SCANCODE_UP], keys[SDL_SCANCODE_DOWN]};
    if (focused && !taken)
        pad |= pad_held(pads[0]), stick(pads[0], SDL_GAMEPAD_AXIS_LEFTX, sticks), stick(pads[0], SDL_GAMEPAD_AXIS_RIGHTX, sticks + 2);
    if (script >> 16)
        keys_stick(script >> 16, false, sticks);
    for (int i = 0; i < 4; i++)
        at[i] = abs(sticks[i] - 128) < 24 ? 0 : (sticks[i] - 128) / 127.0f;
    if (first)
        fly.turn = fly.tilt = 0, fly.taps = fly.pad = 0, fly.done = false;
    const unsigned new_keys = first ? 0 : (held & ~fly.keys) | fly.taps, new_pad = first ? 0 : fly.pad;
    const int *const key = options.key;
    const float speed = held & DO(RUN) || pad & SQUARE ? fast : slow;
    const float x = !!keys[key[DO_RIGHT]] - !!keys[key[DO_LEFT]], y = !!keys[key[DO_UP]] - !!keys[key[DO_DOWN]];
    fly.at = reads, fly.keys = held, fly.taps = fly.pad = 0;
    go[FLY_ASIDE] = SDL_clamp(at[0] + (typing ? x : 0), -1, 1) * speed;
    go[FLY_AHEAD] = SDL_clamp((typing ? y : 0) - at[1], -1, 1) * speed;
    go[FLY_UP] = SDL_clamp((!!(held & DO(CONFIRM)) || pad & 1 << PRESS_R1) - ((typing && keys[SDL_SCANCODE_C]) || pad & 1 << PRESS_L1), -1, 1) * speed;
    go[FLY_TURN] = SDL_clamp(at[2] + (typing ? arrow[1] - arrow[0] : 0), -1, 1) * TURN + fly.turn * PER_PIXEL;
    go[FLY_TILT] = SDL_clamp(at[3] + (typing ? arrow[3] - arrow[2] : 0), -1, 1) * TURN + fly.tilt * PER_PIXEL;
    fly.turn = fly.tilt = 0;
    if (!(new_keys & GONE) && !(new_pad & PAD_GONE) && !fly.done)
        return 0;
    fly.at = -1000, stale |= held;
    for (int i = 0; i < PAD_MAX; i++)
        ignored[i] = pad_held(pads[i]);
    return 1;
}

CROSS int scePadRead(int port, int slot, unsigned char *data)
{
    if (!scePadGetState(port, slot))
        return 0;
    SDL_Gamepad *pad = focused && !taken ? pads[port] : NULL;
    unsigned raw = pad_held(pad), held;
    ignored[port] &= raw;
    held = ((raw & ~ignored[port]) | pad_taps[port]) & ~(1u << PRESS_SELECT);     /* that is for the bar */
    pad_taps[port] &= FAST;
    if (port == 0 && flies()) {
        static unsigned was;
        held |= script & 0xFFFF;
        fly.pad |= held & ~was, was = held;
        fly.taps |= taps, taps &= DO(FAST);
        pointer_frame(false), reads++;
        memset(data, 0xFF, 4), memset(data + 4, 128, 4);
        data[0] = 0, data[1] = 0x73;
        rumble(port, false);
        return 1;
    }
    if (options.cross_confirms)
        held = (held & ~(CIRCLE | CROSS_)) | (held & CIRCLE ? CROSS_ : 0) | (held & CROSS_ ? CIRCLE : 0);
#ifdef EVA2_GAME
    /* The bubbles of a choice stand where their buttons are, so there the right button of a
     * controller must stay the right one. The choices change places instead (desktop_place). */
    D_001DCCC8[0] = 0x2000 | (options.cross_confirms ? CROSS_ : CIRCLE);
    D_001DCCC8[1] = 0x4000 | (options.cross_confirms ? CIRCLE : CROSS_);
#endif
    rumble(port, false);
    data[0] = 0;
    data[1] = 0x73;
    stick(pad, SDL_GAMEPAD_AXIS_RIGHTX, data + 4);
    stick(pad, SDL_GAMEPAD_AXIS_LEFTX, data + 6);
    if (port == 0) {
        reads++;
        if (keyboard_enabled)
            held |= typed(data + 6);
        held |= script & 0xFFFF;
        if (script >> 16)
            keys_stick(script >> 16, false, data + 6);
    }
    data[2] = ~(held >> 8);
    data[3] = ~held;
    return 1;
}
