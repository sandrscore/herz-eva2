/* The desktop game: loads the player's files, then runs the original main(). */
#include "card.h"
#include "disc.h"
#include "english.h"
#include "gpu.h"
#include "gs.h"
#include "hd.h"
#include "input.h"
#include "light.h"
#include "movie.h"
#include "options.h"
#include "overlay.h"
#include "platform.h"
#include "pointer.h"
#include "prompts.h"
#include "render.h"
#include "sound.h"
#include "vu.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned int u32;
typedef unsigned long long u64;

/* From tools/desktop_game.py: the PS2's memory, the pointers in the data
 * tables, and the functions some of them name. */
extern unsigned char desktop_ram[];
typedef struct { u32 at, function; } Function;
extern const u32 image_pointers[];   /* made by tools/desktop_game.py */
extern const Function image_functions[];
extern CROSS int func_00100310(int argc, char **argv);

enum { IMAGE = 0x100000, DATA = 0x1D2780, DATA_END = 0x215784, FILE_OFFSET = 0x1000, RAM_END = 0x2000000 };

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *screen, *card_screen, *between_screen, *last_screen;   /* from the processor, from the graphics card, between two of those, shown last */
static bool test_card;
static int test_scale = 1, test_margin, test_between;
static float refresh;                       /* the screen's rate */
static bool show_log, hidden;
static int frames_left = -1, shot_every, shot_count, period, draw_from, draw_last;
static bool not_drawing;
static const char *shot_path, *keys, *then;
static char *english;                       /* the translation's folder, if it is used */
static char *options_file;                  /* NULL in tests: they use the defaults */
static u64 next_period, length = 1000000000ull * 1001 / 60000;
static bool in_step;                        /* the screen shows a whole number of refreshes each period */
static bool fast, fast_pressed;

static _Noreturn void quit(const char *problem)
{
    if (problem && !hidden)
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Evangelion 2", problem, window);
    if (problem)
        fprintf(stderr, "%s\n", problem);
    sound_close();
    desktop_input_close();
    gpu_close();
    SDL_Quit();
    exit(problem != NULL);
}

CROSS void desktop_log(const char *text)
{
    if (!show_log)
        return;
    char *utf8 = SDL_iconv_string("UTF-8", "SHIFT-JIS", text, strlen(text) + 1);
    fputs(utf8 ? utf8 : text, stdout);
    fflush(stdout);
    SDL_free(utf8);
}

CROSS void desktop_format_double(char *out, char kind, int precision, double value)
{
    char format[] = {'%', '.', '*', kind, 0};
    snprintf(out, 400, format, precision, value);
}

CROSS void desktop_missing(const char *name) { platform_fail(name, 0, "not part of the desktop build yet"); }

/* Words of the data tables that hold PS2 addresses become PC addresses. */
static void fix_pointers(const u32 *pointers, const Function *functions)
{
    u32 base = (u32)(uintptr_t)desktop_ram;
    for (; *pointers; pointers++) {
        u32 *word = (u32 *)(desktop_ram + *pointers);
        if (*word < DATA || *word >= RAM_END)
            quit("These are not the expected game files.");
        *word += base;
    }
    for (; functions->at; functions++)
        *(u32 *)(desktop_ram + functions->at) = functions->function;
}

/* Float constants of 0x7FFFFFFF: the largest number on the PS2, where searches for the
 * nearest thing start, but not a number on a PC. */
static const struct { const char *file; u32 at; } largest[] = {
    {"image", 0x200608},
    {"free", 0x1FAFB20}, {"free", 0x1FAFCF4}, {"free", 0x1FB0240}, {"free", 0x1FB03E8},
    {"battle", 0x1F66FCC}, {"battle", 0x1F70644}, {"battle", 0x1F71710},
    {"battle", 0x1F74630}, {"battle", 0x1F74634}, {"battle", 0x1F74994},
};

static void fix_largest(const char *file)
{
    for (unsigned i = 0; i < SDL_arraysize(largest); i++) {
        u32 *word = (u32 *)(desktop_ram + largest[i].at);
        if (strcmp(largest[i].file, file))
            continue;
        if (*word != 0x7FFFFFFF)
            quit("These are not the expected game files.");
        *word = 0x7F7FFFFF;
    }
}

/* Load the data tables. Returns what is wrong, if anything. */
static const char *load_image(const char *path)
{
    size_t size;
    unsigned char *file = path ? SDL_LoadFile(path, &size) : disc_executable(&size);
    if (!file)
        return "This is not Shin Seiki Evangelion 2: SLPS_252.99 is missing.";
    if (size < DATA_END - IMAGE + FILE_OFFSET || memcmp(file, "\177ELF", 4)) {
        SDL_free(file);
        return "SLPS_252.99 is not the expected game executable.";
    }
    memcpy(desktop_ram + IMAGE, file + FILE_OFFSET, DATA_END - IMAGE);
    SDL_free(file);
    const char *problem = english ? english_patch(english, desktop_ram) : NULL;
    if (problem)
        return problem;
    fix_pointers(image_pointers, image_functions);
    fix_largest("image");
    if (show_log)
        *(u32 *)(desktop_ram + 0x1D3910) |= 0x4000;    /* the debug switch for messages */
    return NULL;
}

static const char *open_game(const char *files, const char *exe)
{
    const char *problem = disc_open(files) ? load_image(exe) : "The game files could not be opened.";
    if (problem)
        disc_close();
    return problem;
}

/* The player's choice of game files or language, kept for the next start. */
static char *choice_file(const char *name)
{
    char *file = NULL, *dir = SDL_GetPrefPath("eva2-desktop", "settings");
    if (dir)
        SDL_asprintf(&file, "%s%s", dir, name);
    SDL_free(dir);
    return file;
}

static char *picked;                        /* NULL if cancelled, which some dialogs report as an empty name */
static SDL_AtomicInt pick_state;            /* 0 open, 1 done, 2 no dialog available */

static void SDLCALL on_pick(void *data, const char *const *list, int filter)
{
    (void)data, (void)filter;
    picked = list && *list && **list ? SDL_strdup(*list) : NULL;
    SDL_SetAtomicInt(&pick_state, list ? 1 : 2);        /* it may run on another thread */
}

static char *pick_game(const char *last)
{
    static const SDL_DialogFileFilter filters[] = {{"Disc image, or SLPS_252.99 in a folder", "iso;99"}, {"All files", "*"}};
    SDL_SetAtomicInt(&pick_state, 0);
    SDL_ShowOpenFileDialog(on_pick, NULL, window, filters, 2, last, false);
    while (!SDL_GetAtomicInt(&pick_state)) {
        SDL_Event event;
        while (SDL_PollEvent(&event))
            if (event.type == SDL_EVENT_QUIT)
                quit(NULL);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDebugText(renderer, 128, 236, "Choose the disc image of Shin Seiki Evangelion 2");
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
    if (SDL_GetAtomicInt(&pick_state) == 2)
        quit("No file dialog is available. Start the program with the disc image: eva2 GAME.iso");
    if (!picked)
        quit(NULL);
    return picked;
}

/* Open the game files chosen last time, or let the player choose. */
static void choose_game(const char *exe, bool again)
{
    char *file = choice_file("game.txt"), *path = file ? SDL_LoadFile(file, NULL) : NULL;
    if (path && !again && !open_game(path, exe)) {
        SDL_free(path), SDL_free(file);
        return;
    }
    for (;;) {
        char *next = pick_game(path);
        SDL_free(path);
        path = next;
        const char *problem = open_game(path, exe);
        if (!problem)
            break;
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Evangelion 2", problem, window);
    }
    if (!file || !SDL_SaveFile(file, path, strlen(path)))
        fprintf(stderr, "The choice could not be saved: %s\n", SDL_GetError());
    SDL_free(path), SDL_free(file);
}

/* The game is English if the translation is there, until the player asks for Japanese.
 * Tests are Japanese unless they ask. */
static void choose_language(const char *language)
{
    char *file = choice_file("language.txt"), *last = NULL, *folder = NULL;
    SDL_PathInfo info;
    if (frames_left < 0 && language && file)
        SDL_SaveFile(file, language, strlen(language));
    else if (frames_left < 0 && file)
        last = SDL_LoadFile(file, NULL);
    SDL_asprintf(&folder, "%senglish", SDL_GetBasePath());
    bool built = SDL_GetPathInfo(folder, &info);
    if (language ? !strcmp(language, "english") : built && frames_left < 0 && (!last || strcmp(last, "japanese"))) {
        english = folder;
        const char *problem = english_strings(english);
        if (problem)
            quit(problem);
        disc_replace(english);
    } else {
        SDL_free(folder);
    }
    SDL_free(last), SDL_free(file);
}

/* The HD pack beside the program, if there is one. Tests name theirs. */
static void choose_textures(void)
{
    char *file = NULL;
    if (frames_left < 0 && SDL_asprintf(&file, "%stextures.hd", SDL_GetBasePath()) > 0 && SDL_GetPathInfo(file, NULL))
        hd_open(file);
    SDL_free(file);
}

/* The variables of the compiled overlays start over at each load. Tables that are
 * in no C file come from the overlay's file, which the game has just loaded. */
#define OVERLAYS(X) X(title) X(free) X(battle) X(ending) X(mini)
#define DECLARE(o) extern char __start_##o##_data[], __stop_##o##_data[], __start_##o##_bss[], __stop_##o##_bss[]; \
    extern const u32 o##_pointers[]; extern const Function o##_functions[];
#define ENTRY(o) {#o, __start_##o##_data, __stop_##o##_data, __start_##o##_bss, __stop_##o##_bss, NULL, o##_pointers, o##_functions},
OVERLAYS(DECLARE)
static struct { const char *file; char *data, *data_end, *bss, *bss_end, *first; const u32 *pointers; const Function *functions; } overlays[] = {
    OVERLAYS(ENTRY)
};

CROSS int desktop_overlay_reset(const char *name)
{
    for (unsigned i = 0; i < SDL_arraysize(overlays); i++) {
        size_t size = overlays[i].data_end - overlays[i].data;
        if (!strstr(name, overlays[i].file))
            continue;
        if (!overlays[i].first)
            overlays[i].first = memcpy(malloc(size), overlays[i].data, size);
        memcpy(overlays[i].data, overlays[i].first, size);
        memset(overlays[i].bss, 0, overlays[i].bss_end - overlays[i].bss);
        fix_pointers(overlays[i].pointers, overlays[i].functions);
        fix_largest(overlays[i].file);
        return i + 1;
    }
    return 0;
}

/* The mode --then asks for, once. An ending is its kind + 10 * its variant. */
CROSS int desktop_test_mode(int *ending)
{
    int mode = !then ? 0 : !strncmp(then, "ending", 6) ? 4 : 5;
    if (mode == 4 && then[6] == ':')
        *ending = atoi(then + 7);
    then = NULL;
    return mode;
}

/* A window as high as before, but 16:9 or 4:3 */
static void shape_window(void)
{
    static int was;
    int width, height;
    SDL_Rect room;
    if (options.widescreen == was || SDL_GetWindowFlags(window) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED))
        return;
    was = options.widescreen;
    SDL_GetWindowSize(window, &width, &height);
    width = was ? height * 16 / 9 : height * 4 / 3;
    if (SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(window), &room) && width > room.w)
        width = room.w, height = was ? width * 9 / 16 : width * 3 / 4;
    SDL_SetWindowSize(window, width, height);
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
}

static void apply_options(void)
{
    const double rate = 60000 / 1001.0;
    int vsync = 0;
    length = 1000000000ull * 1001 / 60000, in_step = false;
    if (!renderer)
        return;
    shape_window();
    if (!SDL_SetWindowFullscreen(window, options.fullscreen))
        fprintf(stderr, "Fullscreen could not be changed: %s\n", SDL_GetError());
    SDL_SetRenderVSync(renderer, options.vsync);
    render_use_card(options.card && gpu_device());
    gs_hud_middle = options.hud_middle;
    gs_whole_stills = options.whole_stills;
    render_lighting = options.lighting;
    render_motion = options.motion;
    SDL_GetRenderVSync(renderer, &vsync);
    sound_volume(options.volume);
    /* A 60 Hz screen shows 1 picture in 1000 twice if the game keeps to 59.94. Follow the
     * screen instead when it is that close. */
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
    refresh = mode ? mode->refresh_rate : 0;
    int each = mode ? (int)(mode->refresh_rate / rate + 0.5) : 0;
    if (vsync && each && fabs(mode->refresh_rate / each - rate) < 0.3)
        length = (u64)(1e9 * each / mode->refresh_rate), in_step = true;
}

static void keep_options(void)
{
    if (options_file && !options_save(options_file))
        fprintf(stderr, "The settings could not be saved: %s\n", SDL_GetError());
}

/* How much the window shows across, when it shows 480 down: 640 is the PS2's 4:3. */
static int view_width(void)
{
    int width, height;
    if (!renderer || frames_left >= 0)
        return 640 + test_margin * 5 / 2;
    if (!options.widescreen || !render_on_card || !SDL_GetRenderOutputSize(renderer, &width, &height) || !height)
        return 640;
    return SDL_clamp(480 * width / height, 640, 640 + MARGIN_MAX * 5 / 2);
}

/* 512 of the PS2's pixels are 640 across. */
static int wanted_margin(void) { return ((view_width() - 640) * 2 + 4) / 5; }

/* Whole numbers keep the 2D pictures even. To match the screen, take the first one that is
 * not smaller. */
static int wanted_scale(void)
{
    int width, height;
    if (!renderer || frames_left >= 0)
        return test_scale;
    if (options.resolution || !SDL_GetRenderOutputSize(renderer, &width, &height))
        return SDL_max(options.resolution, 1);
    height = SDL_min(height, width * 480 / view_width());
    return SDL_clamp(SDL_max((height + PICTURE_HEIGHT - 1) / PICTURE_HEIGHT, (height * 4 / 3 + PICTURE_WIDTH - 1) / PICTURE_WIDTH), 1, SCALE_MAX);
}

static SDL_Texture *wrap_picture(SDL_GPUTexture *picture)
{
    int width, height;
    SDL_PropertiesID p = SDL_CreateProperties();
    SDL_SetPointerProperty(p, SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_POINTER, picture ? picture : gpu_picture(&width, &height));
    gpu_picture(&width, &height);
    SDL_SetNumberProperty(p, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_RGBA32);
    SDL_SetNumberProperty(p, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, width);
    SDL_SetNumberProperty(p, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, height);
    SDL_Texture *t = SDL_CreateTextureWithProperties(renderer, p);
    SDL_DestroyProperties(p);
    if (!t)
        quit(SDL_GetError());
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_NONE);
    return t;
}

/* Where the picture is in the window, bars not included, in its pixels */
static SDL_FRect picture_area(void)
{
    SDL_FRect area = {0};
    SDL_GetRenderLogicalPresentationRect(renderer, &area);
    return area;
}

/* The same in the window's own units, which its mouse events use */
static SDL_FRect window_area(void)
{
    SDL_FRect area = {0};
    int width, height;
    if (!renderer || !SDL_GetWindowSize(window, &width, &height))
        return area;
    const float view = view_width(), scale = SDL_min(width / view, height / 480.0f);
    return (SDL_FRect){(width - view * scale) / 2, (height - 480 * scale) / 2, view * scale, 480 * scale};
}

/* The pointer and its marks, as sharp as the window. Call it last. */
static void draw_pointer(void)
{
    SDL_FRect area = picture_area();
    float width, height = 0;
    if (last_screen)
        SDL_GetTextureSize(last_screen, &width, &height);
    SDL_SetRenderLogicalPresentation(renderer, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
    pointer_draw(renderer, area, view_width(), render_on_card && hd_on(), height <= PICTURE_HEIGHT);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
}

/* The last picture, in the middle */
static void draw_screen(void)
{
    float width, height;
    const float view = view_width();
    if (!SDL_SetRenderLogicalPresentation(renderer, view, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX))
        quit(SDL_GetError());
    SDL_RenderClear(renderer);
    if (!last_screen)
        return;
    SDL_GetTextureSize(last_screen, &width, &height);
    width = last_screen != screen ? width / height * PICTURE_HEIGHT * 640 / PICTURE_WIDTH : 640;
    SDL_SetTextureScaleMode(last_screen, options.sharp ? SDL_SCALEMODE_PIXELART : SDL_SCALEMODE_LINEAR);
    SDL_RenderTexture(renderer, last_screen, NULL, &(SDL_FRect){(view - width) / 2, 0, width, 480});
}

/* The last picture with what goes over it */
static void present(void)
{
    draw_screen();
    if (fast) {
        SDL_SetRenderDrawColor(renderer, 255, 144, 0, 255);
        SDL_SetRenderScale(renderer, 2, 2);
        SDL_RenderDebugTextFormat(renderer, view_width() / 2 - 28, 12, ">>%d", options.fast_speed);
        SDL_SetRenderScale(renderer, 1, 1);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    }
    draw_pointer();
    SDL_RenderPresent(renderer);
}

/* `between`: the pictures up to the next step follow, so the finished one need not be shown now. */
static void show(bool *between)
{
    int width, height;
    if (not_drawing)
        return;
    const u32 *pixels = movie_picture(&width, &height);
    if (!pixels)
        pixels = render_picture(&width, &height);
    bool on_card = !pixels && render_on_card;
    if (on_card && shot_every && period % shot_every == 0 && period >= draw_from) {
        static u32 copy[(PICTURE_WIDTH + 2 * MARGIN_MAX) * PICTURE_HEIGHT * SCALE_MAX * SCALE_MAX];
        gpu_picture(&width, &height);
        for (int i = 0; i < test_between; i++) {
            char name[512];
            if (!gpu_read(gpu_between((float)i / test_between), copy))
                break;
            SDL_Surface *s = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_XBGR8888, copy, width * 4);
            SDL_snprintf(name, sizeof(name), "%s%04d-%d.bmp", shot_path, shot_count, i);
            SDL_SaveBMP(s, name);
            SDL_DestroySurface(s);
        }
        if (gpu_read(NULL, copy))
            pixels = copy;
    }
    /* The next picture is drawn at the new size. This one is shown enlarged. */
    if (on_card && gpu_size(wanted_scale(), wanted_margin())) {
        SDL_DestroyTexture(card_screen), card_screen = NULL;
        SDL_DestroyTexture(between_screen), between_screen = NULL;
    }
    if (!pixels && !on_card)
        return;
    if (pixels && shot_every && period % shot_every == 0 && period >= draw_from) {
        char name[512];
        SDL_Surface *s = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_XBGR8888, (void *)pixels, width * 4);
        SDL_Renderer *r = keys ? SDL_CreateSoftwareRenderer(s) : NULL;
        if (r) {
            pointer_draw(r, (SDL_FRect){0, 0, width, height}, view_width(), render_on_card && hd_on(), height <= PICTURE_HEIGHT);
            SDL_FlushRenderer(r);
            SDL_DestroyRenderer(r);
        }
        SDL_snprintf(name, sizeof(name), "%s%04d.bmp", shot_path, shot_count++);
        SDL_SaveBMP(s, name);
        SDL_DestroySurface(s);
    }
    if (!renderer)
        return;
    if (on_card) {
        if (!card_screen)
            card_screen = wrap_picture(NULL);
        last_screen = card_screen;
    } else if (!screen) {
        screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XBGR8888, SDL_TEXTUREACCESS_STREAMING, width, height);
        SDL_SetTextureBlendMode(screen, SDL_BLENDMODE_NONE);
    }
    if (!on_card)
        SDL_UpdateTexture(screen, NULL, pixels, width * 4), last_screen = screen;
    gpu_put_off = on_card && options.motion && !fast && refresh > 62 && !(shot_every && shot_path);
    *between = gpu_put_off && gpu_moves();
    if (!*between) {
        if (on_card)
            gpu_finish();
        present();
    }
}

/* A place in the window becomes one in the PS2's pixels. */
static void mouse_event(const SDL_Event *e)
{
    float x, y;
    if (e->type == SDL_EVENT_MOUSE_MOTION)
        x = e->motion.x, y = e->motion.y;
    else if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        x = e->button.x, y = e->button.y;
    else if (e->type == SDL_EVENT_WINDOW_MOUSE_LEAVE)
        return pointer_leave();
    else
        return;
    SDL_FRect area = window_area();
    if (area.w > 0 && area.h > 0)
        desktop_input_mouse(256 + ((x - area.x) / area.w - 0.5f) * view_width() * 0.8f, (y - area.y) / area.h * PICTURE_HEIGHT);
}

/* F10 shows the original textures or the pack's. Without a pack it is a key like any other. */
static bool hd_key(const SDL_Event *e)
{
    return e->type == SDL_EVENT_KEY_DOWN && e->key.scancode == SDL_SCANCODE_F10 && !e->key.repeat && hd_switch();
}

/* F9 changes the lighting, as on the Picture page. Where it cannot be enhanced it is a key like any other. */
static bool lighting_key(const SDL_Event *e)
{
    if (e->type != SDL_EVENT_KEY_DOWN || e->key.scancode != SDL_SCANCODE_F9 || e->key.repeat || !render_on_card || !light_works)
        return false;
    options.lighting = (options.lighting + 1) % LIGHTING_COUNT;
    render_lighting = options.lighting;
    keep_options();
    return true;
}

/* --keys: "120:start 200:walkup-60" presses a controller's button in that display period, or holds
 * it. "Space" or "Left_Shift", with a capital, is a key. "click@300,200" clicks there, in the PS2's
 * pixels; "back@" is the right button, "move@" moves the pointer and "wheel@0,1" turns the wheel. */
static void scripted_keys(void)
{
    static const struct { const char *name; unsigned press; } names[] = {
        {"start", 1 << PRESS_START}, {"circle", 1 << PRESS_CIRCLE}, {"cross", 1 << PRESS_CROSS},
        {"up", 1 << PRESS_UP}, {"down", 1 << PRESS_DOWN}, {"left", 1 << PRESS_LEFT}, {"right", 1 << PRESS_RIGHT},
        {"triangle", 1 << PRESS_TRIANGLE}, {"square", 1 << PRESS_SQUARE},
        {"walkup", 0x10000 << DO_UP}, {"walkdown", 0x10000 << DO_DOWN}, {"walkleft", 0x10000 << DO_LEFT}, {"walkright", 0x10000 << DO_RIGHT},
    };
    for (const char *p = keys; p && *p; p = strchr(p, ' ') ? strchr(p, ' ') + 1 : "") {
        char name[24];
        int at, hold = 3, x = 0, y = 0;
        if (sscanf(p, "%d:%23[A-Za-z0-9_]-%d", &at, name, &hold) < 2)
            quit("--keys was not understood");
        const char *place = strchr(p, '@'), *end = strchr(p, ' ');
        bool mouse = place && (!end || place < end) && sscanf(place, "@%d,%d-%d", &x, &y, &hold) >= 2, known = false;
        if (at != period && at + hold != period)
            continue;
        bool down = at == period;
        SDL_Event e = {0};
        if (mouse && down)
            strcmp(name, "wheel") ? desktop_input_mouse(x + 9, y), desktop_input_mouse(x, y) : (void)0;
        if (mouse && !strcmp(name, "wheel"))
            e.wheel = (SDL_MouseWheelEvent){.type = down ? SDL_EVENT_MOUSE_WHEEL : 0, .y = -y};
        else if (mouse && strcmp(name, "move"))
            e.button = (SDL_MouseButtonEvent){.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP,
                                              .button = strcmp(name, "back") ? SDL_BUTTON_LEFT : SDL_BUTTON_RIGHT};
        for (unsigned i = 0; !mouse && i < SDL_arraysize(names); i++)
            if (!strcmp(names[i].name, name))
                desktop_input_script(names[i].press, down), known = true;
        if (!mouse && !known) {
            for (char *c = name; *c; c++)
                if (*c == '_')
                    *c = ' ';
            e.key = (SDL_KeyboardEvent){.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP,
                                        .scancode = strcmp(name, "hd") ? SDL_GetScancodeFromName(name) : SDL_SCANCODE_F10};
            if (e.key.scancode == SDL_SCANCODE_UNKNOWN)
                quit("--keys was not understood");
        }
        if (e.type && !hd_key(&e) && !lighting_key(&e))
            desktop_input_event(&e);
    }
}

/* F8 switches frame interpolation, as on the Picture page. */
static bool motion_key(const SDL_Event *e)
{
    if (e->type != SDL_EVENT_KEY_DOWN || e->key.scancode != SDL_SCANCODE_F8 || e->key.repeat || !render_on_card)
        return false;
    options.motion = render_motion = !options.motion;
    keep_options();
    return true;
}

/* How far left and right of the PS2's picture things are seen */
CROSS int desktop_margin(void) { return render_on_card ? gpu_margin() : 0; }

static bool fullscreen_key(const SDL_Event *e)
{
    if (e->type != SDL_EVENT_KEY_DOWN || e->key.repeat ||
        (e->key.scancode != SDL_SCANCODE_F11 && !(e->key.scancode == SDL_SCANCODE_RETURN && e->key.mod & SDL_KMOD_ALT)))
        return false;
    options.fullscreen = !options.fullscreen;
    apply_options();
    keep_options();
    return true;
}

/* The settings menu. The game and its sound wait. */
static void menu(void)
{
    if (!renderer)
        quit(NULL);
    sound_pause(true);
    desktop_input_pause();
    overlay_open();
    for (OverlayState state = OVERLAY_OPEN; state == OVERLAY_OPEN; SDL_Delay(8)) {
        SDL_Event e;
        while (state == OVERLAY_OPEN && SDL_PollEvent(&e)) {
            Options before = options;
            if (e.type == SDL_EVENT_QUIT)
                state = OVERLAY_QUIT;
            if (e.type != SDL_EVENT_KEY_DOWN && e.type != SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.type != SDL_EVENT_MOUSE_BUTTON_DOWN &&
                e.type != SDL_EVENT_MOUSE_WHEEL)
                desktop_input_event(&e);        /* keys let go meanwhile, controllers */
            mouse_event(&e);
            SDL_FRect area = window_area();     /* the menu is as wide as the picture and 480 high */
            float *x = e.type == SDL_EVENT_MOUSE_MOTION ? &e.motion.x : &e.button.x;
            if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
                x[0] = (x[0] - area.x) * view_width() / area.w, x[1] = (x[1] - area.y) * 480 / area.h;
            if (!fullscreen_key(&e) && state == OVERLAY_OPEN)
                state = overlay_event(&e);
            if (memcmp(&before, &options, sizeof(options)))
                apply_options();
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        draw_screen();
        overlay_draw(renderer);
        float x, y;
        if (overlay_pointer(&x, &y)) {
            SDL_FRect area = picture_area();
            SDL_SetRenderLogicalPresentation(renderer, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
            pointer_draw_plain(renderer, area, view_width(), x, y);
        }
        SDL_RenderPresent(renderer);
        if (state != OVERLAY_OPEN)
            keep_options();
        if (state == OVERLAY_QUIT)
            quit(NULL);
    }
    desktop_input_resume();
    sound_pause(false);
    next_period = SDL_GetTicksNS();
}

/* Both sticks clicked. The game never uses the left one. */
static bool menu_buttons(const SDL_Event *e)
{
    SDL_Gamepad *pad = e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN ? SDL_GetGamepadFromID(e->gbutton.which) : NULL;
    return pad && ((e->gbutton.button == SDL_GAMEPAD_BUTTON_LEFT_STICK && SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_STICK)) ||
                   (e->gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_STICK && SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_LEFT_STICK)));
}

static void fast_forward(void)
{
    bool pressed = desktop_input_fast(), was = fast;
    if (!options.fast_toggle)
        fast = pressed;
    else if (pressed && !fast_pressed)
        fast = !fast;
    fast_pressed = pressed;
    if (fast != was)
        sound_fast(fast), next_period = SDL_GetTicksNS();
}

static void read_events(void)
{
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT)
            quit(NULL);
        if (e.type == SDL_EVENT_WINDOW_DISPLAY_CHANGED)
            apply_options();
        if (fullscreen_key(&e) || hd_key(&e) || lighting_key(&e) || motion_key(&e))
            continue;
        if ((e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE) || menu_buttons(&e))
            menu();
        else if (!keys)
            mouse_event(&e), desktop_input_event(&e);
    }
}

/* The pictures from the last step of the game to this one, until next_period: as many as the screen can show and the card
 * can draw, each for the moment it is shown. The game's time stays the clock's. The screen's own rhythm is only evened out here. */
static void show_between(void)
{
    static u64 at;                          /* when the next picture is due */
    const u64 each = 1e9 / refresh, until = next_period;
    u64 now = SDL_GetTicksNS();
    if (at + each < now || at > now + 2 * each)
        at = now;
    do {
        bool skip = gpu_behind();           /* leave one out, or the game would have to wait */
        if (!skip) {
            double part = ((double)at - (until - length)) / length;
            SDL_GPUTexture *t = gpu_between(SDL_clamp(part, 0, 1));
            if (t && !between_screen)
                between_screen = wrap_picture(t);
            last_screen = t ? between_screen : card_screen;
            present();
        }
        at += each;
        read_events();
        now = SDL_GetTicksNS();
        if (skip && at > now)
            SDL_DelayPrecise(at - now);
        else if (at > now + each)           /* the screen does not hold us back */
            SDL_DelayPrecise(at - each - now);
        else
            at += ((Sint64)now - (Sint64)at) / 8;
    } while (at < until && next_period == until && options.motion && render_on_card && gpu_moves());
}

/* The end of a display period: show the picture, read the PC's events and wait. */
CROSS int desktop_vblank_wait(void)
{
    static u64 shown_at;
    int passed = 1;
    bool between = false;

    if (!fast || SDL_GetTicksNS() - shown_at > 20000000) {      /* seldom enough not to wait for the screen */
        show(&between);
        if (between)
            show_between();
        shown_at = SDL_GetTicksNS();
    }
    if (frames_left >= 0 && frames_left-- == 0)
        quit(NULL);
    read_events();
    period++;
    not_drawing = period < draw_from || (draw_last && period % shot_every && period % shot_every <= shot_every - draw_last);
    render_skip(not_drawing);
    scripted_keys();
    *(volatile u64 *)0x12001000 ^= 1 << 13;     /* GS CSR: the field shown */
    if (frames_left >= 0) {
        sound_run(1);
        return 1;
    }
    fast_forward();
    u64 now = SDL_GetTicksNS();
    if (fast) {     /* never more than one period at once: the game takes the same steps as ever */
        sound_run(1);
        if (now < next_period)
            SDL_DelayPrecise(next_period - now);
        else
            next_period = now;
        next_period += length / options.fast_speed;
        return 1;
    }
    if (in_step && now + length / 16 >= next_period && now < next_period + length / 2)
        next_period = now;                      /* the screen has already done the waiting */
    else if (now < next_period)
        SDL_DelayPrecise(next_period - now);
    else if (now - next_period > 8 * length)    /* paused, or far too slow */
        next_period = now;
    else
        passed += (now - next_period) / length;
    next_period += passed * length;
    return passed;
}

static void usage(void)
{
    fputs("Usage: eva2 [options] [GAME_FILES]\n"
          "GAME_FILES is a disc image, or a folder with the disc's files. Without it the\n"
          "program uses the ones chosen last time, or asks.\n"
          "  --choose       ask for the game files again\n"
          "  --exe FILE     SLPS_252.99, if it is not with the game files\n"
          "  --language L   english or japanese, also for the next starts\n"
          "  --saves DIR    memory card folder\n"
          "  --hd FILE      HD texture pack for the graphics card (F10: on and off). Without it the\n"
          "                 program uses textures.hd from its own folder, if it is there\n"
          "  --log          print the game's messages\n"
          "Testing:\n"
          "  --frames N     stop after N display periods, without waiting, on a fixed date\n"
          "  --shots N PRE  save every Nth picture as PRE0000.bmp and so on\n"
          "  --draw-from N  do not draw before display period N, to get there sooner\n"
          "  --draw-last N  draw only N periods before each saved picture\n"
          "  --keys LIST    press or hold buttons, keys or the mouse: \"120:start 200:walkup-60\n"
          "                 300:Space 400:click@256,300 500:back@0,0-60 600:move@99,99 700:wheel@0,1\"\n"
          "  --then MODE    after the title screen, go to minigame or ending:N\n"
          "  --wav FILE     record the sound\n"
          "  --vu-blocks F  add the vertex programs that are not compiled to F, for tools/vu_blocks.py\n"
          "  --card         draw on the graphics card, with --frames\n"
          "  --lighting     enhanced lighting with --card\n"
          "  --advanced     advanced lighting with --card\n"
          "  --between N    also save N pictures between each saved one and the one before, as PRE0000-0.bmp\n"
          "  --scale N      and N times as large\n"
          "  --margin N     and N PS2 pixels wider on both sides\n"
          "  --hud-middle   and the HUD in the 4:3 middle\n"
          "  --cross-confirms  with Cross as the confirm button\n"
          "  --prompts N    buttons shown: 1 PlayStation, 2 Xbox, 3 Steam, 4 Switch, 5 keyboard\n"
          "  --whole-stills and story backgrounds not cut\n"
          "  --hidden       no window\n", stderr);
    exit(2);
}

int main(int argc, char **argv)
{
    const char *files = NULL, *exe = NULL, *saves = NULL, *wav = NULL, *language = NULL, *problem;
    bool again = false;
    platform_map_hardware();                    /* before anything else can take the place */
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        int left = argc - i - 1;
        if (!strcmp(a, "--log")) show_log = true;
        else if (!strcmp(a, "--hidden")) hidden = true;
        else if (!strcmp(a, "--choose")) again = true;
        else if (!strcmp(a, "--card")) test_card = true;
        else if (!strcmp(a, "--hud-middle")) options.hud_middle = gs_hud_middle = true;
        else if (!strcmp(a, "--whole-stills")) options.whole_stills = gs_whole_stills = true;
        else if (!strcmp(a, "--lighting")) options.lighting = render_lighting = LIGHTING_ENHANCED;
        else if (!strcmp(a, "--advanced")) options.lighting = render_lighting = LIGHTING_ADVANCED;
        else if (!strcmp(a, "--cross-confirms")) options.cross_confirms = true;
        else if (!strcmp(a, "--prompts") && left) options.prompts = (unsigned)atoi(argv[++i]) % PROMPTS_COUNT;
        else if (!strcmp(a, "--margin") && left) i++, test_margin = SDL_clamp(atoi(argv[i]), 0, MARGIN_MAX);
        else if (!strcmp(a, "--between") && left) i++, test_between = SDL_clamp(atoi(argv[i]), 0, 10), render_motion = true;
        else if (!strcmp(a, "--scale") && left) i++, test_scale = SDL_clamp(atoi(argv[i]), 1, SCALE_MAX);
        else if (!strcmp(a, "--vu-blocks") && left) vu_record = argv[++i];
        else if (!strcmp(a, "--hd") && left) hd_open(argv[++i]);
        else if (!strcmp(a, "--exe") && left) exe = argv[++i];
        else if (!strcmp(a, "--language") && left && (!strcmp(argv[i + 1], "english") || !strcmp(argv[i + 1], "japanese"))) language = argv[++i];
        else if (!strcmp(a, "--saves") && left) saves = argv[++i];
        else if (!strcmp(a, "--frames") && left) frames_left = atoi(argv[++i]), disc_fixed_clock = true;
        else if (!strcmp(a, "--wav") && left) wav = argv[++i];
        else if (!strcmp(a, "--draw-from") && left) draw_from = atoi(argv[++i]), not_drawing = true, render_skip(true);
        else if (!strcmp(a, "--keys") && left) keys = argv[++i];
        else if (!strcmp(a, "--then") && left && (!strcmp(argv[i + 1], "minigame") || !strncmp(argv[i + 1], "ending", 6))) then = argv[++i];
        else if (!strcmp(a, "--draw-last") && left) draw_last = atoi(argv[++i]);
        else if (!strcmp(a, "--shots") && left > 1) shot_every = atoi(argv[++i]), shot_path = argv[++i];
        else if (*a != '-' && !files) files = a;
        else usage();
    }
    if (!files && hidden)
        usage();
    if (hidden && test_card)            /* SDL's graphics card support wants a video driver */
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    if (!SDL_Init(hidden ? SDL_INIT_EVENTS | (test_card ? SDL_INIT_VIDEO : 0) : SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO))
        quit(SDL_GetError());
    if ((frames_left < 0 || test_card) && !gpu_init())
        fprintf(stderr, "The graphics card can't be used: %s\n", SDL_GetError());
    if (!hidden) {
        window = SDL_CreateWindow("Evangelion 2", 1280, 960, SDL_WINDOW_RESIZABLE);
        renderer = !window ? NULL : gpu_device() ? SDL_CreateGPURenderer(gpu_device(), window) : SDL_CreateRenderer(window, NULL);
        if (!renderer)
            quit(SDL_GetError());
    }
    sound_init(!hidden && frames_left < 0, wav);
    choose_language(language);
    choose_textures();              /* --hd came first */
    if (!files)
        choose_game(exe, again);
    else if ((problem = open_game(files, exe)))
        quit(problem);
    char *folder = saves ? SDL_strdup(saves) : SDL_GetPrefPath("eva2-desktop", "saves");
    if ((problem = folder ? card_open(folder) : "The save folder could not be opened."))
        quit(problem);
    SDL_free(folder);
    if (frames_left < 0) {
        options_load(options_file = choice_file("options.txt"));
        apply_options();
    } else {
        render_use_card(test_card && gpu_device());
    }
    render_init();
    desktop_input_init(true);
    if (renderer)
        SDL_HideCursor();                       /* pointer.c draws one */
    next_period = SDL_GetTicksNS();

    static char name[] = "eva2";
    static u32 arguments[2];                    /* the game's 4-byte pointers */
    arguments[0] = (u32)(uintptr_t)name;
    func_00100310(1, (char **)arguments);
    quit(NULL);
}
