/* The bar, the settings and their file. Leaves pictures to look at in build/native. */
#include "achievements.h"
#include "command.h"
#include "desktop_notice.h"
#include "extras.h"
#include "input.h"
#include "keep.h"
#include "discover.h"
#include "mods.h"
#include "options.h"
#include "overlay.h"
#include "platform.h"
#include "prompts.h"
#include "settings.h"
#include "ui.h"
#include "update.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static SDL_Renderer *renderer;
static SDL_Surface *surface;
static int sounds;
void menu_sound(int number) { (void)number, sounds++; }

static UpdateState update_is;           /* the updater has a test of its own */
static int updates_wanted;
UpdateState update_state(void) { return update_is; }
const char *update_version(void) { return "0.10.2"; }
int update_percent(void) { return 42; }
bool update_by_hand(void) { return false; }
void update_go(void) { updates_wanted++; }

/* What the Extras page changes, without a game */
static int cheat_values[CHEAT_EPISODE + 1], deeds, deed_is[3];
static bool allowed = true;
int cheat_get(Cheat what, int who, int which) { (void)who, (void)which; return cheat_values[what]; }
void cheat_set(Cheat what, int who, int which, int value) { (void)who, (void)which; cheat_values[what] = value; }
int cheat_can(Deed deed, int a) { (void)deed, (void)a; return allowed; }
void cheat_do(Deed deed, int a, int b) { deeds++, deed_is[0] = deed, deed_is[1] = a, deed_is[2] = b; }
int cheat_bag(int who) { (void)who; return 3; }
int cheat_player(void) { return 4; }
static bool cheated;
int cheat_used(void) { return cheated; }
int cheat_roams(void) { return allowed; }
int cheat_letter(int at) { return (unsigned char)"\x93\xFC\x97\x81\x82\xB7\x82\xE9"[at]; }      /* 入浴する */
int cheat_look(Look what, int who, int which)
{
    switch (what) {
    case LOOK_PLACE: return who == 3 ? PLACE_HOSPITAL : who == 15 ? PLACE_AWAY : who == 6 ? 32 : who;
    case LOOK_DOING: case LOOK_WHAT: return 8;
    case LOOK_NOW: return 5000;
    case LOOK_MEMORIES: return 96;
    case LOOK_WHEN: return which < 40 ? which * 100 : -1;
    case LOOK_FROM: return 1 << 2;
    case LOOK_TO: return which % 3 ? 1 << 4 : 0x18;
    case LOOK_TAG: return which % 5 ? 200 : which * 100;
    case LOOK_KNOWS: return which != 7;
    default: return (which * 7 + who) % 90;
    }
}

static OverlayChoice event(const SDL_Event *e)
{
    if (!settings_are_open())
        return overlay_event(e);
    settings_event(e);
    return OVERLAY_NOTHING;
}

static OverlayChoice key(SDL_Scancode code)
{
    SDL_Event e = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = code}};
    return event(&e);
}

static OverlayChoice pad(SDL_GamepadButton button)
{
    SDL_Event e = {.gbutton = {.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN, .button = button}};
    OverlayChoice choice = event(&e);
    e.type = SDL_EVENT_GAMEPAD_BUTTON_UP;
    event(&e);
    return choice;
}

static OverlayChoice mouse(int which, float x, float y)
{
    SDL_Event e = {.motion = {.type = SDL_EVENT_MOUSE_MOTION, .x = x, .y = y}};
    event(&e);
    e.button = (SDL_MouseButtonEvent){.type = SDL_EVENT_MOUSE_BUTTON_DOWN, .button = which, .x = x, .y = y};
    OverlayChoice choice = event(&e);
    e.button.type = SDL_EVENT_MOUSE_BUTTON_UP;
    event(&e);
    return choice;
}

static void frames(int times, int each)
{
    while (times--) {
        ui_clock += each;
        SDL_SetRenderDrawColor(renderer, 60, 90, 120, 255);
        SDL_RenderClear(renderer);
        ui_begin(renderer, (SDL_FRect){0, 0, 1280, 960}, 640, false);
        if (settings_are_open())
            settings_draw(640);
        overlay_draw(640);
        achievements_draw(640);
        ui_end();
        SDL_RenderPresent(renderer);
    }
}
static void draw(int times) { frames(times, 20); }

static void picture(const char *name)
{
    char path[100];
    frames(32, 50);                             /* until nothing moves but the light in the backdrop */
    snprintf(path, sizeof(path), "build/native/overlay-%s.bmp", name);
    assert(SDL_SaveBMP(surface, path));
}

/* The settings stay until their bars are gone, and take nothing more. */
static bool closes(void)
{
    const int volume = options.volume;
    if (!settings_are_open())
        return false;
    draw(10);
    key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RIGHT);
    const bool still = settings_are_open();
    draw(40);
    return still && !settings_are_open() && options.volume == volume;
}

static void times(int n, SDL_Scancode code) { while (n--) key(code); }

static void bar(void)
{
    overlay_open();
    assert(overlay_is_open());
    picture("bar");
    key(SDL_SCANCODE_D);                            /* the first key only shows what is chosen */
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_SETTINGS && !overlay_is_open());
    overlay_open();
    times(3, SDL_SCANCODE_D);
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_LOAD);
    overlay_open();
    times(4, SDL_SCANCODE_RIGHT);
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_NOTHING && overlay_is_open());    /* asks */
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_NOTHING && overlay_is_open());    /* no: back to the bar */
    key(SDL_SCANCODE_SPACE), times(2, SDL_SCANCODE_A);
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_TITLE && !overlay_is_open());
    /* With a controller. The right button confirms unless the player wants the bottom one. */
    overlay_open();
    pad(SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    assert(pad(SDL_GAMEPAD_BUTTON_EAST) == OVERLAY_NOTHING);
    picture("quit");
    pad(SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    assert(pad(SDL_GAMEPAD_BUTTON_EAST) == OVERLAY_QUIT);
    overlay_open();
    options.cross_confirms = true;
    pad(SDL_GAMEPAD_BUTTON_DPAD_LEFT), pad(SDL_GAMEPAD_BUTTON_SOUTH), pad(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
    assert(pad(SDL_GAMEPAD_BUTTON_SOUTH) == OVERLAY_TITLE);
    options.cross_confirms = false;
    /* What opens it hides it, but a question first. */
    overlay_open();
    pad(SDL_GAMEPAD_BUTTON_DPAD_LEFT), pad(SDL_GAMEPAD_BUTTON_EAST), pad(SDL_GAMEPAD_BUTTON_BACK);
    assert(overlay_is_open());
    pad(SDL_GAMEPAD_BUTTON_BACK);
    assert(!overlay_is_open());
    overlay_open();
    key(SDL_SCANCODE_ESCAPE);
    assert(!overlay_is_open());
    /* A new version: alone, or over the bar, which is there again afterwards */
    overlay_in_game = true;
    overlay_ask_restart();
    times(2, SDL_SCANCODE_LEFT);
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_RESTART && !overlay_is_open());
    overlay_ask_restart();
    key(SDL_SCANCODE_ESCAPE);
    assert(!overlay_is_open());
    overlay_open(), overlay_ask_restart();
    picture("restart-bar");
    key(SDL_SCANCODE_ESCAPE);
    assert(overlay_is_open());
    key(SDL_SCANCODE_ESCAPE);
    assert(!overlay_is_open());
    settings_japanese = true, overlay_ask_restart();
    picture("restart-japanese");
    settings_japanese = overlay_in_game = false, overlay_close();
    draw(80);
    /* The mouse. A click does not bring the pointer back, and chooses nothing without it. */
    float x, y;
    overlay_open();
    SDL_Event blind = {.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN, .button = SDL_BUTTON_LEFT, .x = 60, .y = 15}};
    assert(event(&blind) == OVERLAY_NOTHING && !command_mouse(&x, &y));
    assert(mouse(SDL_BUTTON_LEFT, 500, 300) == OVERLAY_NOTHING && overlay_is_open());
    assert(mouse(SDL_BUTTON_LEFT, 60, 0) == OVERLAY_SETTINGS);      /* at the very edge too */
    overlay_open();
    mouse(SDL_BUTTON_RIGHT, 60, 300);
    assert(!overlay_is_open() && sounds);
}

static void pages(void)
{
    settings_pack = true;
    settings_open();
    key(SDL_SCANCODE_DOWN);                         /* shows */
    key(SDL_SCANCODE_RIGHT);                        /* one of the game's own */
    assert(options.time_speed == 2);
    times(2, SDL_SCANCODE_LEFT);
    assert(options.time_speed == 1);
    picture("game");
    key(SDL_SCANCODE_TAB), key(SDL_SCANCODE_RETURN);
    assert(options.fullscreen);
    key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_LEFT);
    assert(!options.widescreen);
    picture("screen");
    key(SDL_SCANCODE_TAB), key(SDL_SCANCODE_LEFT);
    assert(options.resolution == 4);
    key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RIGHT);
    assert(!options.hd);
    key(SDL_SCANCODE_DOWN), times(2, SDL_SCANCODE_RIGHT);
    assert(options.lighting == LIGHTING_ADVANCED);
    key(SDL_SCANCODE_RIGHT);
    assert(options.lighting == LIGHTING_ORIGINAL);
    picture("graphics");
    settings_pack = false;
    key(SDL_SCANCODE_UP), key(SDL_SCANCODE_UP), key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RIGHT);
    assert(!options.hd && options.lighting == LIGHTING_ENHANCED);       /* without a pack its row is not there */
    key(SDL_SCANCODE_TAB), times(30, SDL_SCANCODE_LEFT);
    assert(options.volume == 0);
    key(SDL_SCANCODE_RIGHT);
    assert(options.volume == 5);
    picture("sound");
    key(SDL_SCANCODE_TAB), key(SDL_SCANCODE_LEFT);
    assert(options.cross_confirms);
    key(SDL_SCANCODE_DOWN), times(2, SDL_SCANCODE_RIGHT);
    assert(options.prompts == PROMPTS_XBOX);
    picture("controls");
    /* Now the bottom button chooses and the right one goes back. */
    pad(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
    for (int i = 0; i < PRESS_FAST - 1; i++)
        pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    pad(SDL_GAMEPAD_BUTTON_SOUTH);                  /* the row was the second one */
    picture("catching");
    key(SDL_SCANCODE_ESCAPE);
    assert(settings_are_open() && options.pad[PRESS_LEFT] == SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN), pad(SDL_GAMEPAD_BUTTON_SOUTH), pad(SDL_GAMEPAD_BUTTON_LEFT_STICK);
    assert(options.pad[PRESS_FAST] == SDL_GAMEPAD_BUTTON_LEFT_STICK && options.pad[PRESS_L3] == SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1);
    pad(SDL_GAMEPAD_BUTTON_DPAD_UP), pad(SDL_GAMEPAD_BUTTON_SOUTH);
    SDL_Event trigger = {.gaxis = {.type = SDL_EVENT_GAMEPAD_AXIS_MOTION, .axis = SDL_GAMEPAD_AXIS_LEFT_TRIGGER, .value = 30000}};
    settings_event(&trigger);
    assert(options.pad[PRESS_LEFT] == PAD_TRIGGER + SDL_GAMEPAD_AXIS_LEFT_TRIGGER && options.pad[PRESS_L2] == SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    picture("buttons");
    key(SDL_SCANCODE_TAB), times(DO_CONFIRM, SDL_SCANCODE_DOWN);
    key(SDL_SCANCODE_RETURN), key(SDL_SCANCODE_F9), key(SDL_SCANCODE_F11), key(SDL_SCANCODE_Q);
    assert(options.key[DO_CONFIRM] == SDL_SCANCODE_Q && options.key[DO_BACK] == SDL_SCANCODE_SPACE);
    picture("keys");
    key(SDL_SCANCODE_ESCAPE);
    assert(closes());
    settings_menu_entry = true, overlay_in_game = true;         /* HERZ is the last tab */
    settings_open();
    pad(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER), times(4, SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RETURN);
    assert(settings_in_menu);
    picture("herz");
    key(SDL_SCANCODE_UP), key(SDL_SCANCODE_RETURN);
    assert(!options.discord);
    picture("herz-discord");
    key(SDL_SCANCODE_RETURN);
    key(SDL_SCANCODE_UP), key(SDL_SCANCODE_RETURN);
    assert(!options.notices);
    picture("herz-notices");
    key(SDL_SCANCODE_RETURN);
    times(2, SDL_SCANCODE_UP), key(SDL_SCANCODE_RETURN);
    assert(updates_wanted == 1);
    update_is = UPDATE_READY;                       /* choosing it asks, over the settings */
    key(SDL_SCANCODE_RETURN);
    assert(updates_wanted == 1 && overlay_is_open() && settings_are_open());
    picture("restart");
    assert(overlay_event(&(SDL_Event){.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = SDL_SCANCODE_RETURN}}) == OVERLAY_NOTHING);     /* later */
    assert(!overlay_is_open() && settings_are_open());
    draw(20);
    static const char *const names[] = {"unknown", "checking", "newest", "found", "loading", "ready", "failed"};
    for (update_is = UPDATE_CHECKING; update_is <= UPDATE_FAILED; update_is++) {
        char name[40];
        snprintf(name, sizeof(name), "update-%s", names[update_is]);
        picture(name);
    }
    update_is = UPDATE_FOUND;
    settings_close();
    settings_japanese = true;
    settings_open();
    pad(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
    picture("update-japanese");
    settings_menu_entry = false, update_is = UPDATE_UNKNOWN;
    settings_close(), settings_open();
    pad(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER), pad(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
    picture("japanese");
    settings_close();
    settings_japanese = overlay_in_game = false;
}

static void file(void)
{
    const char *path = "build/native/options-test.txt";
    Options changed = options;
    assert(options_save(path));
    options = options_default;
    options_load(path);
    assert(!memcmp(&options, &changed, sizeof(options)));
    const char *bad = "volume = 900\r\nvsync = \nfast-forward speed = 4\r\nextras = 1\nkey Circle = X\nkeyboard Confirm = No such key\nkeyboard Back, skip = X\nnonsense\n = \npad L2 = leftx\npad R2 = a";
    assert(SDL_SaveFile(path, bad, strlen(bad)));
    options_load(path);
    Options want = options_default;
    want.fast_speed = 4, want.key[DO_BACK] = SDL_SCANCODE_X, want.pad[PRESS_R2] = SDL_GAMEPAD_BUTTON_SOUTH;
    assert(!memcmp(&options, &want, sizeof(options)));
    options.extras = true;                          /* off again at the next start */
    assert(options_save(path));
    options_load(path);
    assert(!options.extras);
    options_load("build/native/no-such-file.txt");
    assert(!memcmp(&options, &options_default, sizeof(options)));
    SDL_RemovePath(path);
}

static void clicks(void)
{
    enum { ROW = 39, FIRST = 98 + 12, METER = 20 + 260 };
    options = options_default;
    settings_open();
    mouse(SDL_BUTTON_LEFT, 243, 72);                /* the Sound tab */
    picture("nothing");                             /* the pointer is on the tab, so no row is highlighted */
    mouse(SDL_BUTTON_LEFT, 100, FIRST);
    assert(options.volume == 100);
    mouse(SDL_BUTTON_LEFT, METER + 115, FIRST);     /* the middle of the meter */
    assert(options.volume == 50);
    SDL_Event wheel = {.wheel = {.type = SDL_EVENT_MOUSE_WHEEL, .y = -1}};
    settings_event(&wheel);
    assert(options.volume == 45);
    picture("mouse");
    mouse(SDL_BUTTON_LEFT, METER + 115, FIRST + ROW), mouse(SDL_BUTTON_LEFT, METER, FIRST + 3 * ROW);
    assert(options.voices == 50 && options.sounds == 100 && options.music == 0);
    mouse(SDL_BUTTON_LEFT, 560, FIRST + 4 * ROW);   /* "MONO", beside "STEREO" */
    assert(options.mono);
    mouse(SDL_BUTTON_LEFT, 10, FIRST + 4 * ROW);    /* beside the rows */
    assert(options.mono);
    mouse(SDL_BUTTON_RIGHT, 100, FIRST);
    assert(closes());
    /* A long page: its arrow is there only if there is more. */
    settings_open();
    mouse(SDL_BUTTON_LEFT, 503, 72);                /* the Keys tab */
    mouse(SDL_BUTTON_LEFT, 601, 85), mouse(SDL_BUTTON_LEFT, 601, 305);
    mouse(SDL_BUTTON_LEFT, 100, 93 + 12);           /* the fifth line, where Run is */
    SDL_Event press = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = SDL_SCANCODE_R}};
    settings_event(&press);
    assert(options.key[DO_RUN] == SDL_SCANCODE_R);
    picture("list");
    settings_close();
    options = options_default;
    /* The game's own keys work here too. */
    settings_open();
    key(SDL_SCANCODE_S), key(SDL_SCANCODE_S), key(SDL_SCANCODE_SPACE);
    assert(options.fast_speed == 3);
    key(SDL_SCANCODE_S), key(SDL_SCANCODE_S), key(SDL_SCANCODE_SPACE);
    assert(options.skip_opening);
    key(SDL_SCANCODE_S), key(SDL_SCANCODE_SPACE);
    assert(settings_japanese);
    key(SDL_SCANCODE_SPACE);
    assert(!settings_japanese);
    draw(30);
    key(SDL_SCANCODE_Q);
    assert(closes());
}

/* The list of mods: switched with a click or Confirm, moved by dragging or with left and right */
/* The extras begin with the achievements and the mods. The setting below the mods brings the other pages. */
static void open_extras(int tab)
{
    extras_open();
    key(SDL_SCANCODE_DOWN), times(tab, SDL_SCANCODE_TAB);       /* the first key only shows what is chosen */
}

/* Mods to get, without the internet */
Offer offers[DISCOVER_MOST];
int offers_count;
static ListState listing;
static OfferState offered[] = {OFFER_NEW, OFFER_LOADING, OFFER_UPDATE, OFFER_INSTALLED, OFFER_TOO_NEW, OFFER_WAITING, OFFER_NO_ANSWER, OFFER_NO_ROOM, OFFER_WRONG};
static int looked, got = -1;
void discover_look(void) { looked++; }
ListState discover_list(void) { return listing; }
OfferState discover_offer(int i) { return offered[i]; }
int discover_percent(void) { return 43; }
bool discover_choose(int i) { got = i; return offered[i] != OFFER_INSTALLED; }

static void discover_page(void)
{
    static const char *const names[] = {"HD textures", "Another mod with quite a long name that has to be cut", "English translation", "Different music", "From the future",
                                        "Costumes", "Spanish translation", "Large one", "Bad one"};
    char name[60];
    open_extras(0), times(2, SDL_SCANCODE_TAB), times(1, SDL_SCANCODE_TAB);
    assert(mods_count > 5);
    times(mods_count, SDL_SCANCODE_DOWN);
    picture("discover-button");
    listing = LIST_ASKING, key(SDL_SCANCODE_SPACE);
    assert(looked == 1);
    picture("discover-asking");
    listing = LIST_FAILED;
    picture("discover-failed");
    key(SDL_SCANCODE_SPACE);
    assert(looked == 2 && got < 0);
    for (unsigned i = 0; i < SDL_arraysize(names); i++)
        offers[i] = (Offer){.id = (char *)names[i], .name = (char *)names[i], .version = (char *)"1.1.0", .author = (char *)"sandrscore", .size = i % 2 ? 13602908 : 2453744781,
                            .about = (char *)"All pictures of the game in up to four times their size. F10 switches them on and off."};
    offers_count = SDL_arraysize(names), listing = LIST_THERE;
    for (int i = 0; i < offers_count; i++, key(SDL_SCANCODE_DOWN)) {
        snprintf(name, sizeof(name), "discover-%d", i);
        picture(name);
        got = -1, key(SDL_SCANCODE_SPACE);
        assert(got == i);
    }
    picture("discover-back");
    settings_look_again();
    key(SDL_SCANCODE_SPACE);                    /* back, to the line that led there */
    key(SDL_SCANCODE_SPACE);
    assert(looked == 3);
    got = -1, mouse(SDL_BUTTON_LEFT, 200, 93 + 12 + 26);
    assert(got == 1);
    mouse(SDL_BUTTON_RIGHT, 200, 200);          /* one step back only */
    assert(settings_are_open());
    draw(20);
    const bool was = mods[mods_count - 1]->on;
    key(SDL_SCANCODE_UP), key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_SPACE), offers_count = 1, listing = LIST_THERE;
    assert(looked == 4 && mods[mods_count - 1]->on == was);
    settings_japanese = 1, offers_count = SDL_arraysize(names);
    times(2, SDL_SCANCODE_DOWN);
    picture("discover-japanese");
    settings_japanese = 0;
    key(SDL_SCANCODE_ESCAPE), draw(60);
    assert(!settings_are_open());               /* Escape leaves the page as everywhere */
    offers_count = 0;
}

/* From the title menu, where there are only two tabs and the switch below the mods is dark */
static void mod_page(void)
{
    enum { LINE = 26, FIRST = 93 + 12, FOOT = 294 + 12, ON = 20 + 250 + 115 };
    mods_look_in("build/native/test-mods");
    options.extras = true;
    open_extras(0), times(2, SDL_SCANCODE_TAB);
    picture("title-achievements");
    key(SDL_SCANCODE_TAB);
    assert(mods_count > 5 && mods[0]->on && !mods[0]->problem);
    Mod *first = mods[0], *second = mods[1];
    key(SDL_SCANCODE_SPACE);
    assert(!first->on);
    key(SDL_SCANCODE_RIGHT);
    assert(mods[0] == second && mods[1] == first);
    key(SDL_SCANCODE_SPACE);
    assert(first->on && second->on);
    picture("mods");
    key(SDL_SCANCODE_LEFT), key(SDL_SCANCODE_LEFT);
    assert(mods[0] == first);
    mouse(SDL_BUTTON_LEFT, 200, FIRST);
    assert(!first->on && mods[0] == first);
    mouse(SDL_BUTTON_LEFT, 200, FIRST);
    SDL_Event e = {.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN, .button = SDL_BUTTON_LEFT, .x = 200, .y = FIRST}};
    event(&e);
    for (int line = 1; line <= 2; line++) {
        SDL_Event moved = {.motion = {.type = SDL_EVENT_MOUSE_MOTION, .state = SDL_BUTTON_LMASK, .x = 200, .y = FIRST + line * LINE}};
        event(&moved);
    }
    e.button.type = SDL_EVENT_MOUSE_BUTTON_UP;
    event(&e);
    assert(mods[2] == first && mods[0] == second && first->on);
    /* One that cannot be used stays as it is, and says why. */
    int bad = 0;
    while (!mods[bad]->problem)
        bad++;
    const bool was = mods[bad]->on;
    pad(SDL_GAMEPAD_BUTTON_DPAD_UP), pad(SDL_GAMEPAD_BUTTON_DPAD_UP);
    for (int i = 0; i < bad; i++)
        pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    pad(SDL_GAMEPAD_BUTTON_EAST);
    assert(mods[bad]->on == was);
    picture("bad-mod");
    for (int i = bad; i <= mods_count; i++)
        pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    picture("mods-folder");
    pad(SDL_GAMEPAD_BUTTON_DPAD_DOWN), pad(SDL_GAMEPAD_BUTTON_EAST);            /* over the switch to the tabs, and into the list */
    picture("title-mods");
    key(SDL_SCANCODE_UP), key(SDL_SCANCODE_UP);                                 /* the other way: the folder and not the switch */
    mouse(SDL_BUTTON_LEFT, ON + 130, FOOT);
    picture("title-switch");
    assert(options.extras && !overlay_is_open() && settings_are_open());
    options.extras = false;
    mouse(SDL_BUTTON_LEFT, ON, FOOT);
    assert(!options.extras && !overlay_is_open());
    settings_close();
}

/* An answer in the window over the page */
static OverlayChoice answer(SDL_Scancode code)
{
    SDL_Event e = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = code}};
    OverlayChoice c = overlay_event(&e);
    e.key.type = SDL_EVENT_KEY_UP, overlay_event(&e);
    return c;
}

/* As from a disc without its first archive: green where the first Angel's card has its picture, red around that */
static int reads;
static SDL_Surface *disc_picture(const char *file, const char *member)
{
    reads++;
    if (strcmp(file, "EVENT/S001.HAR") || strcmp(member, "s001_01a.zpt"))
        return NULL;
    SDL_Surface *s = SDL_CreateSurface(512, 256, SDL_PIXELFORMAT_RGBA32);
    SDL_FillSurfaceRect(s, NULL, SDL_MapSurfaceRGBA(s, 255, 0, 0, 255));
    SDL_FillSurfaceRect(s, &(SDL_Rect){70, 10, 202, 236}, SDL_MapSurfaceRGBA(s, 0, 255, 0, 255));
    return s;
}

/* How much of the window has this color */
static int pixels_of(int red, int green)
{
    Uint8 r, g, b, a;
    int n = 0;
    for (int y = 0; y < surface->h; y++)
        for (int x = 0; x < surface->w; x++)
            n += SDL_ReadSurfacePixel(surface, x, y, &r, &g, &b, &a) && r == red && g == green && !b;
    return n;
}

/* What counts, what does not, and the file */
static void achievements(void)
{
    enum { ANGEL = 0, RAMIEL = 1, NEW_WEAPONS = 4, FEAST = 5, NEW_EVAS = 6, KAWORU = 12, WATERMELONS = 13, UNIT_04 = 15, GIANT = 16, KISS = 17, HOPELESS = 25, TV = 32, SECRETS = 34, ITEMS = 35,
           PORTRAITS = 36, ENEMIES = 37, SCENARIOS = 38, ENDINGS = 39, HIDDEN = 19 };
    const char *path = "build/native/achievements.txt";
    SDL_RemovePath(path);
    achievements_load(path);
    assert(!achievements_earned() && !strcmp(achievement(TV).name.en, "???") && achievement(PORTRAITS).need == 14);
    /* The hidden ones come last, each with a hint of its own. What becomes known brings one each to its place. */
    for (int i = 0; i < ACHIEVEMENTS; i++)
        assert(!strcmp(achievement(achievement_at(i)).name.en, "???") == (i >= ACHIEVEMENTS - HIDDEN));
    assert(achievement_at(0) == ANGEL && achievement_at(ACHIEVEMENTS - 1) == ENDINGS);
    desktop_notice(NOTICE_KNOWN, KNOWN_KAJI);
    assert(strcmp(achievement(WATERMELONS).name.en, "???") && !strcmp(achievement(UNIT_04).name.en, "???") && !achievement(WATERMELONS).earned);
    assert(achievement_at(8) == WATERMELONS);
    achievements_load(path);
    assert(strcmp(achievement(WATERMELONS).name.en, "???"));
    desktop_notice(NOTICE_SCENE, 41);
    assert(achievement(KAWORU).earned && strcmp(achievement(UNIT_04).name.en, "???") && !achievement(UNIT_04).earned);
    SDL_SaveFile(path, "kaworu = 20000000000 earned\n", 28);
    achievements_load(path);
    assert(strcmp(achievement(UNIT_04).name.en, "???") && !strcmp(achievement(WATERMELONS).name.en, "???") && !strcmp(achievement(GIANT).name.en, "???"));
    assert(!strcmp(achievement(SCENARIOS).name.en, "???"));
    desktop_notice(NOTICE_KNOWN, KNOWN_SCENARIOS);
    assert(achievement(SCENARIOS).need == 10 && achievement_at(ACHIEVEMENTS - 2) == TV && !strcmp(achievement(HOPELESS).name.en, "???"));
    desktop_notice(NOTICE_KNOWN, KNOWN_HARDEST);
    assert(!strcmp(achievement(HOPELESS).name.en, "A Hopeless Situation") && !achievement(HOPELESS).earned);
    /* A game over plays an ending too, but is none */
    desktop_notice(NOTICE_ENDING, 0);
    assert(!strcmp(achievement(ENDINGS).name.en, "???"));
    achievements_load(path);
    assert(!strcmp(achievement(ENDINGS).name.en, "???"));
    desktop_notice(NOTICE_ENDING, 4);
    assert(achievement(ENDINGS).need == 6 && achievement(ENDINGS).done == 2);
    achievements_load(path);
    assert(achievement(ENDINGS).need == 6);
    SDL_SaveFile(path, "all-scenarios = 2\n", 18);            /* from before it was hidden: one is finished, so there are more */
    achievements_load(path);
    assert(achievement(SCENARIOS).need == 10 && achievement(SCENARIOS).done == 1);
    SDL_RemovePath(path);
    achievements_load(path);
    for (int i = 0; i < ACHIEVEMENTS; i++)
        for (int j = 0; j < i; j++)
            assert(strcmp(achievement(i).name.en, achievement(j).name.en) || strcmp(achievement(i).goal.en, achievement(j).goal.en));
    draw(1), sounds = 0;
    /* Not with cheats, and not while something from the Extras page runs */
    cheated = true, desktop_notice(NOTICE_ENEMY, 8), cheated = false;
    overlay_viewing = true, desktop_notice(NOTICE_ENEMY, 8), overlay_viewing = false;
    assert(!achievements_earned() && !achievement(ENEMIES).done && !SDL_GetPathInfo(path, NULL));
    desktop_notice(NOTICE_DEED, DEED_PILOT), desktop_notice(NOTICE_ENEMY, 8);
    assert(achievements_earned() == 2 && achievement(ANGEL).earned && achievement(RAMIEL).earned && achievement(ENEMIES).done == 1);
    picture("achievement");
    assert(sounds == 1);
    draw(400);
    assert(sounds == 2);                                        /* one after the other */
    draw(800), sounds = 0;
    desktop_notice(NOTICE_ENEMY, 8), desktop_notice(NOTICE_ENEMY, 30), desktop_notice(NOTICE_ENEMY, 2);     /* the last is no enemy */
    draw(10);
    assert(achievements_earned() == 2 && achievement(ENEMIES).done == 2 && !sounds);
    desktop_notice(NOTICE_SECRETS, 9), desktop_notice(NOTICE_SECRETS, 4);       /* the most in one game */
    assert(achievement(SECRETS).done == 9 && !achievement(SECRETS).earned);
    assert(!strcmp(achievement(FEAST).name.en, "???") && !strcmp(achievement(NEW_EVAS).name.en, "???"));
    options.notices = false;
    desktop_notice(NOTICE_SCENE, 88), desktop_notice(NOTICE_SCENE, 91);
    assert(!achievement(NEW_WEAPONS).earned && !achievement(NEW_EVAS).earned);
    desktop_notice(NOTICE_DEED, DEED_FEAST), desktop_notice(NOTICE_SCENE, 89), desktop_notice(NOTICE_SCENE, 90);
    assert(achievement(FEAST).earned && achievement(NEW_EVAS).earned && achievement(NEW_WEAPONS).earned);
    draw(1), options.notices = true;
    options.notices = false;                                    /* earned without a card, also later */
    desktop_notice(NOTICE_DEED, DEED_KISS), desktop_notice(NOTICE_ENDING, 5);
    draw(10), options.notices = true, draw(10);
    assert(achievement(KISS).earned && !sounds);
    for (int i = 44; i <= 57; i++) {
        assert(!achievement(PORTRAITS).earned);
        desktop_notice(NOTICE_SCENE, i);
    }
    assert(achievement(PORTRAITS).earned && achievement(TV).earned);
    const int earned = achievements_earned();                   /* with the watermelons, which are Kaji's story */
    assert(earned == 9);
    achievements_load(path);
    assert(achievements_earned() == earned && !strcmp(achievement(KISS).name.en, "Just Killing Time") && achievement(ENEMIES).done == 2 &&
           achievement(SECRETS).done == 9);
    /* All 17, and every item somebody can get */
    for (int i = 6; i <= 30; i++)
        desktop_notice(NOTICE_ENEMY, i);
    assert(achievement(ENEMIES).earned);
    for (int i = 1; i <= CHEAT_ITEMS; i++)
        desktop_notice(NOTICE_ITEM, i);
    assert(achievement(ITEMS).earned && achievement(ITEMS).need == 61);
    achievements_load(path);
    assert(achievement(ITEMS).earned);
    /* The longest names fit on their cards, in both languages */
    for (int language = 0; language < 2; language++) {
        settings_japanese = language;
        achievements_load(NULL);
        for (int i = 0; i < ACHIEVEMENTS; i++)
            assert(ui_has(UI_MONO, SAY(achievement(i).goal)));  /* the hints */
        open_extras(0);
        times(18, SDL_SCANCODE_DOWN);
        picture(language ? "achievements-hints-japanese" : "achievements-hints");
        settings_close(), draw(30);
        for (int i = 0; i <= 90; i++)
            for (int what = NOTICE_ENEMY; what <= NOTICE_DEED; what++)
                desktop_notice(what, i);
        assert(achievements_earned() == ACHIEVEMENTS);
        for (int i = 0; i < ACHIEVEMENTS; i++) {
            const Achievement a = achievement(i);
            assert(ui_has(UI_SERIF, SAY(a.name)) && ui_has(UI_MONO, SAY(a.goal)));
            assert(ui_width(UI_SERIF, 17, SAY(a.name)) < 250);
        }
        picture(language ? "achievement-japanese" : "achievement-all");
        open_extras(0);
        key(SDL_SCANCODE_DOWN);
        picture(language ? "achievements-earned-japanese" : "achievements-earned");
        times(16, SDL_SCANCODE_DOWN);
        picture(language ? "achievements-long-japanese" : "achievements-long");
        settings_close();
    }
    settings_japanese = 0;
    /* Their pictures are read once each, and only those that have been on the screen */
    achievements_load(path);
    achievement_picture = disc_picture, reads = 0;
    open_extras(0);
    picture("achievements-pictures");
    assert(reads == 8 && pixels_of(0, 255) > 70 * 70 && !pixels_of(255, 0));
    draw(4);
    assert(reads == 8);
    settings_close(), draw(20);
    open_extras(0);
    times(8, SDL_SCANCODE_DOWN);                                /* some that have begun */
    picture("achievements-begun");
    key(SDL_SCANCODE_UP), draw(4);
    picture("achievements-begun-up");
    /* Down to the last ones, side by side, then to the tabs, and back to the first */
    times(12, SDL_SCANCODE_DOWN), sounds = 0;
    key(SDL_SCANCODE_RIGHT);
    assert(sounds == 1);
    key(SDL_SCANCODE_LEFT);
    assert(sounds == 2);
    picture("achievements-last");
    key(SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_DOWN), sounds = 0;
    key(SDL_SCANCODE_LEFT);
    assert(!sounds);
    /* With the mouse: the card below it, and what is there once the wheel has turned */
    mouse(SDL_BUTTON_LEFT, 400, 110);
    cheated = true;
    picture("achievements-mouse");
    SDL_Event wheel = {.wheel = {.type = SDL_EVENT_MOUSE_WHEEL, .y = -1}};
    sounds = 0, event(&wheel);
    draw(60);
    assert(sounds == 1);
    mouse(SDL_BUTTON_LEFT, 320, 440);                  /* none */
    picture("achievements-cheated");
    cheated = false;
    assert(!achievements_note());
    picture("achievements-none");
    /* In a wide window, and in the PS2's own resolution */
    for (int low = 0; low < 2; low++) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255), SDL_RenderClear(renderer);
        ui_clock += 20;
        ui_begin(renderer, low ? (SDL_FRect){0, 0, 1280, 960} : (SDL_FRect){0, 120, 1280, 720}, low ? 640 : 853, low);
        settings_draw(low ? 640 : 853);
        ui_end();
        SDL_RenderPresent(renderer);
        assert(SDL_SaveBMP(surface, low ? "build/native/overlay-achievements-low.bmp" : "build/native/overlay-achievements-wide.bmp"));
    }
    settings_close();
}

static void extras_mods(void)
{
    enum { MODS = 1, FOOT = 294 + 12, ON = 20 + 250 + 115 };
    options.extras = false, cheated = false, options.cheats = HOLD_POWER | HOLD_NO_LAUNCH, extras_clock = 6;
    open_extras(0);
    picture("extras-achievements");
    times(2, SDL_SCANCODE_TAB), times(3, SDL_SCANCODE_TAB);     /* there are two tabs */
    Mod *first = mods[0];
    const bool was = first->on;
    key(SDL_SCANCODE_SPACE);
    assert(first->on != was && mods_count > 5);
    key(SDL_SCANCODE_SPACE);
    picture("extras-mods-only");
    times(2, SDL_SCANCODE_UP);                                  /* over the tabs, to the setting at the end */
    picture("extras-switch");
    /* The first time it asks, and nothing has changed until then. */
    key(SDL_SCANCODE_SPACE);
    assert(overlay_is_open() && !options.extras);
    picture("extras-ask");
    assert(answer(SDL_SCANCODE_SPACE) == OVERLAY_NOTHING && !overlay_is_open() && settings_are_open() && !options.extras);
    draw(20), key(SDL_SCANCODE_SPACE);
    answer(SDL_SCANCODE_LEFT);
    assert(answer(SDL_SCANCODE_SPACE) == OVERLAY_CHEATS && !overlay_is_open() && settings_are_open());
    extras_allow();                                             /* as game.c does */
    draw(20);
    assert(options.extras && options.cheats == HOLD_NO_LAUNCH && !extras_clock && first->on == was);       /* nothing from before is a cheat now */
    picture("extras-mods");
    /* Not again, until a file is loaded or saved. */
    key(SDL_SCANCODE_SPACE);
    assert(!options.extras);
    key(SDL_SCANCODE_SPACE);
    assert(options.extras && !overlay_is_open());
    key(SDL_SCANCODE_SPACE), extras_warn_again(), key(SDL_SCANCODE_SPACE);
    assert(!options.extras && overlay_is_open());
    answer(SDL_SCANCODE_ESCAPE);
    assert(!overlay_is_open() && !options.extras);
    /* Loading a game turns off what stays on. The switch and the scenes to skip are no cheats. */
    options.extras = true, options.cheats = HOLD_ALL, extras_clock = 6;
    extras_cheats_off();
    assert(options.extras && options.cheats == HOLD_SCENES && !extras_clock);
    options.extras = false;
    /* And not where cheats were used already */
    cheated = true, draw(20), key(SDL_SCANCODE_SPACE);
    assert(options.extras && !overlay_is_open());
    settings_close();
    open_extras(MODS);
    times(mods_count + 1, SDL_SCANCODE_DOWN);                   /* the button for the folder is the last in the list */
    picture("extras-folder");
    mouse(SDL_BUTTON_LEFT, ON + 130, FOOT);                     /* OFF, with the mouse */
    assert(!options.extras);
    mouse(SDL_BUTTON_LEFT, ON, FOOT);
    assert(options.extras);
    settings_close();
    settings_japanese = 1, open_extras(0);
    picture("extras-achievements-japanese");
    key(SDL_SCANCODE_TAB), times(2, SDL_SCANCODE_UP);
    picture("extras-switch-japanese");
    cheated = false, extras_warn_again(), times(2, SDL_SCANCODE_SPACE);
    picture("extras-ask-japanese");
    answer(SDL_SCANCODE_ESCAPE), settings_close();
    settings_japanese = 0, cheated = true, options.extras = true, options.cheats = 0;
}

static void extras(void)
{
    static const char *const names[] = {"info", "character", "feelings", "items", "play", "world", "angels", "rules", "evas", "battle", "events", "scenes"};
    char name[60];
    options = options_default, overlay_in_game = true;
    overlay_open();
    picture("bar-extras");
    times(2, SDL_SCANCODE_D);
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_EXTRAS);
    overlay_viewing = true, overlay_open();
    times(2, SDL_SCANCODE_D);
    assert(key(SDL_SCANCODE_SPACE) == OVERLAY_RETURN);
    overlay_open();
    picture("bar-viewing");
    times(3, SDL_SCANCODE_D), key(SDL_SCANCODE_SPACE);
    assert(overlay_is_open());                              /* Quit asks */
    overlay_viewing = false, overlay_hide();
    cheat_values[CHEAT_MONEY] = 12500, cheat_values[CHEAT_AT] = 60, cheat_values[CHEAT_LOVE] = -35, cheat_values[CHEAT_EVA] = 80;
    achievements();
    extras_mods();
    for (settings_japanese = 0; settings_japanese < 2; settings_japanese++) {
        open_extras(2);
        for (unsigned i = 0; i < SDL_arraysize(names); i++) {
            key(SDL_SCANCODE_DOWN);
            snprintf(name, sizeof(name), "extras-%s%s", names[i], settings_japanese ? "-japanese" : "");
            picture(name);
            key(SDL_SCANCODE_TAB);
        }
        settings_close();
    }
    settings_japanese = 0;
    /* Money: a step, and faster while the key is held */
    open_extras(3);
    key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_LEFT);
    assert(cheat_values[CHEAT_MONEY] == 12400);
    times(40, SDL_SCANCODE_RIGHT);
    assert(cheat_values[CHEAT_MONEY] > 50000 && cheat_values[CHEAT_MONEY] < 999999);
    times(300, SDL_SCANCODE_RIGHT);
    assert(cheat_values[CHEAT_MONEY] == 999999);
    key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_SPACE);
    assert(deeds == 1 && deed_is[0] == DEED_REST && deed_is[1] == 4 && settings_are_open());
    /* An item, chosen with the arrows and given with Confirm */
    times(2, SDL_SCANCODE_TAB), key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_SPACE);
    assert(deeds == 2 && deed_is[0] == DEED_ITEM && deed_is[2] == 2);
    allowed = false, key(SDL_SCANCODE_SPACE);
    assert(deeds == 2);
    picture("extras-full");
    /* What only the running game can do closes the page, if it can be done. */
    times(2, SDL_SCANCODE_TAB), key(SDL_SCANCODE_SPACE);
    assert(deeds == 2);
    picture("extras-busy");
    allowed = true, key(SDL_SCANCODE_SPACE);
    assert(deeds == 3 && deed_is[0] == DEED_GO && deed_is[1] == 1 && closes());
    /* What stays on */
    open_extras(9);
    key(SDL_SCANCODE_SPACE), key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RIGHT);
    assert(options.cheats == (HOLD_EVAS_LIVE | HOLD_POWER));
    key(SDL_SCANCODE_SPACE);
    assert(options.cheats == HOLD_EVAS_LIVE);
    /* A battle and a scene */
    times(2, SDL_SCANCODE_TAB), key(SDL_SCANCODE_UP), key(SDL_SCANCODE_UP), draw(80), key(SDL_SCANCODE_SPACE);
    assert(extras_show.kind == SHOW_BATTLE && extras_show.id == 6 && extras_show.who == 4 && extras_show.city == 100 && closes());
    open_extras(13);
    key(SDL_SCANCODE_DOWN), draw(80), key(SDL_SCANCODE_SPACE);
    assert(extras_show.kind == SHOW_OPENING && extras_show.id == 2 && extras_show.more == 7 && closes());
    /* What is going on: every view, a character with the keys, and the end of the list */
    static const char *const views[] = {"now", "needs", "feels", "felt", "memories"};
    for (settings_japanese = 0; settings_japanese < 2; settings_japanese++) {
        open_extras(2);
        for (unsigned i = 0; i < SDL_arraysize(views); i++) {
            times(3, SDL_SCANCODE_DOWN);
            snprintf(name, sizeof(name), "extras-info-%s%s", views[i], settings_japanese ? "-japanese" : "");
            picture(name);
            times(3, SDL_SCANCODE_UP), key(SDL_SCANCODE_RIGHT);
        }
        settings_close();
    }
    settings_japanese = 0;
    /* Another character goes on with the game. Another scenario asks first. */
    open_extras(6);
    draw(40), allowed = false, key(SDL_SCANCODE_SPACE);
    assert(extras_show.kind == SHOW_OPENING);
    allowed = true, key(SDL_SCANCODE_SPACE);
    assert(extras_show.kind == SHOW_SWITCH && extras_show.who == 2 && closes());
    open_extras(6);
    times(2, SDL_SCANCODE_DOWN), key(SDL_SCANCODE_LEFT);
    key(SDL_SCANCODE_DOWN), times(3, SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_DOWN), draw(2), key(SDL_SCANCODE_SPACE);
    assert(extras_show.kind == SHOW_SWITCH);
    picture("extras-sure");
    key(SDL_SCANCODE_SPACE);
    assert(extras_show.kind == SHOW_SCENARIO && extras_show.id == 27 && extras_show.who == 3 && closes());
    /* Angels */
    open_extras(8);
    key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RIGHT);
    key(SDL_SCANCODE_DOWN), key(SDL_SCANCODE_RIGHT), key(SDL_SCANCODE_DOWN), times(3, SDL_SCANCODE_RIGHT);
    assert(cheat_values[CHEAT_ANGEL] == 1 && cheat_values[CHEAT_NEXT_ANGEL] == 6 && cheat_values[CHEAT_ANGEL_HOURS] == 3);
    settings_close();
    options = options_default;
}

/* A block that is mostly empty, one that moves, and going back twice */
static void copies(void)
{
    enum { SIZE = 100000 };
    static unsigned char big[SIZE], want[SIZE];
    unsigned char *block = malloc(10);
    size_t room = 10, used = 10;
    big[5] = 1, big[SIZE - 1] = 2, memcpy(want, big, SIZE), memcpy(block, "012345678", 10);
    Keep *k = keep_new();
    KEEP(k, big), keep_block(k, (void **)&block, used, &room), KEEP(k, used);
    for (int i = 0; i < 2; i++) {
        memset(big, 7, SIZE), free(block), block = NULL, room = 0, used = 3;
        keep_back(k);
        KEEP(k, big), keep_block(k, (void **)&block, 0, &room), KEEP(k, used);
        assert(!memcmp(big, want, SIZE) && !memcmp(block, "012345678", 10) && room == 10 && used == 10);
    }
    keep_free(k), free(block);
}

int main(int argc, char **argv)
{
    assert(SDL_Init(SDL_INIT_VIDEO));
    surface = SDL_CreateSurface(1280, 960, SDL_PIXELFORMAT_XRGB8888);
    renderer = SDL_CreateSoftwareRenderer(surface);
    assert(renderer);
    desktop_input_init(true);                       /* with the keyboard, as no controller is looked for */
    ui_clock = 1000;
    assert(ui_has(UI_SERIF, "設定 Ä?") && ui_has(UI_MONO, "ＯＦＦ") && !ui_has(UI_SERIF, "鬱"));
    bar();
    pages();
    file();
    clicks();
    mod_page();
    discover_page();
    extras();
    copies();
    SDL_Quit();
    puts("Bar and settings tests passed");
    return 0;
}
