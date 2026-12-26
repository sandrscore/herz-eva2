#include "input.h"
#include "options.h"
#include "platform.h"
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
enum { CIRCLE = 1 << PRESS_CIRCLE, CROSS_ = 1 << PRESS_CROSS, FAST = 1 << PRESS_FAST };

static SDL_Gamepad *pads[PAD_MAX];
static bool keyboard_enabled, focused;
static bool keys[SDL_SCANCODE_COUNT];
static unsigned taps, pad_taps[PAD_MAX];
static unsigned ignored[PAD_MAX];       /* held since the menu closed */
static struct { unsigned char small, large; Uint64 again; } motors[PAD_MAX];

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
    memset(keys, 0, sizeof(keys));
    taps = 0;
}

SDL_Gamepad *desktop_gamepad(int port) { return pads[port]; }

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
        memset(keys, 0, sizeof(keys));
        memset(pad_taps, 0, sizeof(pad_taps));
        taps = 0;
        break;
    case SDL_EVENT_WINDOW_FOCUS_GAINED:
        focused = true;
        break;
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
        if (!focused || !keyboard_enabled || e->key.repeat ||
            (unsigned)e->key.scancode >= SDL_SCANCODE_COUNT)
            break;
        keys[e->key.scancode] = e->type == SDL_EVENT_KEY_DOWN;
        if (e->type == SDL_EVENT_KEY_DOWN)
            for (int k = 0; k < PAD_PRESSES; k++)
                if (options.key[k] == (int)e->key.scancode)
                    taps |= 1u << k;
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        for (int i = 0; focused && i < PAD_MAX; i++)
            if (pads[i] && SDL_GetGamepadID(pads[i]) == e->gbutton.which)
                for (int k = 0; k < PAD_PRESSES; k++)
                    if (options.pad[k] == e->gbutton.button)
                        pad_taps[i] |= 1u << k;
        break;
    }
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
    unsigned held = 0;
    for (int k = 0; k < PAD_PRESSES; k++)
        if (keys[options.key[k]])
            held |= 1u << k;
    return held;
}

bool desktop_input_fast(void)
{
    unsigned held = 0;
    if (!focused)
        return false;
    if (keyboard_enabled)
        held = keys_held() | taps, taps &= ~FAST;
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
    taps = 0;
    for (int i = 0; i < PAD_MAX; i++)
        pad_taps[i] = 0, ignored[i] = pad_held(pads[i]), motors[i].again = 0;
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
static void stick(SDL_Gamepad *pad, SDL_GamepadAxis first, const int key[4], bool kb, unsigned char *data)
{
    float at[2] = {0}, reach = 1.33f;
    if (options.dead_zone && pad) {     /* the rest of the way still covers the whole range */
        float dead = options.dead_zone / 100.0f;
        float far = hypotf(SDL_GetGamepadAxis(pad, first), SDL_GetGamepadAxis(pad, first + 1)) / 32767;
        reach *= far <= dead ? 0 : (far - dead) / (1 - dead) / far;
    }
    for (int i = 0; i < 2; i++)
        if (kb && keys[key[i * 2]] != keys[key[i * 2 + 1]])
            at[i] = keys[key[i * 2]] ? -1 : 1;
        else if (pad)
            at[i] = SDL_GetGamepadAxis(pad, first + i) / 32767.0f * reach;
    float far = fmaxf(1, fmaxf(fabsf(at[0]), fabsf(at[1])));
    for (int i = 0; i < 2; i++)
        data[i] = 128 + (int)floorf(at[i] / far * 127.5f);
}

CROSS int scePadRead(int port, int slot, unsigned char *data)
{
    if (!scePadGetState(port, slot))
        return 0;
    SDL_Gamepad *pad = focused ? pads[port] : NULL;
    bool kb = port == 0 && keyboard_enabled && focused;
    unsigned raw = pad_held(pad), held, typed = 0;
    ignored[port] &= raw;
    held = (raw & ~ignored[port]) | pad_taps[port];
    pad_taps[port] &= FAST;
    if (options.cross_confirms)
        held = (held & ~(CIRCLE | CROSS_)) | (held & CIRCLE ? CROSS_ : 0) | (held & CROSS_ ? CIRCLE : 0);
    if (kb)
        typed = keys_held() | taps, taps &= FAST;
#ifdef EVA2_GAME
    /* The bubbles of a choice stand where their buttons are, so there the right button
     * of a controller must stay the right one. The keyboard is never swapped. */
    if ((held | typed) & (CIRCLE | CROSS_)) {
        bool swapped = options.cross_confirms && !(typed & (CIRCLE | CROSS_));
        D_001DCCC8[0] = 0x2000 | (swapped ? CROSS_ : CIRCLE);
        D_001DCCC8[1] = 0x4000 | (swapped ? CIRCLE : CROSS_);
    }
#endif
    held |= typed;
    rumble(port, false);
    data[0] = 0;
    data[1] = 0x73;
    data[2] = ~(held >> 8);
    data[3] = ~held;
    stick(pad, SDL_GAMEPAD_AXIS_RIGHTX, options.key + STICK2_LEFT, kb, data + 4);
    stick(pad, SDL_GAMEPAD_AXIS_LEFTX, options.key + STICK_LEFT, kb, data + 6);
    return 1;
}
