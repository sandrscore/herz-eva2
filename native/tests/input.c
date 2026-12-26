#include "input.h"
#include "tasks.h"
#include "menu.h"
#include "options.h"
#include "game/pad.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

extern CROSS int func_0015C5D0(void);
extern CROSS void func_00106330(int mode);
extern unsigned short D_00215804, D_00215808, D_00215814;

static int connected;
static CROSS void check(void) { connected = func_0015C5D0(); }

static void frame(void)
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
        desktop_input_event(&e);
    desktop_input_step();
    func_00137250();
}

static void key(SDL_Scancode code, bool down)
{
    SDL_Event e = {.key = {0}};
    e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    e.key.scancode = code;
    desktop_input_event(&e);
}

static int moves;
static CROSS void navigate(void)
{
    for (int i = 0; i < 24; i++) {
        if (D_00215814 & 0x4000)
            moves++;
        hhTaskTrans();
    }
}

static void tap(SDL_Scancode code)
{
    key(code, true);
    key(code, false);
    frame();
    frame();
}

static void menu(void)
{
    desktop_menu_open();
    frame();
    assert(desktop_menu_row() == 1);
    tap(SDL_SCANCODE_UP);
    tap(SDL_SCANCODE_UP);
    assert(desktop_menu_row() == 3);
    tap(SDL_SCANCODE_BACKSPACE);
    assert(desktop_menu_row() == -1 && D_00215BC0[0].cfg == 1);
    desktop_menu_open();
    frame();
    tap(SDL_SCANCODE_DOWN);
    assert(desktop_menu_row() == 2);
    tap(SDL_SCANCODE_RETURN);
    assert(desktop_menu_row() == -1 && D_00215BC0[0].cfg == 8);
}

static void keyboard(void)
{
    desktop_input_init(true);
    PadState *p = D_00215BC0;
    hhTaskMake(check, 0);
    for (int i = 0; i < 4; i++)         /* one is for setting up the motors */
        frame();
    assert(connected && p->id == 7 && p->l.ax == 0);
    hhTaskMake(navigate, 1);
    key(SDL_SCANCODE_DOWN, true);
    frame();
    assert(D_00215804 == 0x4000 && D_00215808 == 0x4000 && D_00215814 == 0x4000);
    for (int i = 1; i <= 23; i++) {
        frame();
        assert(!p->trig && p->held == 0x4000);
        assert(p->rep == (i == 19 || i == 23 ? 0x4000 : 0));
    }
    assert(moves == 3);
    key(SDL_SCANCODE_DOWN, false);
    key(SDL_SCANCODE_RETURN, true);
    key(SDL_SCANCODE_RETURN, false);
    frame();
    assert(p->rel == 0x4000 && p->trig == 0x20);
    frame();
    assert(p->rel == 0x20 && !p->held);
    func_00106330(1);
    key(SDL_SCANCODE_W, true);
    key(SDL_SCANCODE_KP_6, true);
    frame();
    assert(p->l.ay == -7 && p->r.ax == 7 && p->held == 0x1000);
    desktop_input_event(&(SDL_Event){.type = SDL_EVENT_WINDOW_FOCUS_LOST});
    frame();
    assert(!p->held && p->rel == 0x1000 && p->l.ay == 0);
    desktop_input_event(&(SDL_Event){.type = SDL_EVENT_WINDOW_FOCUS_GAINED});
    frame();
    assert(!p->held);
    menu();
    desktop_input_close();
}

static int rumbles, rumble_low, rumble_high;
static bool SDLCALL on_rumble(void *user, Uint16 low, Uint16 high)
{
    rumbles++, rumble_low = low, rumble_high = high;
    return true;
}

static SDL_JoystickID plug(void)
{
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.vendor_id = 0x1234;
    desc.product_id = 0x5678;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.Rumble = on_rumble;
    SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    assert(id && SDL_IsGamepad(id));
    return id;
}

static void controllers(void)
{
    desktop_input_init(false);
    PadState *p = D_00215BC0;
    hhTaskMake(check, 0);
    frame();
    assert(!connected && !p->state);
    SDL_JoystickID a = plug(), b = plug();
    for (int i = 0; i < 4; i++)
        frame();
    hhTaskMake(check, 0);
    frame();
    assert(connected && p->id == 7 && p[1].id == 7);
    SDL_Joystick *joy = SDL_GetJoystickFromID(a);
    desktop_menu_open();
    frame();
    assert(desktop_menu_row() == 0);
    assert(SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_SOUTH, true));
    assert(SDL_SetJoystickVirtualButton(SDL_GetJoystickFromID(b), SDL_GAMEPAD_BUTTON_NORTH, true));
    frame();
    assert(p->trig == 0x40 && p[1].trig == 0x10);
    assert(desktop_menu_row() == -1 && p->cfg == 0);
    assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_RIGHTY, 32767));
    assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTX, -32768));
    frame();
    assert(p->r.y == 255 && p->r.ay == 7 && p->l.x == 0 && p->l.ax == -7);
    /* A round stick all the way out runs (115 or more) in every direction, and half way walks. */
    for (int i = 0; i < 360; i++) {
        float x = cosf(i * 0.0174533f), y = sinf(i * 0.0174533f);
        for (int half = 0; half < 2; half++) {
            assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTX, x * (half ? 16000 : 31500)));
            assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTY, y * (half ? 16000 : 31500)));
            frame();
            assert(half ? p->l.dist >= 50 && p->l.dist < 115 : p->l.dist >= 115);
            assert(cosf(p->l.angle - i * 0.0174533f) > 0.9995f);
        }
    }
    assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTX, 0));
    assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTY, 0));
    frame();
    assert(p->l.x == 128 && p->l.y == 128 && p->l.dist == 0);
    assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 32767));
    assert(SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 32767));
    frame();
    assert(p->trig == 3 && p->held == 0x43);
    assert(SDL_DetachVirtualJoystick(a));
    frame();
    assert(!p->state && !p->held && !p->rep && p->l.x == 128);
    assert(p[1].held == 0x10);
    a = plug();
    for (int i = 0; i < 4; i++)
        frame();
    assert(p->state == 6 && !p->held && !p->old);
    assert(SDL_DetachVirtualJoystick(a));
    assert(SDL_DetachVirtualJoystick(b));
    frame();
    desktop_input_close();
}

extern CROSS void PadActSet(int padno, int actno, int data);

static void settings(void)
{
    desktop_input_init(true);
    PadState *p = D_00215BC0;
    SDL_JoystickID a = plug();
    for (int i = 0; i < 4; i++)
        frame();
    SDL_Joystick *joy = SDL_GetJoystickFromID(a);
    /* The motors */
    rumbles = 0;
    PadActSet(0, 1, 200), PadActSet(0, 0, 1);
    frame();
    assert(rumbles && rumble_low == 200 * 257 && rumble_high == 0xFFFF);
    desktop_input_pause();
    assert(!rumble_low && !rumble_high);
    desktop_input_resume();
    frame();
    assert(rumble_low == 200 * 257);            /* goes on after a pause */
    options.vibration = 50;
    PadActSet(0, 1, 100);
    frame();
    assert(rumble_low == 100 * 257 / 2);
    PadActSet(0, 1, 0), PadActSet(0, 0, 0);
    frame();
    assert(!rumble_low && !rumble_high);
    /* Confirm with Cross: controllers only */
    options.cross_confirms = 1;
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_SOUTH, true);
    frame();
    assert(p->held == 0x20);
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_SOUTH, false);
    key(SDL_SCANCODE_RETURN, true);
    frame();
    assert(p->held == 0x20);
    key(SDL_SCANCODE_RETURN, false);
    options.cross_confirms = 0;
    /* A button still held from the menu does nothing until it is pressed again. */
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_EAST, true);
    SDL_UpdateJoysticks();
    desktop_input_resume();
    SDL_FlushEvents(SDL_EVENT_GAMEPAD_AXIS_MOTION, SDL_EVENT_GAMEPAD_BUTTON_UP);
    frame();
    frame();
    assert(!p->held);
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_EAST, false);
    frame();
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_EAST, true);
    frame();
    assert(p->trig == 0x20);
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_EAST, false);
    /* Rebinding, and fast-forward, which the game must not notice */
    options_bind(options.pad, PAD_PRESSES, PRESS_FAST, SDL_GAMEPAD_BUTTON_LEFT_STICK);
    frame();
    assert(!desktop_input_fast());
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_LEFT_STICK, true);
    frame();
    assert(!p->held && desktop_input_fast());
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_LEFT_STICK, false);
    frame();
    desktop_input_fast();
    assert(!desktop_input_fast());
    key(SDL_SCANCODE_F, true), key(SDL_SCANCODE_F, false);
    frame();
    assert(!p->held && desktop_input_fast() && !desktop_input_fast());   /* a short tap counts once */
    options_bind(options.key, PRESSES, PRESS_CIRCLE, SDL_SCANCODE_X);
    key(SDL_SCANCODE_X, true);
    frame();
    assert(p->held == 0x20);
    key(SDL_SCANCODE_X, false);
    /* The dead zone: nothing inside, everything still reached outside */
    options.dead_zone = 20;
    SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTX, 6000);
    frame();
    assert(p->l.x == 128 && p->l.y == 128);
    SDL_SetJoystickVirtualAxis(joy, SDL_GAMEPAD_AXIS_LEFTX, 32767);
    frame();
    assert(p->l.x == 255 && p->l.dist >= 115);
    SDL_DetachVirtualJoystick(a);
    frame();
    options = options_default;
    desktop_input_close();
}

int main(int argc, char **argv)
{
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT, "0x1234/0x5678");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    assert(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD));
    desktop_tasks_init();
    keyboard();
    controllers();
    settings();
    desktop_tasks_shutdown();
    SDL_Quit();
    puts("Standalone desktop input tests passed");
    return 0;
}
