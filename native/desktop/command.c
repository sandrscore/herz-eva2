/* Keys, buttons and the mouse in the bar and in the settings (command.h). */
#include "command.h"
#include "input.h"
#include "options.h"
#include "ui.h"
#include "desktop_pointer.h"

static bool mouse, lit, dragging;
static float mouse_x, mouse_y;
static Command held;                    /* repeats */
static Uint64 repeat_at;
static bool stick_out;

void command_start(void)
{
    mouse = dragging = false, lit = desktop_using() == USING_PAD;
    held = COMMAND_NONE, stick_out = false;
}

static Command hold(Command c)
{
    held = c >= COMMAND_UP && c <= COMMAND_RIGHT ? c : COMMAND_NONE;
    repeat_at = ui_ticks() + 400;
    return c;
}

Command command_repeat(void)
{
    if (held == COMMAND_NONE || ui_ticks() < repeat_at)
        return COMMAND_NONE;
    repeat_at = ui_ticks() + 80;
    return held;
}

static Command of_key(const SDL_KeyboardEvent *e)
{
    const int key = e->scancode, *mine = options.key;
    switch (key) {
    case SDL_SCANCODE_ESCAPE: return e->repeat ? COMMAND_NONE : COMMAND_HIDE;
    case SDL_SCANCODE_UP: return COMMAND_UP;
    case SDL_SCANCODE_DOWN: return COMMAND_DOWN;
    case SDL_SCANCODE_LEFT: return COMMAND_LEFT;
    case SDL_SCANCODE_RIGHT: return COMMAND_RIGHT;
    case SDL_SCANCODE_TAB: return e->mod & SDL_KMOD_SHIFT ? COMMAND_BEFORE : COMMAND_AFTER;
    case SDL_SCANCODE_PAGEUP: return COMMAND_BEFORE;
    case SDL_SCANCODE_PAGEDOWN: return COMMAND_AFTER;
    }
    if (key == mine[DO_UP] || key == mine[DO_DOWN])
        return key == mine[DO_UP] ? COMMAND_UP : COMMAND_DOWN;
    if (key == mine[DO_LEFT] || key == mine[DO_RIGHT])
        return key == mine[DO_LEFT] ? COMMAND_LEFT : COMMAND_RIGHT;
    if (e->repeat)
        return COMMAND_NONE;
    if (key == mine[DO_CONFIRM] || key == SDL_SCANCODE_SPACE || key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER)
        return COMMAND_YES;
    return key == mine[DO_BACK] || key == SDL_SCANCODE_BACKSPACE ? COMMAND_NO : COMMAND_NONE;
}

static Command of_button(int button)
{
    /* Those that confirm and cancel in the game's own menus, before any rebinding */
    const int yes = options.cross_confirms ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST;
    const int no = options.cross_confirms ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH;
    if (button == options.pad[PRESS_SELECT] || button == SDL_GAMEPAD_BUTTON_START)
        return COMMAND_HIDE;
    if (button == yes || button == no)
        return button == yes ? COMMAND_YES : COMMAND_NO;
    switch (button) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return COMMAND_UP;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return COMMAND_DOWN;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return COMMAND_LEFT;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return COMMAND_RIGHT;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return COMMAND_BEFORE;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return COMMAND_AFTER;
    default: return COMMAND_NONE;
    }
}

Command command_of(const SDL_Event *e)
{
    Command c;
    switch (e->type) {
    case SDL_EVENT_MOUSE_MOTION:
        mouse_x = e->motion.x, mouse_y = e->motion.y, mouse = true;
        return COMMAND_MOVED;
    case SDL_EVENT_MOUSE_BUTTON_UP:
        dragging &= e->button.button != SDL_BUTTON_LEFT;
        return COMMAND_NONE;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:           /* a click does not bring the pointer back */
        mouse_x = e->button.x, mouse_y = e->button.y;
        if (e->button.button == SDL_BUTTON_RIGHT || e->button.button == SDL_BUTTON_X1)
            return COMMAND_NO;
        if (e->button.button != SDL_BUTTON_LEFT || !mouse)
            return COMMAND_NONE;
        dragging = true;
        return COMMAND_CLICK;
    case SDL_EVENT_MOUSE_WHEEL:
        return e->wheel.y > 0 ? COMMAND_WHEEL_UP : e->wheel.y < 0 ? COMMAND_WHEEL_DOWN : COMMAND_NONE;
    case SDL_EVENT_KEY_DOWN:
        c = of_key(&e->key);
        if (c == COMMAND_NONE)
            return c;
        mouse = dragging = false, held = COMMAND_NONE;
        if (!lit && c != COMMAND_HIDE && c != COMMAND_NO && c != COMMAND_BEFORE && c != COMMAND_AFTER) {
            lit = true;
            return COMMAND_NONE;
        }
        return c;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        mouse = dragging = false, lit = true;
        return hold(of_button(e->gbutton.button));
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
        if (of_button(e->gbutton.button) == held)
            held = COMMAND_NONE;
        return COMMAND_NONE;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
        const bool across = e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX;
        static bool out[2];
        if (!across && e->gaxis.axis != SDL_GAMEPAD_AXIS_LEFTY)
            return COMMAND_NONE;
        if (SDL_abs(e->gaxis.value) < 8000) {
            if (out[across])
                stick_out = out[across] = false, held = COMMAND_NONE;
        } else if (SDL_abs(e->gaxis.value) > 20000 && !stick_out) {
            stick_out = out[across] = true, mouse = dragging = false, lit = true;
            return hold(across ? e->gaxis.value < 0 ? COMMAND_LEFT : COMMAND_RIGHT : e->gaxis.value < 0 ? COMMAND_UP : COMMAND_DOWN);
        }
        return COMMAND_NONE;
    }
    default:
        return COMMAND_NONE;
    }
}

bool command_lit(bool over)
{
    if (mouse)
        lit = over;
    return lit;
}

bool command_mouse(float *x, float *y)
{
    *x = mouse_x, *y = mouse_y;
    return mouse;
}

bool command_dragging(void) { return dragging; }
