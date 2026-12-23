#include "input.h"
#include "tasks.h"
#include "menu.h"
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
    frame();
    frame();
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

static SDL_JoystickID plug(void)
{
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.vendor_id = 0x1234;
    desc.product_id = 0x5678;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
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
    frame();
    frame();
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
    frame();
    frame();
    frame();
    assert(p->state == 6 && !p->held && !p->old);
    assert(SDL_DetachVirtualJoystick(a));
    assert(SDL_DetachVirtualJoystick(b));
    frame();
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
    desktop_tasks_shutdown();
    SDL_Quit();
    puts("Standalone desktop input tests passed");
    return 0;
}
