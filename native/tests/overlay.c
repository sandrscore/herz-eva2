/* The settings menu and the settings file. Leaves pictures to look at in build/native. */
#include "input.h"
#include "options.h"
#include "overlay.h"
#include "platform.h"
#include "prompts.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static SDL_Renderer *renderer;
static SDL_Surface *surface;

static OverlayState key(SDL_Scancode code)
{
    SDL_Event e = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = code}};
    return overlay_event(&e);
}

static OverlayState pad(SDL_GamepadButton button)
{
    SDL_Event e = {.gbutton = {.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN, .button = button}};
    OverlayState state = overlay_event(&e);
    e.type = SDL_EVENT_GAMEPAD_BUTTON_UP;
    overlay_event(&e);
    return state;
}

static void picture(const char *name)
{
    char path[100];
    SDL_SetRenderDrawColor(renderer, 60, 90, 120, 255);
    SDL_RenderClear(renderer);
    overlay_draw(renderer);
    SDL_RenderPresent(renderer);
    snprintf(path, sizeof(path), "build/native/overlay-%s.bmp", name);
    assert(SDL_SaveBMP(surface, path));
}

static void down(int n) { while (n--) key(SDL_SCANCODE_DOWN); }

static void walk(void)
{
    overlay_open();
    picture("main");
    down(1), key(SDL_SCANCODE_RETURN);              /* Picture */
    key(SDL_SCANCODE_RETURN);
    assert(options.fullscreen);
    down(1), key(SDL_SCANCODE_RIGHT);
    assert(!options.widescreen);
    down(1), key(SDL_SCANCODE_RIGHT);
    assert(options.hud_middle);
    down(1), key(SDL_SCANCODE_RIGHT);
    assert(options.whole_stills);
    down(1), key(SDL_SCANCODE_RIGHT);
    assert(options.lighting == LIGHTING_ENHANCED);
    key(SDL_SCANCODE_RIGHT);
    assert(options.lighting == LIGHTING_ADVANCED);
    key(SDL_SCANCODE_RIGHT);
    assert(options.lighting == LIGHTING_ORIGINAL);
    key(SDL_SCANCODE_LEFT);
    assert(options.lighting == LIGHTING_ADVANCED);
    down(1), key(SDL_SCANCODE_RIGHT);
    assert(options.motion);
    down(2), key(SDL_SCANCODE_RIGHT);
    assert(options.sharp);
    down(1), key(SDL_SCANCODE_LEFT);
    assert(options.resolution == 4);
    key(SDL_SCANCODE_RETURN), key(SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_RIGHT);
    assert(options.resolution == 2);
    picture("picture");
    key(SDL_SCANCODE_ESCAPE);
    down(1), key(SDL_SCANCODE_RETURN);              /* Sound */
    for (int i = 0; i < 30; i++)
        key(SDL_SCANCODE_LEFT);
    assert(options.volume == 0);
    key(SDL_SCANCODE_RIGHT);
    assert(options.volume == 5);
    key(SDL_SCANCODE_ESCAPE);
    down(1), key(SDL_SCANCODE_RETURN);              /* Controls */
    key(SDL_SCANCODE_LEFT);
    assert(options.cross_confirms);
    down(1), key(SDL_SCANCODE_LEFT);
    assert(options.prompts == PROMPTS_KEYS);
    key(SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_RIGHT);
    assert(options.prompts == PROMPTS_XBOX);
    picture("controls");
    /* Now the bottom button chooses and the right one goes back. */
    pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN), pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN), pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    pad(SDL_GAMEPAD_BUTTON_SOUTH);                  /* Controller buttons */
    for (int i = 0; i < PRESS_FAST; i++)
        pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    pad(SDL_GAMEPAD_BUTTON_SOUTH);
    picture("catching");
    key(SDL_SCANCODE_ESCAPE);
    assert(options.pad[PRESS_FAST] == SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1);
    pad(SDL_GAMEPAD_BUTTON_SOUTH), pad(SDL_GAMEPAD_BUTTON_LEFT_STICK);
    assert(options.pad[PRESS_FAST] == SDL_GAMEPAD_BUTTON_LEFT_STICK && options.pad[PRESS_L3] == SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1);
    picture("buttons");
    pad(SDL_GAMEPAD_BUTTON_DPAD_UP), pad(SDL_GAMEPAD_BUTTON_SOUTH);
    SDL_Event trigger = {.gaxis = {.type = SDL_EVENT_GAMEPAD_AXIS_MOTION, .axis = SDL_GAMEPAD_AXIS_LEFT_TRIGGER, .value = 30000}};
    overlay_event(&trigger);
    assert(options.pad[PRESS_LEFT] == PAD_TRIGGER + SDL_GAMEPAD_AXIS_LEFT_TRIGGER && options.pad[PRESS_L2] == SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    pad(SDL_GAMEPAD_BUTTON_EAST);
    down(1), key(SDL_SCANCODE_RETURN);              /* Keyboard keys */
    down(DO_CONFIRM), key(SDL_SCANCODE_RETURN), key(SDL_SCANCODE_F9), key(SDL_SCANCODE_F11), key(SDL_SCANCODE_Q);
    assert(options.key[DO_CONFIRM] == SDL_SCANCODE_Q && options.key[DO_BACK] == SDL_SCANCODE_SPACE);
    down(DO_FAST - DO_CONFIRM);
    picture("keys");
}

static OverlayState click(float x, int row, int which)
{
    SDL_Event e = {.motion = {.type = SDL_EVENT_MOUSE_MOTION, .x = x, .y = 96 + 24 * row + 10}};
    overlay_event(&e);
    e.button = (SDL_MouseButtonEvent){.type = SDL_EVENT_MOUSE_BUTTON_DOWN, .button = which, .x = x, .y = 96 + 24 * row + 10};
    return overlay_event(&e);
}

static void mouse(void)
{
    float x, y;
    options = options_default;
    overlay_open();
    assert(!overlay_pointer(&x, &y));
    click(100, 2, SDL_BUTTON_LEFT);                 /* Sound */
    assert(overlay_pointer(&x, &y) && x == 100);
    picture("nothing");                             /* the new page has no row there: none is highlighted */
    click(100, 0, SDL_BUTTON_LEFT);
    assert(options.volume == 100);
    click(460, 0, SDL_BUTTON_LEFT);                 /* the arrow before the value */
    assert(options.volume == 95);
    SDL_Event wheel = {.wheel = {.type = SDL_EVENT_MOUSE_WHEEL, .y = -1}};
    overlay_event(&wheel);
    assert(options.volume == 90);
    picture("mouse");
    click(100, 0, SDL_BUTTON_RIGHT);
    click(10, 1, SDL_BUTTON_LEFT);                  /* beside the menu */
    click(100, 1, SDL_BUTTON_LEFT);                 /* Picture */
    click(100, 0, SDL_BUTTON_LEFT);
    assert(options.fullscreen);
    click(100, 0, SDL_BUTTON_RIGHT);
    assert(click(100, 0, SDL_BUTTON_RIGHT) == OVERLAY_CLOSED);
    /* A click does not bring the pointer back, and chooses nothing without it. */
    overlay_open();
    SDL_Event blind = {.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN, .button = SDL_BUTTON_LEFT, .x = 100, .y = 106}};
    assert(overlay_event(&blind) == OVERLAY_OPEN && !overlay_pointer(&x, &y));
    blind.button.button = SDL_BUTTON_RIGHT;
    assert(overlay_event(&blind) == OVERLAY_CLOSED);
    /* The game's own keys work here too. */
    overlay_open();
    key(SDL_SCANCODE_S), key(SDL_SCANCODE_S), key(SDL_SCANCODE_SPACE), key(SDL_SCANCODE_A);
    assert(options.volume == 85);
    key(SDL_SCANCODE_Q);
    assert(key(SDL_SCANCODE_Q) == OVERLAY_CLOSED);
}

static void file(void)
{
    const char *path = "build/native/options-test.txt";
    Options changed = options;
    assert(options_save(path));
    options = options_default;
    options_load(path);
    assert(!memcmp(&options, &changed, sizeof(options)));
    const char *bad = "volume = 900\r\nvsync = \nfast-forward speed = 4\r\nkey Circle = X\nkeyboard Confirm = No such key\nkeyboard Back, skip = X\nnonsense\n = \npad L2 = leftx\npad R2 = a";
    assert(SDL_SaveFile(path, bad, strlen(bad)));
    options_load(path);
    Options want = options_default;
    want.fast_speed = 4, want.key[DO_BACK] = SDL_SCANCODE_X, want.pad[PRESS_R2] = SDL_GAMEPAD_BUTTON_SOUTH;
    assert(!memcmp(&options, &want, sizeof(options)));
    options_load("build/native/no-such-file.txt");
    assert(!memcmp(&options, &options_default, sizeof(options)));
    SDL_RemovePath(path);
}

static void leave(void)
{
    overlay_open();
    assert(key(SDL_SCANCODE_ESCAPE) == OVERLAY_CLOSED);
    overlay_open();
    assert(pad(SDL_GAMEPAD_BUTTON_START) == OVERLAY_CLOSED);
    overlay_open();
    assert(pad(SDL_GAMEPAD_BUTTON_SOUTH) == OVERLAY_CLOSED);
    overlay_open();
    key(SDL_SCANCODE_UP);
    assert(key(SDL_SCANCODE_RETURN) == OVERLAY_OPEN);
    picture("quit");
    assert(key(SDL_SCANCODE_RETURN) == OVERLAY_OPEN);        /* Keep playing: back to the first page */
    key(SDL_SCANCODE_RETURN), key(SDL_SCANCODE_DOWN);
    assert(key(SDL_SCANCODE_RETURN) == OVERLAY_QUIT);
}

int main(int argc, char **argv)
{
    assert(SDL_Init(SDL_INIT_VIDEO));
    surface = SDL_CreateSurface(1280, 960, SDL_PIXELFORMAT_XRGB8888);
    renderer = SDL_CreateSoftwareRenderer(surface);
    assert(renderer && SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX));
    walk();
    file();
    mouse();
    leave();
    SDL_Quit();
    puts("Settings menu tests passed");
    return 0;
}
