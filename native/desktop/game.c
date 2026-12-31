/* The desktop game: loads the player's files, then runs the original main(). */
#include "achievements.h"
#include "archive.h"
#include "card.h"
#include "disc.h"
#include "discover.h"
#include "fast.h"
#include "gpu.h"
#include "gs.h"
#include "hd.h"
#include "input.h"
#include "keep.h"
#include "light.h"
#include "mods.h"
#include "movie.h"
#include "options.h"
#include "overlay.h"
#include "patches.h"
#include "menu_entry.h"
#include "places.h"
#include "platform.h"
#include "presence.h"
#include "pointer.h"
#include "prompts.h"
#include "render.h"
#include "settings.h"
#include "sound.h"
#include "ui.h"
#include "update.h"
#include "vu.h"
#include "command.h"
#include "desktop_start.h"
#include "extras.h"
#include "icon/icon.inc"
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
static bool test_card, no_mods;
static int test_scale = 1, test_margin, test_between;
static float refresh;                       /* the screen's rate */
static bool show_log, hidden;
static int frames_left = -1, shot_every, shot_count, period, draw_from, draw_last;
static bool not_drawing;
static const char *shot_path, *keys, *then;
static ModList running;                     /* the mods the game uses, textures not included */
static bool misfit;                         /* one of them turned out not to fit */
static HdPack *given_pack;                  /* --hd */
static char *game_files, *game_exe;         /* what open_game had */
static char *options_file, *mods_file;      /* NULL in tests: they use the defaults */
static u64 next_period, length = 1000000000ull * 1001 / 60000;
static bool in_step;                        /* the screen shows a whole number of refreshes each period */
static bool fast, fast_pressed;
static const char *update_server, *mods_server;     /* for tests of the updater and of the mods to get */
static bool leaving, restarting;            /* to the desktop, or to the new version */
static char **arguments;
static float dark;                          /* 1: nothing is seen */
/* A game that waits while the player looks at the load screen of another one */
static struct { Keep *keep; PlatformRun *run; GpuKept *picture; ModList mods; } held;
static unsigned char held_save[SAVED_SIZE];     /* what a save of it would hold, for the Extras page */
static Keep *first;                         /* the game before its start */

static void show_failure(const char *text) { SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "HERZ", text, NULL); }

static _Noreturn void quit(const char *problem)
{
    if (problem && !hidden)
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "HERZ", problem, window);
    if (problem)
        fprintf(stderr, "%s\n", problem);
    const bool got = discover_finish(), updated = update_finish(restarting), told = presence_finish(), ended = got && updated && told;
    sound_close();
    desktop_input_close();
    gpu_close();
    if (!ended)
        _Exit(problem != NULL);
    SDL_Quit();
    if (restarting && !problem)
        update_restart(arguments);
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
    for (int i = running.count - 1; i >= 0; i--)        /* the first of the list has the last word */
        if (!patches_data(running.mod[i], desktop_ram + IMAGE, file + FILE_OFFSET, IMAGE, DATA_END - IMAGE))
            running.mod[i]->problem = MOD_MISFIT, misfit = true;
    SDL_free(file);
    fix_pointers(image_pointers, image_functions);
    fix_largest("image");
    if (show_log)
        *(u32 *)(desktop_ram + 0x1D3910) |= 0x4000;    /* the debug switch for messages */
    return NULL;
}

static const char *open_game(const char *files, const char *exe)
{
    const char *problem = disc_open(files) ? load_image(exe) : "The game files could not be opened.";
    if (problem) {
        disc_close();
    } else if (files != game_files) {
        SDL_free(game_files), SDL_free(game_exe);
        game_files = SDL_strdup(files), game_exe = exe ? SDL_strdup(exe) : NULL;
    }
    return problem;
}

/* The player's choice of game files or language, kept for the next start. */
static char *choice_file(const char *name)
{
    char *file = NULL, *dir = place_of("settings");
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
        quit("No file dialog is available. Start the program with the disc image: herz GAME.iso");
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
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "HERZ", problem, window);
    }
    if (!file || !SDL_SaveFile(file, path, strlen(path)))
        fprintf(stderr, "The choice could not be saved: %s\n", SDL_GetError());
    SDL_free(path), SDL_free(file);
}

/* The menus are English until the player asks for Japanese, and the game is if there is a translation. Tests are Japanese unless
 * they ask. */
static void choose_language(const char *language)
{
    char *file = choice_file("language.txt"), *last = NULL;
    if (frames_left < 0 && language && file)
        SDL_SaveFile(file, language, strlen(language));
    else if (frames_left < 0 && file)
        last = SDL_LoadFile(file, NULL);
    settings_japanese = language || frames_left >= 0 ? !language || strcmp(language, "english") : last && !strcmp(last, "japanese");
    SDL_free(last), SDL_free(file);
}

/* The mods in the folder "mods" beside the program and in the player's own. Tests name theirs, but get the translations
 * if they ask for English. */
static void find_mods(void)
{
    char *own = frames_left < 0 ? place_of("mods") : NULL, *beside = NULL;
    settings_mods_folder = own;
    discover_start(mods_server, own);
    if (SDL_asprintf(&beside, "%smods", SDL_GetBasePath()) > 0 && !no_mods && (frames_left < 0 || !settings_japanese) && !places_portable())
        mods_look_in(beside);
    SDL_free(beside);
    if (frames_left < 0 && !no_mods) {
        if (own)
            mods_look_in(own);
        mods_load(mods_file = choice_file("mods.txt"));
    }
    Mod *named[MODS_MOST];
    const int count = mods_count;
    memcpy(named, mods, sizeof(named));
    mods_scan();
    for (int i = 0; frames_left >= 0 && i < mods_count; i++) {
        bool stays = mods[i]->translation;
        for (int k = 0; k < count; k++)
            stays |= mods[i] == named[k];
        mods[i]->on = stays;
    }
}

static void choose_textures(void)
{
    HdPack *list[HD_PACKS];
    int n = 0;
    if (given_pack)
        list[n++] = given_pack;
    for (int i = 0; i < mods_count && n < HD_PACKS; i++) {
        const ModFile *file = mods[i]->on && !mods[i]->problem ? mod_file(mods[i], "textures.hd") : NULL;
        if (!file)
            continue;
        if (!mods[i]->textures)
            mods[i]->textures = hd_open(mod_open(mods[i], file), mods[i]->path);
        if (mods[i]->textures)
            list[n++] = mods[i]->textures;
        else
            mods[i]->problem = MOD_DAMAGED;
    }
    hd_packs(list, n);
    settings_pack = n;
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

static ModList wanted_mods(void) { return mods_for_game(!settings_japanese); }

/* The game's texts and files with these mods. One that does not fit is left out. */
static void set_mods(const ModList *list)
{
    running.count = 0, misfit = false;
    patches_leave();
    for (int i = 0; i < list->count; i++) {
        if (!list->mod[i]->problem && !patches_texts(list->mod[i]))
            list->mod[i]->problem = MOD_DAMAGED;
        if (!list->mod[i]->problem)
            running.mod[running.count++] = list->mod[i];
    }
    disc_replace(&running);
}

/* The game with other mods, as it is before it has run */
static void use_mods(const ModList *list)
{
    ModList now = *list;
    do {
        disc_close();
        set_mods(&now);
        const char *problem = open_game(game_files, game_exe);
        if (problem)
            quit(problem);
        now = running;
    } while (misfit);
    for (unsigned i = 0; i < SDL_arraysize(overlays); i++)      /* with the new texts */
        if (overlays[i].first)
            memcpy(overlays[i].first, overlays[i].data, overlays[i].data_end - overlays[i].data);
}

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
    sound_parts(options.voices, options.sounds, options.music);
    hd_use(options.hd);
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

/* The same for what covers the picture. view_width() has no fractions, so the picture may end a little before the window does. The
 * game's is drawn slightly wider and fills that, and so must this. */
static SDL_FRect front_area(SDL_FRect area)
{
    int width, height;
    const float unit = area.h / 480;
    if (!SDL_GetRenderOutputSize(renderer, &width, &height))
        return area;
    if (area.x < unit)
        area.x = 0, area.w = width;
    if (area.y < unit)
        area.y = 0, area.h = height;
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

static SDL_Surface *card_picture(const char *file, const char *member)
{
    size_t size;
    void *data = disc_file(file, &size);
    SDL_Surface *s = data ? desktop_picture(data, size, member) : NULL;
    if (!s)
        SDL_Log("No picture in %s", file);
    SDL_free(data);
    return s;
}

/* The pointer and its marks, the bar and the settings, as sharp as the window or in the PS2's own pixels like the picture */
static void draw_front(SDL_Renderer *r, SDL_FRect area, bool low)
{
    const float view = view_width();
    float x, y;
    if (!settings_are_open())
        pointer_draw(r, area, view, render_on_card && hd_on(), low);
    ui_begin(r, r == renderer ? front_area(area) : area, view, low || !hd_on());      /* like the game's own menus */
    fast_draw(view, fast ? options.fast_speed : 0);
    if (settings_are_open())
        settings_draw(view);
    overlay_draw(view);
    if (dark <= 0 && !settings_are_open())
        achievements_draw(view);
    if (dark > 0 && !settings_are_open())
        ui_fill((SDL_FPoint[]){{0, 0}, {view, 0}, {view, 480}, {0, 480}}, 4, (SDL_FColor){.a = dark});
    ui_end();
    if ((settings_are_open() || overlay_is_open()) && command_mouse(&x, &y))
        pointer_draw_plain(r, area, view, x, y);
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
    if (!renderer)
        return;
    draw_screen();
    float width, height = 0;
    SDL_FRect area = picture_area();
    if (last_screen)
        SDL_GetTextureSize(last_screen, &width, &height);
    SDL_SetRenderLogicalPresentation(renderer, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
    draw_front(renderer, area, height <= PICTURE_HEIGHT);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderPresent(renderer);
}

/* `between`: the pictures up to the next step follow, so the finished one need not be shown now. */
static void show(bool *between)
{
    int width, height;
    if (not_drawing)
        return;
    const u32 *pixels = movie_picture(&width, &height);
    if (!pixels) {
        pixels = render_picture(&width, &height);
        if (pixels && render_left_out())
            return;
    }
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
            draw_front(r, (SDL_FRect){0, 0, width, height}, height <= PICTURE_HEIGHT);
            ui_close();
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
        if (on_card && gpu_left_out())
            return;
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

static bool switch_hd(void)
{
    if (!hd_switch())
        return false;
    options.hd = hd_on();
    keep_options();
    return true;
}

/* F10 shows the original textures or the pack's. Without a pack it is a key like any other. */
static bool hd_key(const SDL_Event *e)
{
    return e->type == SDL_EVENT_KEY_DOWN && e->key.scancode == SDL_SCANCODE_F10 && !e->key.repeat && switch_hd();
}

/* F9 changes the lighting, as on the Graphics page. Where it cannot be enhanced it is a key like any other. */
static bool lighting_key(const SDL_Event *e)
{
    if (e->type != SDL_EVENT_KEY_DOWN || e->key.scancode != SDL_SCANCODE_F9 || e->key.repeat || !render_on_card || !light_works)
        return false;
    options.lighting = (options.lighting + 1) % LIGHTING_COUNT;
    render_lighting = options.lighting;
    keep_options();
    return true;
}

/* The bar, the settings and starting over. What the player chose there is done once the picture is dark and the game
 * waits for the next display period, outside of its own stacks (`direct`). */

typedef enum { NOTHING, HOLD_AND_LOAD, HOLD_AND_SHOW, START_OTHER, GO_BACK, HAS_LOADED, START_AT_TITLE, START_AT_MENU, START_AT_EXTRAS } Wish;
static Wish wish;
static int dark_until;                      /* the picture (render_count) that may be seen again */
static bool hurry;                          /* a new game on its way to the load screen */
static bool snaps;                          /* the picture is there again at once: the title screen has fades of its own */
static void (*settings_next)(void);         /* the bar opens the settings, or the Extras page, once the picture is dark, and the game waits */
static int request;                         /* desktop_start_request */

static void take_input(void)
{
    static bool taken;
    bool take = overlay_is_open() || settings_are_open() || settings_next || wish != NOTHING || hurry;
    if (take != taken)
        desktop_input_take(taken = take);
}

static void sync_options(void)
{
    static Options applied;
    static bool any;
    if (!any || memcmp(&applied, &options, sizeof(options))) {
        if (any)
            apply_options();
        applied = options, any = true;
    }
}

static bool at_extras;                      /* the title menu has opened the Extras page and not the settings */
CROSS void desktop_settings_open(void) { overlay_close(), settings_open(), at_extras = false, take_input(); }
CROSS void desktop_extras_open(void) { overlay_close(), extras_open(), at_extras = true, take_input(); }
CROSS int desktop_settings_busy(void) { return settings_are_open(); }
CROSS void desktop_quit(void) { leaving = true; }

CROSS int desktop_settings_game(int *settings)
{
    const int now[] = {options.mono, options.time_speed, !options.rumble, !options.voices};     /* at 0% the voices are off */
    if (!memcmp(settings, now, sizeof(now)))
        return 0;
    memcpy(settings, now, sizeof(now));
    return 1;
}

/* As func_0010FBB0 plays it, but at once: the game may be waiting. Its first bank is loaded from the start. */
void menu_sound(int number)
{
    const unsigned char *bank = desktop_ram + 0x287BE8;     /* SdInfo */
    if (*(u32 *)(bank + 0x28) == 2)
        sound_effect(*(u32 *)(bank + 0x20), number, bank[0x2C], bank[0x2D]);
}

/* Whether a scenario is being played: the logos, the opening movie, the title screen and its menus are the first mode. */
static int mode(void) { return *(int *)(desktop_ram + 0x317BE8); }
static bool playing(void) { return mode() > 1 || overlay_viewing; }
/* The load screen from the bar, with the game before it kept */
static bool at_load_screen(void) { return held.keep && !playing(); }

/* Escape, or whatever is Select on the controller */
static bool opens_bar(const SDL_Event *e)
{
    static bool out;
    const int input = options.pad[PRESS_SELECT];
    if (e->type == SDL_EVENT_KEY_DOWN)
        return e->key.scancode == SDL_SCANCODE_ESCAPE && !e->key.repeat;
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        return e->gbutton.button == input;
    if (e->type != SDL_EVENT_GAMEPAD_AXIS_MOTION || PAD_TRIGGER + e->gaxis.axis != input)
        return false;
    bool was = out;
    out = e->gaxis.value >= 16384;
    return out && !was;
}

static void choose(OverlayChoice choice)
{
    switch (choice) {
    case OVERLAY_SETTINGS: settings_next = settings_open; break;
    case OVERLAY_EXTRAS: settings_next = extras_open; break;
    case OVERLAY_RETURN: wish = GO_BACK; break;
    case OVERLAY_LOAD: wish = HOLD_AND_LOAD; break;
    case OVERLAY_TITLE: wish = START_AT_TITLE; break;
    case OVERLAY_QUIT: leaving = true; break;
    case OVERLAY_RESTART: leaving = restarting = true, settings_close(); break;
    case OVERLAY_CHEATS: extras_allow(); break;
    case OVERLAY_NOTHING: break;
    }
}

/* Asks once as soon as a new version is ready. While the player is in the middle of the game, that waits until the bar opens. */
static void offer_restart(void)
{
    static bool offered;
    if (offered || update_state() != UPDATE_READY || leaving || wish != NOTHING || hurry ||
        (!settings_are_open() && (settings_next || (playing() && !overlay_is_open()))))
        return;
    offered = true;
    overlay_ask_restart(), take_input();
}

/* Textures change at once, the rest with the next game. */
static void mods_chosen(void)
{
    const ModList wanted = wanted_mods();
    settings_waits = !mods_same(&wanted, &running) && playing();
    choose_textures();
}

/* The bar or the settings take an event, whose place is in units of ui.h. False if neither is there. */
static bool front_event(const SDL_Event *e)
{
    const bool settings = settings_are_open();
    if (overlay_is_open())
        choose(overlay_event(e));
    else if (settings)
        settings_event(e);
    else if (!opens_bar(e) || wish != NOTHING || hurry || settings_next)
        return false;
    else if (playing())
        overlay_open(), offer_restart();
    else if (at_load_screen())
        desktop_input_back();                   /* what opens the bar also leaves what it led to */
    else
        return false;
    sync_options();
    if (settings)
        mods_chosen();
    take_input();
    return true;
}

static void keep_language(void)
{
    static int kept = -1;
    if (!options_file || settings_japanese == kept)
        return;
    char *file = choice_file("language.txt");
    const char *name = settings_japanese ? "japanese" : "english";
    if (!file || !SDL_SaveFile(file, name, strlen(name)))
        fprintf(stderr, "The language could not be saved: %s\n", SDL_GetError());
    else
        kept = settings_japanese;
    SDL_free(file);
}

/* The settings close by themselves, once their bars are gone. */
static void settings_left(void)
{
    static bool there;
    const bool now = settings_are_open();
    if (there && !now) {
        keep_options(), keep_language(), take_input(), menu_entry_sync();
        if (mods_file && !mods_save(mods_file))
            fprintf(stderr, "The mods could not be saved: %s\n", SDL_GetError());
        const ModList wanted = wanted_mods();
        if (!mods_same(&wanted, &running) && !playing())
            wish = at_extras ? START_AT_EXTRAS : START_AT_MENU, dark = 1;         /* the settings have left a black picture */
    }
    there = now;
}

/* The free camera, on and off. Where it is not possible it sounds like an empty choice bubble. */
static bool camera_key(const SDL_Event *e)
{
    if (!desktop_input_camera(e))
        return false;
    const bool front = overlay_is_open() || settings_are_open() || settings_next || wish != NOTHING || hurry || leaving;
    if (!front && desktop_input_flies())
        desktop_input_land();
    else if (!front && cheat_can(DEED_CAMERA, 0))
        cheat_do(DEED_CAMERA, 0, 0);
    else
        menu_sound(SOUND_REFUSED);
    return true;
}

/* An event of the window */
static void any_event(const SDL_Event *e)
{
    SDL_Event at = *e;
    SDL_FRect area = window_area();
    float *x = e->type == SDL_EVENT_MOUSE_MOTION ? &at.motion.x : &at.button.x;
    if ((e->type == SDL_EVENT_MOUSE_MOTION || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN) && area.w > 0 && area.h > 0)
        x[0] = (x[0] - area.x) * view_width() / area.w, x[1] = (x[1] - area.y) * 480 / area.h;
    mouse_event(e), desktop_input_event(e);     /* also tells which device is in use */
    front_event(&at);
}

/* A button of a test's controller. Its Circle always confirms. */
static bool front_button(unsigned press)
{
    int button = -1;
    for (int k = 0; k < 16; k++)
        if (press == 1u << k)
            button = options.pad[k];
    if (options.cross_confirms && press & (1 << PRESS_CIRCLE | 1 << PRESS_CROSS))
        button = options.pad[press == 1 << PRESS_CIRCLE ? PRESS_CROSS : PRESS_CIRCLE];
    SDL_Event e = {.gbutton = {.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN, .button = button}};
    if (button < 0 || button >= SDL_GAMEPAD_BUTTON_COUNT || !front_event(&e))
        return false;
    e.type = SDL_EVENT_GAMEPAD_BUTTON_UP;
    front_event(&e);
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
        {"select", 1 << PRESS_SELECT}, {"l1", 1 << PRESS_L1}, {"r1", 1 << PRESS_R1},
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
            if (!strcmp(names[i].name, name)) {
                known = true;
                if (!down || !front_button(names[i].press))
                    desktop_input_script(names[i].press, down);
            }
        if (!mouse && !known) {
            for (char *c = name; *c; c++)
                if (*c == '_')
                    *c = ' ';
            e.key = (SDL_KeyboardEvent){.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP,
                                        .scancode = strcmp(name, "hd") ? SDL_GetScancodeFromName(name) : SDL_SCANCODE_F10};
            if (e.key.scancode == SDL_SCANCODE_UNKNOWN)
                quit("--keys was not understood");
        }
        SDL_Event front = e;
        const float unit_x = view_width() / 2.0f + (x - 256) * 1.25f, unit_y = y * 480 / 448.0f;
        if (mouse && (overlay_is_open() || settings_are_open())) {
            SDL_Event moved = {.motion = {.type = SDL_EVENT_MOUSE_MOTION, .x = unit_x, .y = unit_y}};
            if (down && strcmp(name, "wheel"))
                front_event(&moved);
            if (e.type != SDL_EVENT_MOUSE_WHEEL)
                front.button.x = unit_x, front.button.y = unit_y;
        }
        if (e.type && !hd_key(&e) && !lighting_key(&e) && !camera_key(&e))
            desktop_input_event(&e), front_event(&front);
    }
}

/* F8 switches frame interpolation, as on the Graphics page. */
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

static void fast_forward(void)
{
    bool pressed = desktop_input_fast(), was = fast;
    if (!options.fast_toggle)
        fast = pressed;
    else if (pressed && !fast_pressed)
        fast = !fast;
    fast_pressed = pressed;
    if (fast != was)
        sound_pace(fast ? SOUND_FAST : SOUND_NORMAL), next_period = SDL_GetTicksNS();
}

/* For Discord, once a second. While another game waits behind the load screen, what was said last stays. */
static void tell_friends(void)
{
    static u64 next;
    if (frames_left >= 0 || !options_file || SDL_GetTicks() < next || (at_load_screen() && options.discord))
        return;
    next = SDL_GetTicks() + 1000;
    Presence now = {.at = AT_TITLE};
    if (overlay_viewing) {
        now.at = AT_EXTRAS;
    } else if (playing()) {
        const bool roams = cheat_roams();
        now.at = mode() == 3 ? AT_BATTLE : mode() == 5 ? AT_MINIGAME : mode() == 4 || cheat_now(NOW_SCENE) ? AT_SCENE : AT_FREE_ROAM;
        now.player = cheat_player(), now.scenario = cheat_now(NOW_SCENARIO);
        now.angel = cheat_now(NOW_ANGEL), now.eva = cheat_now(NOW_EVA);
        now.place = roams ? cheat_look(LOOK_PLACE, now.player, 0) : 0;
    }
    presence_tell(&now, !options.discord);
}

static void read_events(void)
{
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT)
            quit(NULL);
        if (e.type == SDL_EVENT_WINDOW_DISPLAY_CHANGED)
            apply_options();
        if (fullscreen_key(&e) || hd_key(&e) || lighting_key(&e) || motion_key(&e) || camera_key(&e))
            continue;
        if (!keys)
            any_event(&e);
    }
    offer_restart();
    if (discover_poll()) {                      /* a mod has come */
        settings_look_again(), mods_chosen();
        if (mods_file && !settings_are_open())
            mods_save(mods_file);
    }
    sync_options();
    tell_friends();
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

/* Tests stop here once they are through. */
static void count_period(void)
{
    if (frames_left >= 0 && frames_left-- == 0)
        quit(NULL);
    period++;
    if (frames_left >= 0)
        ui_clock = 1000 + period * 1000ull / 60;
    not_drawing = period < draw_from || (draw_last && period % shot_every && period % shot_every <= shot_every - draw_last);
}

/* The settings or the Extras page from the bar: the game and its sound wait. */
static void settings_pause(void)
{
    settings_next(), settings_left();
    sound_aside(true);
    while (settings_are_open()) {
        bool between = false;
        read_events();
        if (frames_left >= 0) {
            show(&between);
            count_period();
            scripted_keys();
            sound_run(1);
            continue;
        }
        present();
        SDL_Delay(options.vsync ? 1 : 8);
    }
    sound_aside(false);
    settings_next = NULL;
    settings_left();
    if (extras_show.kind != SHOW_NOTHING)
        wish = extras_show.kind >= SHOW_SWITCH ? START_OTHER : HOLD_AND_SHOW;
    next_period = SDL_GetTicksNS();
}

/* Out of the game, to do what the player wished for. It may never come back. */
static void step_out(void)
{
    platform_stop();
    next_period = SDL_GetTicksNS();
}

/* A battle from the Extras page is over when the game would go on with something else. */
static void leave_battle(void)
{
    static int was;
    if (overlay_viewing && !hurry && wish == NOTHING && was == 3 && mode() != 3)
        wish = GO_BACK, dark = 1;
    was = mode();
}

/* The picture and the game's sound go, and come back once there is something to see. The game fades its songs in 30
 * periods too when its own screens open. */
static void darken(void)
{
    enum { FADE = 30 };
    if (wish != NOTHING || leaving || settings_next)
        dark = SDL_min(dark + 1.0f / FADE, 1);
    else if (hurry || render_count() < dark_until)
        dark = 1;
    else
        dark = snaps ? 0 : SDL_max(dark - 1.0f / FADE, 0);
    snaps &= dark > 0;
    sound_level(1 - dark);
    if (dark < 1)
        return;
    if (settings_next)
        settings_pause();
    if (card_busy())
        return;
    if (leaving)
        quit(NULL);
    if (wish != NOTHING)
        step_out();
}

/* Whether fast-forward shows this step: always the same number of them apart, as few as the screen can show. If the game stays
 * behind they get further apart, up to 25 ms, and after a while on time it tries again with more. */
static bool shows_fast(void)
{
    enum { WAIT = 300, TRY = 5000 };        /* in ms */
    static int left, fewer;
    static u64 changed, on_time;
    const u64 now = SDL_GetTicksNS();
    const double steps = 1e9 / length * options.fast_speed;
    if (--left > 0)
        return false;
    const int least = (int)SDL_ceil(steps / (refresh > 0 ? refresh : 60) - 0.02), most = SDL_max((int)(steps / 40 + 0.02), least);
    if (now <= next_period + length)
        on_time = now;
    if (now - on_time > WAIT * 1000000ull)
        fewer++, changed = on_time = now;
    else if (now - changed > TRY * 1000000ull)
        fewer--, changed = now;
    fewer = SDL_clamp(fewer, 0, most - least);
    left = least + fewer;
    return true;
}

/* The end of a display period: show the picture, read the PC's events and wait. */
CROSS int desktop_vblank_wait(void)
{
    static u64 shown_at;
    int passed = 1;
    bool between = false;

    if (hurry ? SDL_GetTicksNS() - shown_at > 50000000 && frames_left < 0 : !fast || shows_fast()) {
        if (hurry)
            present();
        else
            show(&between);
        if (between)
            show_between();
        shown_at = SDL_GetTicksNS();
    }
    read_events();
    count_period();
    gs_whole = desktop_flies();
    render_skip(not_drawing || hurry);
    scripted_keys();
    settings_left();
    if (overlay_is_open() && overlay_in_game && !playing())     /* the game went on to the title screen under it */
        overlay_close(), take_input();
    overlay_in_game = playing();
    leave_battle();
    darken();
    *(volatile u64 *)0x12001000 ^= 1 << 13;     /* GS CSR: the field shown */
    if (frames_left >= 0 || hurry) {
        sound_run(1);
        return 1;
    }
    fast_forward();
    u64 now = SDL_GetTicksNS();
    gpu_leave_out = now > next_period + length / 8;
    if (fast) {     /* never more than one period at once: the game takes the same steps as ever */
        sound_run(1);
        if (now < next_period)
            SDL_DelayPrecise(next_period - now);
        else if (now - next_period > 2 * length)
            next_period = now - 2 * length;     /* what is less late than that is made up for */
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

/* Everything a running game is, apart from its stacks and what the graphics card has */
extern char __start_main_data[], __stop_main_data[], __start_main_bss[], __stop_main_bss[];
static void keep_game(Keep *k)
{
    static const u32 hardware[] = {0x10000000, 0x12000000, 0x70000000};
    keep(k, desktop_ram, RAM_END);
    keep(k, __start_main_data, __stop_main_data - __start_main_data);
    keep(k, __start_main_bss, __stop_main_bss - __start_main_bss);
    for (unsigned i = 0; i < SDL_arraysize(overlays); i++) {
        keep(k, overlays[i].data, overlays[i].data_end - overlays[i].data);
        keep(k, overlays[i].bss, overlays[i].bss_end - overlays[i].bss);
    }
    for (unsigned i = 0; i < SDL_arraysize(hardware); i++)
        keep(k, (void *)(uintptr_t)hardware[i], 0x10000);
    sound_keep(k), render_keep(k), card_keep(k), disc_keep(k), input_keep(k);
}

static CROSS void run_game(void)
{
    static char name[] = "eva2";
    static u32 arguments[2];                    /* the game's 4-byte pointers */
    arguments[0] = (u32)(uintptr_t)name;
    func_00100310(1, (char **)arguments);
    quit(NULL);
}

static void begin(const ModList *list)
{
    keep_back(first), keep_game(first);
    if (mods_same(list, &running))
        return;
    use_mods(list);
    keep_free(first), first = keep_new(), keep_game(first);
}

/* Another game from the beginning, with the language and mods the player wants by now */
static void start_game(int how)
{
    const ModList wanted = wanted_mods();
    begin(&wanted);
    platform_start(run_game);
    request = how, hurry = true;
    if (frames_left < 0)
        sound_pace(SOUND_UNHEARD);
}

static void drop_held(void)
{
    if (!held.keep)
        return;
    desktop_movie_close(), movie_aside(false);
    gpu_drop(held.picture), platform_drop(held.run), keep_free(held.keep);
    memset(&held, 0, sizeof(held));
}

/* Runs the game, and between two of its steps does what the player wished for. */
static _Noreturn void direct(void)
{
    first = keep_new(), keep_game(first);
    platform_start(run_game);
    for (;;) {
        platform_go();
        render_rest();
        desktop_input_pause();
        SDL_DestroyTexture(card_screen), SDL_DestroyTexture(between_screen);
        card_screen = between_screen = last_screen = NULL;
        switch (wish) {
        case HOLD_AND_LOAD: case HOLD_AND_SHOW:
            memcpy(held_save, desktop_ram + SAVED_AT, SAVED_SIZE);
            held.keep = keep_new(), keep_game(held.keep);
            held.run = platform_take(), held.picture = gpu_take(), held.mods = running;
            movie_aside(true);
            overlay_viewing = wish == HOLD_AND_SHOW;
            start_game(overlay_viewing ? START_SHOW : START_LOAD);
            break;
        case GO_BACK:
            sound_cut();                    /* it comes back with the picture */
            if (overlay_viewing)
                overlay_hide(), desktop_movie_close();
            overlay_viewing = false;
            if (!mods_same(&held.mods, &running))
                begin(&held.mods);
            keep_back(held.keep), keep_game(held.keep), keep_free(held.keep);
            gpu_give(held.picture, render_draws_on_card());
            platform_give(held.run);
            movie_aside(false);
            memset(&held, 0, sizeof(held));
            break;
        case HAS_LOADED:
            drop_held();
            break;
        case START_AT_TITLE: case START_AT_MENU: case START_AT_EXTRAS: case START_OTHER:
            memcpy(held_save, desktop_ram + SAVED_AT, SAVED_SIZE);
            overlay_hide();
            drop_held();
            overlay_viewing = false;
            desktop_movie_close();
            gpu_drop(gpu_take());
            start_game(wish == START_OTHER ? START_SHOW : wish == START_AT_MENU ? START_MENU : wish == START_AT_EXTRAS ? START_EXTRAS : START_TITLE);
            break;
        case NOTHING: break;
        }
        dark_until = render_count() + 4;
        wish = NOTHING;
        take_input();
    }
}

CROSS int desktop_start_request(void)
{
    int how = request;
    request = START_NORMAL;
    if (hurry) {
        hurry = false, snaps = true, dark_until = render_count() + 4;
        if (frames_left < 0)
            sound_pace(fast ? SOUND_FAST : SOUND_NORMAL);
        render_skip(not_drawing);
        next_period = SDL_GetTicksNS();
        take_input();
    }
    return how;
}

CROSS void desktop_show(Show *out, void *save)
{
    *out = extras_show, extras_show.kind = SHOW_NOTHING;
    memcpy(save, held_save, SAVED_SIZE);
}

CROSS void desktop_file_used(void) { extras_warn_again(); }
CROSS void desktop_cheats_off(void) { extras_cheats_off(); }
CROSS int desktop_cheats_on(void) { return options.extras ? options.cheats & HOLD_ALL : 0; }
CROSS int desktop_clock_speed(void) { return overlay_viewing || !options.extras ? 0 : extras_clock; }

CROSS void desktop_start_loaded(void) { wish = HAS_LOADED, dark = 1, snaps = true, step_out(); }
CROSS void desktop_start_cancelled(void) { wish = GO_BACK, dark = 1, step_out(); }

/* Windows takes the icon from the program's file. */
static void set_icon(void)
{
#ifndef _WIN32
    SDL_Surface *icon = NULL;
    for (unsigned i = 0; i < SDL_arraysize(icons); i++) {
        SDL_Surface *s = SDL_LoadPNG_IO(SDL_IOFromConstMem(icons[i].data, icons[i].size), true);
        if (icon)
            SDL_AddSurfaceAlternateImage(icon, s), SDL_DestroySurface(s);
        else
            icon = s;
    }
    SDL_SetWindowIcon(window, icon);
    SDL_DestroySurface(icon);
#endif
}

static void usage(void)
{
    fputs("HERZ " HERZ_VERSION ", an unofficial PC port of Shin Seiki Evangelion 2\n"
          "Usage: herz [options] [GAME_FILES]\n"
          "GAME_FILES is a disc image, or a folder with the disc's files. Without it the\n"
          "program uses the ones chosen last time, or asks.\n"
          "  --choose       ask for the game files again\n"
          "  --exe FILE     SLPS_252.99, if it is not with the game files\n"
          "  --language L   english or japanese, also for the next starts\n"
          "  --saves DIR    memory card folder\n"
          "  --mod PATH     use this mod too, a folder or a .zip archive\n"
          "  --no-mods      start without the mods in the mods folders\n"
          "  --hd FILE      texture pack for the graphics card (F10: on and off)\n"
          "  --log          print the game's messages\n"
          "  --version      print the version\n"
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
          "  --fill-stills  and story backgrounds cut to fill it\n"
          "  --skip-opening start at the title screen\n"
          "  --levels V,S,M voices, sounds and music in percent\n"
          "  --update-server A  ask there for a new version\n"
          "  --mods-server A    and there for the list of mods\n"
          "  --hidden       no window\n", stderr);
    exit(2);
}

int main(int argc, char **argv)
{
    arguments = argv;
    const char *files = NULL, *exe = NULL, *saves = NULL, *wav = NULL, *language = NULL, *problem;
    bool again = false;
    platform_failed = show_failure;
    platform_map_hardware();                    /* before anything else can take the place */
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        int left = argc - i - 1;
        if (!strcmp(a, "--log")) show_log = true;
        else if (!strcmp(a, "--version")) { puts("HERZ " HERZ_VERSION); return 0; }
        else if (!strcmp(a, "--hidden")) hidden = true;
        else if (!strcmp(a, "--choose")) again = true;
        else if (!strcmp(a, "--card")) test_card = true;
        else if (!strcmp(a, "--hud-middle")) options.hud_middle = gs_hud_middle = true;
        else if (!strcmp(a, "--fill-stills")) options.whole_stills = false;
        else if (!strcmp(a, "--levels") && left && sscanf(argv[i + 1], "%d,%d,%d", &options.voices, &options.sounds, &options.music) == 3) i++;
        else if (!strcmp(a, "--skip-opening")) options.skip_opening = true;
        else if (!strcmp(a, "--lighting")) options.lighting = render_lighting = LIGHTING_ENHANCED;
        else if (!strcmp(a, "--advanced")) options.lighting = render_lighting = LIGHTING_ADVANCED;
        else if (!strcmp(a, "--cross-confirms")) options.cross_confirms = true;
        else if (!strcmp(a, "--extras") && left) options.extras = options.developers = true, options.cheats = strtol(argv[++i], NULL, 0);
        else if (!strcmp(a, "--prompts") && left) options.prompts = (unsigned)atoi(argv[++i]) % PROMPTS_COUNT;
        else if (!strcmp(a, "--margin") && left) i++, test_margin = SDL_clamp(atoi(argv[i]), 0, MARGIN_MAX);
        else if (!strcmp(a, "--between") && left) i++, test_between = SDL_clamp(atoi(argv[i]), 0, 10), render_motion = true;
        else if (!strcmp(a, "--scale") && left) i++, test_scale = SDL_clamp(atoi(argv[i]), 1, SCALE_MAX);
        else if (!strcmp(a, "--vu-blocks") && left) vu_record = argv[++i];
        else if (!strcmp(a, "--hd") && left) i++, given_pack = hd_open(SDL_IOFromFile(argv[i], "rb"), argv[i]);
        else if (!strcmp(a, "--mod") && left) { if (!mods_add(argv[++i])) quit("The mod is not there."); }
        else if (!strcmp(a, "--no-mods")) no_mods = true;
        else if (!strcmp(a, "--exe") && left) exe = argv[++i];
        else if (!strcmp(a, "--update-server") && left) update_server = argv[++i];
        else if (!strcmp(a, "--mods-server") && left) mods_server = argv[++i];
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
    if (hidden || frames_left >= 0)
        platform_failed = NULL;
    if (!files && hidden)
        usage();
    if (hidden && test_card)            /* SDL's graphics card support wants a video driver */
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    SDL_SetAppMetadata("HERZ", HERZ_VERSION, "herz");       /* also the name of herz.desktop, for the icon on Wayland */
    if (!SDL_Init(hidden ? SDL_INIT_EVENTS | (test_card ? SDL_INIT_VIDEO : 0) : SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO))
        quit(SDL_GetError());
    if ((frames_left < 0 || test_card) && !gpu_init())
        fprintf(stderr, "The graphics card can't be used: %s\n", SDL_GetError());
    if (!hidden) {
        window = SDL_CreateWindow("HERZ", 1280, 960, SDL_WINDOW_RESIZABLE);
        renderer = !window ? NULL : gpu_device() ? SDL_CreateGPURenderer(gpu_device(), window) : SDL_CreateRenderer(window, NULL);
        if (!renderer)
            quit(SDL_GetError());
        set_icon();
    }
    sound_init(!hidden && frames_left < 0, wav);
    choose_language(language);
    find_mods();
    if (frames_left < 0)
        menu_entry_find(icons[0].data, icons[0].size);
    choose_textures();
    const ModList wanted = wanted_mods();
    set_mods(&wanted);
    if (!files)
        choose_game(exe, again);
    else if ((problem = open_game(files, exe)))
        quit(problem);
    if (misfit)
        use_mods(&running);
    char *folder = saves ? SDL_strdup(saves) : place_of("saves");
    if ((problem = folder ? card_open(folder) : "The save folder could not be opened."))
        quit(problem);
    SDL_free(folder);
    achievement_picture = card_picture;
    if (frames_left < 0) {
        options_load(options_file = choice_file("options.txt"));
        char *earned = choice_file("achievements.txt");
        achievements_load(earned);
        SDL_free(earned);
        apply_options();
        update_start(update_server, options.updates);
    } else {
        render_use_card(test_card && gpu_device());
        gs_whole_stills = options.whole_stills;
    }
    sound_parts(options.voices, options.sounds, options.music);
    render_init();
    desktop_input_init(true);
    if (renderer)
        SDL_HideCursor();                       /* pointer.c draws one */
    next_period = SDL_GetTicksNS();

    request = options.skip_opening ? START_TITLE : START_NORMAL;
    direct();
}
