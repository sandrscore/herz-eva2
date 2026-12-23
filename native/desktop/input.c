#include "input.h"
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

/* Bits in PadState. PaddataRead inverts the two wire bytes. */
static const struct {
    unsigned short mask;
    SDL_Scancode key;
    SDL_GamepadButton button;
} bindings[] = {
    {0x0001, SDL_SCANCODE_1, SDL_GAMEPAD_BUTTON_INVALID},
    {0x0002, SDL_SCANCODE_3, SDL_GAMEPAD_BUTTON_INVALID},
    {0x0004, SDL_SCANCODE_Q, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER},
    {0x0008, SDL_SCANCODE_E, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER},
    {0x0010, SDL_SCANCODE_I, SDL_GAMEPAD_BUTTON_NORTH},
    {0x0020, SDL_SCANCODE_RETURN, SDL_GAMEPAD_BUTTON_EAST},
    {0x0040, SDL_SCANCODE_BACKSPACE, SDL_GAMEPAD_BUTTON_SOUTH},
    {0x0080, SDL_SCANCODE_J, SDL_GAMEPAD_BUTTON_WEST},
    {0x0100, SDL_SCANCODE_TAB, SDL_GAMEPAD_BUTTON_BACK},
    {0x0200, SDL_SCANCODE_LSHIFT, SDL_GAMEPAD_BUTTON_LEFT_STICK},
    {0x0400, SDL_SCANCODE_RSHIFT, SDL_GAMEPAD_BUTTON_RIGHT_STICK},
    {0x0800, SDL_SCANCODE_SPACE, SDL_GAMEPAD_BUTTON_START},
    {0x1000, SDL_SCANCODE_UP, SDL_GAMEPAD_BUTTON_DPAD_UP},
    {0x2000, SDL_SCANCODE_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT},
    {0x4000, SDL_SCANCODE_DOWN, SDL_GAMEPAD_BUTTON_DPAD_DOWN},
    {0x8000, SDL_SCANCODE_LEFT, SDL_GAMEPAD_BUTTON_DPAD_LEFT},
};

static SDL_Gamepad *pads[PAD_MAX];
static bool keyboard_enabled, focused;
static bool keys[SDL_SCANCODE_COUNT];
static unsigned short taps, pad_taps[PAD_MAX];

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
        pad_taps[i] = 0;
    }
    memset(keys, 0, sizeof(keys));
    taps = 0;
}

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
            for (unsigned k = 0; k < SDL_arraysize(bindings); k++)
                if (bindings[k].key == e->key.scancode)
                    taps |= bindings[k].mask;
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        for (int i = 0; focused && i < PAD_MAX; i++)
            if (pads[i] && SDL_GetGamepadID(pads[i]) == e->gbutton.which)
                for (unsigned k = 0; k < SDL_arraysize(bindings); k++)
                    if (bindings[k].button == e->gbutton.button)
                        pad_taps[i] |= bindings[k].mask;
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

/* No actuator support advertised yet. */
CROSS int scePadInfoAct(int port, int slot, int act, int term)
{
    (void)port; (void)slot; (void)act; (void)term;
    return 0;
}

CROSS int scePadSetActAlign(int port, int slot, const unsigned char *data)
{
    (void)port; (void)slot; (void)data;
    return 0;
}

CROSS int scePadSetActDirect(int port, int slot, const unsigned char *data)
{
    (void)port; (void)slot; (void)data;
    return 0;
}

/* The game expects a DualShock 2, whose stick reaches further on the diagonals: it
 * shortens them (D_001D39B0), so a round stick pushed all the way would only walk.
 * PCSX2's scale makes up for that. The limit is square and keeps the direction. */
static void stick(SDL_Gamepad *pad, SDL_GamepadAxis first, const bool key[4], unsigned char *data)
{
    float at[2] = {0};
    for (int i = 0; i < 2; i++)
        if (key[i * 2] != key[i * 2 + 1])
            at[i] = key[i * 2] ? -1 : 1;
        else if (pad)
            at[i] = SDL_GetGamepadAxis(pad, first + i) / 32767.0f * 1.33f;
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
    unsigned short held = pad_taps[port];
    pad_taps[port] = 0;
    if (kb) {
        held |= taps;
        taps = 0;
    }
    for (unsigned k = 0; k < SDL_arraysize(bindings); k++) {
        if ((kb && keys[bindings[k].key]) ||
            (pad && bindings[k].button != SDL_GAMEPAD_BUTTON_INVALID &&
             SDL_GetGamepadButton(pad, bindings[k].button)))
            held |= bindings[k].mask;
    }
    if (pad && SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) >= 16384)
        held |= 1;
    if (pad && SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) >= 16384)
        held |= 2;
    data[0] = 0;
    data[1] = 0x73;
    data[2] = ~(held >> 8);
    data[3] = ~held;
    const bool right[4] = {kb && keys[SDL_SCANCODE_KP_4], kb && keys[SDL_SCANCODE_KP_6], kb && keys[SDL_SCANCODE_KP_8], kb && keys[SDL_SCANCODE_KP_2]};
    const bool left[4] = {kb && keys[SDL_SCANCODE_A], kb && keys[SDL_SCANCODE_D], kb && keys[SDL_SCANCODE_W], kb && keys[SDL_SCANCODE_S]};
    stick(pad, SDL_GAMEPAD_AXIS_RIGHTX, right, data + 4);
    stick(pad, SDL_GAMEPAD_AXIS_LEFTX, left, data + 6);
    return 1;
}
