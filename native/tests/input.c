#include "input.h"
#include "cheats.h"
#include "tasks.h"
#include "menu.h"
#include "options.h"
#include "prompts.h"
#include "desktop_pointer.h"
#include "game/pad.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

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
    key(SDL_SCANCODE_SPACE, true);
    key(SDL_SCANCODE_SPACE, false);
    frame();
    assert(p->rel == 0x4000 && p->trig == 0x20);
    frame();
    assert(p->rel == 0x20 && !p->held);
    desktop_input_back();                       /* Escape on the load screen from the bar */
    frame();
    assert(p->trig == 0x40);
    frame();
    assert(p->rel == 0x40 && !p->held);
    func_00106330(1);
    key(SDL_SCANCODE_W, true);
    frame();
    assert(p->l.ay == 0 && p->held == 0x1000);
    desktop_input_event(&(SDL_Event){.type = SDL_EVENT_WINDOW_FOCUS_LOST});
    frame();
    assert(!p->held && p->rel == 0x1000 && p->l.ay == 0);
    desktop_input_event(&(SDL_Event){.type = SDL_EVENT_WINDOW_FOCUS_GAINED});
    frame();
    assert(!p->held);
    menu();
    desktop_input_close();
}

static void room(void) { desktop_stick_read(), desktop_walk(1), frame(); }

/* In a room the direction keys are the stick, and Shift or Caps Lock runs (115 or more). */
static void walking(void)
{
    static const SDL_Scancode ways[4] = {SDL_SCANCODE_D, SDL_SCANCODE_S, SDL_SCANCODE_LEFT, SDL_SCANCODE_UP};
    desktop_input_init(true);
    PadState *p = D_00215BC0;
    for (int i = 0; i < 4; i++)
        frame();
    func_00106330(0);
    for (int i = 0; i < 8; i++) {               /* four ways, and between them */
        key(ways[i / 2], true);
        if (i % 2)
            key(ways[(i / 2 + 1) % 4], true);
        room();
        assert(!p->held && p->l.dist >= 50 && p->l.dist < 115);
        assert(cosf(p->l.angle - i * 0.785398f) > 0.99f);
        key(SDL_SCANCODE_LSHIFT, true);
        room();
        assert(!p->held && p->l.dist >= 115);
        key(SDL_SCANCODE_CAPSLOCK, true), key(SDL_SCANCODE_CAPSLOCK, false);
        room();
        assert(p->l.dist < 115);                /* always running, Shift walks */
        key(SDL_SCANCODE_LSHIFT, false);
        room();
        assert(p->l.dist >= 115);
        key(SDL_SCANCODE_CAPSLOCK, true), key(SDL_SCANCODE_CAPSLOCK, false);
        key(ways[i / 2], false), key(ways[(i / 2 + 1) % 4], false);
        room();
        assert(p->l.dist == 0);
    }
    key(SDL_SCANCODE_Q, true);                  /* it would open the actions */
    room();
    assert(!p->held);
    key(SDL_SCANCODE_Q, false);
    key(SDL_SCANCODE_SPACE, true);
    room();
    assert(p->trig == 0x20);
    key(SDL_SCANCODE_SPACE, false);
    /* A menu opens while a direction is held: it must not move there until it is pressed again. The
     * first key only shows what is chosen. */
    key(SDL_SCANCODE_S, true);
    room();
    desktop_hot(HOT_ITEM, 0x20, 0, 0, 10, 10), frame();
    assert(!p->held && p->l.dist == 0);
    assert(!desktop_lit(0) && !desktop_lit(1));
    for (int i = 0; i < 2; i++) {
        key(SDL_SCANCODE_S, false), key(SDL_SCANCODE_S, true);
        desktop_hot(HOT_ITEM, 0x20, 0, 0, 10, 10), frame();
        assert(desktop_lit(0) && p->trig == (i ? 0x4000 : 0));
    }
    key(SDL_SCANCODE_S, false);
    /* On the battle map it still moves the cursor. */
    key(SDL_SCANCODE_W, true);
    desktop_stick_read(), desktop_hot(HOT_MAP, 0x20, -86, 0, 684, 448), frame();
    assert(!p->held && p->l.ay < 0);
    /* The Eva goes as fast as with the stick. */
    desktop_stick_read(), desktop_walk(2), frame();
    assert(!p->held && p->l.dist >= 120);
    key(SDL_SCANCODE_W, false);
    desktop_input_close();
}

static void button(int which, bool down)
{
    SDL_Event e = {.button = {.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP, .button = which}};
    desktop_input_event(&e);
}

/* What a click presses with one thing on the screen. */
static int click(int kind, int press, int x, int y, int w, int h)
{
    if (kind != HOT_NONE)
        desktop_hot(kind, press, x, y, w, h);
    button(SDL_BUTTON_LEFT, true), button(SDL_BUTTON_LEFT, false);
    frame();
    int trig = D_00215BC0[0].trig;
    return trig;
}

static void mouse(void)
{
    desktop_input_init(true);
    PadState *p = D_00215BC0;
    for (int i = 0; i < 4; i++)
        frame();
    func_00106330(0);
    assert(desktop_using() == USING_KEYS);
    desktop_input_mouse(90, 100);
    assert(desktop_using() == USING_KEYS);      /* it only came into the window */
    desktop_input_mouse(100, 100);
    assert(desktop_using() == USING_MOUSE);
    frame();
    assert(click(HOT_NONE, 0, 0, 0, 0, 0) == 0x20), frame();                /* a text goes on */
    assert(click(HOT_ITEM, 0x80, 90, 90, 50, 20) == 0x80), frame();
    assert(click(HOT_ITEM, 0x80, 105, 104, 50, 20) == 0x80), frame();        /* just beside it */
    assert(click(HOT_ITEM, 0x80, 200, 90, 50, 20) == 0), frame();            /* a menu, but not there */
    assert(click(HOT_ITEM, 0, 90, 90, 50, 20) == 0);
    assert(desktop_hot(HOT_ITEM, 0, 90, 90, 50, 20) == 2);                 /* the menu does it itself */
    frame();
    assert(desktop_hot(HOT_ITEM, 0, 90, 90, 50, 20) == 1);
    assert(desktop_hot(HOT_ITEM, 0, 200, 90, 50, 20) == 0);
    button(SDL_BUTTON_RIGHT, true);
    frame();
    assert(p->trig == 0x40);
    for (int i = 0; i < 100; i++) {             /* skipping: held as long as the button is */
        frame();
        assert(p->held == 0x40);
    }
    button(SDL_BUTTON_RIGHT, false);
    frame();
    assert(!p->held);
    /* The wheel: up and down in a menu, or lines for a list that asks */
    SDL_Event wheel = {.wheel = {.type = SDL_EVENT_MOUSE_WHEEL, .y = -1}};
    desktop_input_event(&wheel);
    int turned = 0;
    for (int i = 0; i < 4; i++) {
        desktop_hot(HOT_SCROLL, 0x1000, 90, 90, 50, 20), frame();
        turned += p->trig == 0x4000;
    }
    assert(turned == 1);
    desktop_wheel(), desktop_hot(HOT_ITEM, 0x20, 90, 90, 50, 20), frame();
    desktop_input_event(&wheel), desktop_input_event(&wheel);
    desktop_wheel(), desktop_hot(HOT_ITEM, 0x20, 90, 90, 50, 20), frame();
    assert(desktop_wheel() == 2 && desktop_wheel() == 0 && !p->held);
    /* In a room the left button is for walking (walk.c), and the right one opens the choices. */
    desktop_stick_read(), desktop_walk(1), frame();
    for (int i = 0; i < 2; i++) {
        desktop_stick_read(), desktop_walk(1);
        assert(desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448) == 1 + i);
        if (!i)
            button(SDL_BUTTON_LEFT, true), button(SDL_BUTTON_LEFT, false);
        frame();
        assert(!p->held);
    }
    int first = 0;                              /* held, it leads: a number for each click */
    for (int i = 0; i < 8; i++) {
        desktop_stick_read(), desktop_walk(1), desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448);
        if (i % 4 == 0)
            button(SDL_BUTTON_LEFT, true);
        if (i % 4 == 3)
            button(SDL_BUTTON_LEFT, false);
        frame();
        assert(!p->held && !desktop_click_held() == (i % 4 == 3));
        if (i % 4 == 0)
            assert(desktop_click_held() != first), first = desktop_click_held();
        assert(i % 4 == 3 || desktop_click_held() == first);
    }
    assert(!desktop_click_held());
    assert(!desktop_running());
    for (int walks = 0; walks < 2; walks++)                     /* what Caps Lock means is the player's choice */
        for (int lock = 0; lock < 2; lock++) {
            options.caps_walks = walks, SDL_SetModState(lock ? SDL_KMOD_CAPS : SDL_KMOD_NONE);
            desktop_input_resume();
            assert(desktop_running() == (lock != walks));
        }
    options.caps_walks = 0, SDL_SetModState(SDL_KMOD_NONE), desktop_input_resume();
    key(SDL_SCANCODE_LSHIFT, true);             /* does not hide the pointer: it goes with a click */
    assert(desktop_running() && desktop_pointer(&(int){0}, &(int){0}));
    key(SDL_SCANCODE_LSHIFT, false);
    desktop_stick_read(), desktop_walk(1), desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448);
    button(SDL_BUTTON_RIGHT, true);
    frame();
    assert(p->trig == 0x20);
    button(SDL_BUTTON_RIGHT, false);
    frame();
    button(SDL_BUTTON_RIGHT, true);             /* held from skipping something: not then */
    frame();
    for (int i = 0; i < 4; i++) {
        desktop_stick_read(), desktop_walk(1), desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448), frame();
        assert(!(p->held & 0x20));
    }
    button(SDL_BUTTON_RIGHT, false);
    /* A battle is the same, and there nobody walks slowly. While an attack comes the game does not let the
     * player walk, and the left button is Circle, which blocks it. */
    for (int i = 0; i < 4; i++) {
        desktop_stick_read(), desktop_walk(2), desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448);
        if (i < 2)
            button(i ? SDL_BUTTON_RIGHT : SDL_BUTTON_LEFT, true);
        frame();
        assert(p->trig == (i == 1 ? 0x20 : 0) && desktop_input_walks());
        button(SDL_BUTTON_LEFT, false), button(SDL_BUTTON_RIGHT, false);
    }
    for (int i = 0; i < 4; i++)
        frame();
    button(SDL_BUTTON_LEFT, true), frame();
    assert(p->trig == 0x20);
    button(SDL_BUTTON_LEFT, false), frame();
    /* On the map the left button is Circle again, and Circle in a text is that button. */
    for (int i = 0; i < 3; i++) {
        desktop_stick_read();
        desktop_hot(HOT_MAP, 0x20, -600, 0, 1712, 448);
        if (i == 1)
            button(SDL_BUTTON_LEFT, true);
        frame();
        assert(p->trig == (i == 1 ? 0x20 : 0) && !desktop_input_walks());
    }
    button(SDL_BUTTON_LEFT, false);
    for (int i = 0; i < 40; i++)
        frame();
    /* A pointer left alone goes away. A click does not bring it back and presses nothing in a menu,
     * but a text goes on. A nudge is not enough either. */
    assert(desktop_lit(1) && !desktop_lit(0));
    for (int i = 0; i < 200; i++)
        frame();
    int x, y;
    assert(!desktop_pointer(&x, &y));
    assert(click(HOT_ITEM, 0x80, 90, 90, 50, 20) == 0), frame();
    assert(click(HOT_NEXT, 0x20, -300, 0, 1112, 448) == 0x20), frame();
    assert(click(HOT_NONE, 0, 0, 0, 0, 0) == 0x20), frame();
    desktop_input_mouse(102, 100);
    assert(!desktop_pointer(&x, &y) && desktop_using() == USING_MOUSE);
    desktop_input_mouse(100, 106);
    assert(desktop_pointer(&x, &y));
    /* A key goes on from what is under the pointer. */
    frame();
    desktop_hot(HOT_ITEM, 0x20, 90, 90, 50, 20), frame();
    assert(desktop_hot(HOT_ITEM, 0x20, 90, 90, 50, 20) == 1);
    key(SDL_SCANCODE_SPACE, true);
    frame();
    assert(desktop_lit(0) && p->trig == 0x20);
    key(SDL_SCANCODE_SPACE, false);
    /* Another menu opens with nothing highlighted. */
    assert(desktop_lit(0) && !desktop_menu_opens() && !desktop_lit(0));
    /* The four choices take the keys for themselves, and one held from there does nothing after. */
    desktop_choice();
    key(SDL_SCANCODE_SPACE, true);
    frame();
    assert(!p->held && desktop_choice() == 0x20 && desktop_using() == USING_KEYS);
    assert(desktop_hot(HOT_BUBBLE, 0, 90, 90, 50, 20) == 0);                /* the pointer is hidden */
    for (int i = 0; i < 4; i++) {
        frame();
        assert(!p->held);
    }
    key(SDL_SCANCODE_SPACE, false);
    desktop_input_close();
}

static int rumbles, rumble_low, rumble_high;
static bool SDLCALL on_rumble(void *user, Uint16 low, Uint16 high)
{
    rumbles++, rumble_low = low, rumble_high = high;
    return true;
}

static SDL_JoystickID plug_as(int vendor, int product)
{
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.vendor_id = vendor;
    desc.product_id = product;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.Rumble = on_rumble;
    SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    assert(id && SDL_IsGamepad(id));
    return id;
}
static SDL_JoystickID plug(void) { return plug_as(0x1234, 0x5678); }

/* The buttons shown follow the controller, the keyboard and the setting. */
static void prompts(void)
{
    static const struct { int vendor, product, style; const char *bottom, *start; } kinds[] = {
        {0x1234, 0x5678, PROMPTS_XBOX, "A", "Menu"}, {0x045E, 0x02EA, PROMPTS_XBOX, "A", "Menu"},
        {0x054C, 0x0CE6, PROMPTS_PLAYSTATION, "Cross", "Start"}, {0x057E, 0x2009, PROMPTS_SWITCH, "B", "+"},
        {0x28DE, 0x7777, PROMPTS_STEAM, "A", "Menu"}};
    char name[20];
    options = options_default;
    assert(options.prompts == PROMPTS_AUTO);
    desktop_input_init(true);
    assert(prompts_style() == PROMPTS_KEYS);
    for (int i = 0; i < 5; i++) {
        SDL_JoystickID id = plug_as(kinds[i].vendor, kinds[i].product);
        frame();
        SDL_SetJoystickVirtualButton(SDL_GetJoystickFromID(id), SDL_GAMEPAD_BUTTON_NORTH, true);
        frame(), frame();
        assert(prompts_style() == kinds[i].style);
        assert(!strcmp(prompts_name(SDL_GAMEPAD_BUTTON_SOUTH), kinds[i].bottom));
        assert(!strcmp(prompts_name(SDL_GAMEPAD_BUTTON_START), kinds[i].start));
        assert(desktop_start_name(name, sizeof(name)) == (kinds[i].style != PROMPTS_PLAYSTATION));
        tap(SDL_SCANCODE_W);
        assert(prompts_style() == PROMPTS_KEYS && prompts_pad_style() == kinds[i].style);
        assert(desktop_start_name(name, sizeof(name)) == 2 && !strcmp(name, "TAB"));
        options.prompts = PROMPTS_SWITCH;               /* a chosen one stays */
        assert(prompts_style() == PROMPTS_SWITCH);
        options.prompts = PROMPTS_AUTO;
        SDL_DetachVirtualJoystick(id);
        frame();
    }
    desktop_input_close();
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
    /* The free camera: F7, or the second of both sticks that is clicked */
    SDL_Event camera = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = SDL_SCANCODE_F7}};
    assert(desktop_input_camera(&camera));
    camera.key.repeat = true;
    assert(!desktop_input_camera(&camera));
    camera = (SDL_Event){.gbutton = {.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN, .which = SDL_GetJoystickID(joy), .button = SDL_GAMEPAD_BUTTON_LEFT_STICK}};
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_LEFT_STICK, true);
    frame();
    assert(!desktop_input_camera(&camera));
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_RIGHT_STICK, true);
    frame();
    camera.gbutton.button = SDL_GAMEPAD_BUTTON_RIGHT_STICK;
    assert(desktop_input_camera(&camera));
    float go[8];
    assert(!desktop_input_flies() && !desktop_fly(go) && desktop_input_flies());
    desktop_input_land();
    assert(desktop_fly(go) && !desktop_input_flies() && !desktop_fly(go));
    desktop_input_land(), desktop_fly(go);
    SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_LEFT_STICK, false), SDL_SetJoystickVirtualButton(joy, SDL_GAMEPAD_BUTTON_RIGHT_STICK, false);
    frame();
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
    options_bind(options.key, KEY_ACTIONS, DO_CONFIRM, SDL_SCANCODE_X);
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
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT, "0x1234/0x5678,0x045e/0x02ea,0x054c/0x0ce6,0x057e/0x2009,0x28de/0x7777");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    assert(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD));
    desktop_tasks_init();
    keyboard();
    walking();
    mouse();
    controllers();
    prompts();
    settings();
    desktop_tasks_shutdown();
    SDL_Quit();
    puts("Standalone desktop input tests passed");
    return 0;
}
