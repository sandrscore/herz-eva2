/* Standalone, read-only card browser built around the game frame loop. */
#include "archive.h"
#include "input.h"
#include "menu.h"
#include "platform.h"
#include "session.h"
#include <stdio.h>
#include <string.h>

static SDL_Renderer *renderer;
static SDL_Texture *faces[16];
static Uint64 deadline;
static bool smoke, viewed, returned;
static int first_slot = -1;

enum { DARK = 0x0a1119, PANEL = 0x111f2c, RULE = 0x253949, WHITE = 0xe1e9ee,
       DIM = 0x90a6b6, MINT = 0x80ebc4, GOLD = 0xffad58, RED = 0xff806b };

static void color(int rgb)
{
    SDL_SetRenderDrawColor(renderer, rgb >> 16, rgb >> 8, rgb, 255);
}

static void rect(int x, int y, int w, int h, int rgb)
{
    color(rgb);
    SDL_RenderFillRect(renderer, &(SDL_FRect){x, y, w, h});
}

static void text(int x, int y, int rgb, const char *format, ...)
{
    va_list args;
    char line[96];
    va_start(args, format);
    SDL_vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    color(rgb);
    SDL_RenderDebugText(renderer, x, y, line);
}

static void portraits(const char *path)
{
    size_t bytes;
    void *archive = desktop_load(path, &bytes);
    if (!archive) {
        fprintf(stderr, "Portrait archive unavailable: %s\n", path);
        return;
    }
    for (int i = 0; i < 16; i++) {
        char name[20];
        snprintf(name, sizeof(name), "facesv%02d.zpt", i + 1);
        SDL_Surface *face = desktop_texture(archive, bytes, name);
        if (!face)
            continue;
        faces[i] = SDL_CreateTextureFromSurface(renderer, face);
        SDL_DestroySurface(face);
    }
    platform_free(archive, (unsigned)bytes);
}

static const char *kind(int k)
{
    switch (k) {
    case 1: return "In progress";
    case 2: return "Episode end";
    case 3: return "Scenario end";
    default: return "Unknown";
    }
}

static void draw(const DesktopSession *s)
{
    color(DARK);
    SDL_RenderClear(renderer);
    rect(24, 20, 5, 14, GOLD);
    text(38, 23, WHITE, "EVA2  /  MEMORY CARD");
    text(464, 23, MINT, "READ ONLY    11 SLOTS");
    rect(24, 48, 592, 1, RULE);
    bool loaded = s->screen == VIEW_STATE;
    int selected = s->screen == PICK_SLOT ? desktop_menu_row() : s->slot;
    text(24, 64, DIM, "FILE       PROGRESS         EPISODE");
    for (int i = 0; i < CARD_SLOTS; i++) {
        const DesktopSlot *f = &s->slots[i];
        int y = 82 + 24 * i;
        bool active = selected == i;
        int fg = active ? DARK : f->status == INVALID ? RED : f->status == AVAILABLE ? WHITE : DIM;
        rect(24, y, 298, 22, active ? MINT : PANEL);
        text(34, y + 7, fg, "%02d", i + 1);
        text(112, y + 7, fg, "%s", f->status == AVAILABLE ? kind(f->info.kind) :
             f->status == INVALID ? "Invalid save" : "Empty");
        if (f->status == AVAILABLE) {
            int ep = f->info.episode;
            if (ep >= 1 && ep <= 999)
                text(273, y + 7, fg, "%02d", ep - (f->info.kind == 2));
        }
    }
    rect(342, 62, 274, 282, PANEL);
    if (s->screen == TRANSITION || selected < 0) {
        text(365, 188, GOLD, "Loading...");
    } else {
        const DesktopSlot *slot = &s->slots[selected];
        const SaveInfo *info = loaded ? &D_00333A30.head : &slot->info;
        text(360, 78, GOLD, "FILE %02d", selected + 1);
        text(490, 78, DIM, loaded ? "LOADED STATE" : "SLOT PREVIEW");
        rect(360, 100, 238, 106, DARK);
        if (slot->status != AVAILABLE) {
            text(377, 148, DIM, slot->status == ABSENT ? "No save in this slot" : "Invalid file header");
        } else {
            if (info->face >= 1 && info->face <= 16 && faces[info->face - 1])
                SDL_RenderTexture(renderer, faces[info->face - 1], NULL, &(SDL_FRect){360, 102, 238, 102});
            else
                text(408, 148, DIM, "Portrait unavailable");
            int day = loaded ? s->day : info->day;
            int minutes = loaded ? s->time : info->time;
            text(360, 225, DIM, "DAY");
            text(490, 225, DIM, "TIME");
            text(360, 242, WHITE, "%d", day);
            if (minutes >= 0 && minutes < 1440)
                text(490, 242, WHITE, "%02d:%02d", minutes / 60, minutes % 60);
            rect(360, 265, 238, 1, RULE);
            text(360, 282, DIM, "SAVES");
            text(360, 299, WHITE, "%d", info->saves);
            text(490, 282, DIM, loaded ? "MONEY" : "CHARACTER");
            text(490, 299, WHITE, "%d", loaded ? s->money : info->chara);
        }
        if (s->error)
            text(360, 324, RED, "Load failed   /   code %d", s->error);
    }
    rect(24, 358, 592, 1, RULE);
    if (loaded && s->clock_available)
        text(24, 375, MINT, "SPACE / START  %s clock     BACKSPACE / CROSS  Return to slots",
             s->running ? "Pause" : "Run");
    else if (loaded)
        text(24, 375, MINT, "STATE LOADED     BACKSPACE / CROSS  Return to slots");
    else
        text(24, 375, WHITE, "UP / DOWN  Select      ENTER / CIRCLE  Load      BACKSPACE / CROSS  Exit");
    SDL_RenderPresent(renderer);
}

static void tap(SDL_Scancode code)
{
    SDL_Event e = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = code}};
    desktop_input_event(&e);
    e.type = SDL_EVENT_KEY_UP;
    desktop_input_event(&e);
}

static int pump(const DesktopSession *s)
{
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT ||
            (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
            return 0;
        if (!smoke)     /* the smoke test sends its own keys, whatever has focus */
            desktop_input_event(&e);
    }
    if (smoke) {
        if (s->frame > 120 || s->error)
            return 0;
        if (s->screen == VIEW_STATE) {
            viewed = true;
            tap(SDL_SCANCODE_BACKSPACE);
        } else if (s->screen == PICK_SLOT) {
            if (viewed) {
                returned = true;
                tap(SDL_SCANCODE_BACKSPACE);
            } else if (s->frame % 2 == 0) {
                for (int i = 0; first_slot < 0 && i < CARD_SLOTS; i++)
                    if (s->slots[i].status == AVAILABLE)
                        first_slot = i;
                if (first_slot < 0)
                    return 0;
                tap(desktop_menu_row() == first_slot ? SDL_SCANCODE_RETURN : SDL_SCANCODE_DOWN);
            }
        }
    } else {
        Uint64 now = SDL_GetTicksNS();
        if (deadline > now)
            SDL_DelayNS(deadline - now);
        else if (now - deadline > 100000000)
            deadline = now;
        deadline += 1000000000 / 60;
    }
    return 1;
}

int main(int argc, char **argv)
{
    smoke = argc > 1 && !strcmp(argv[1], "--smoke");
    int arg = 1 + smoke;
    if (argc < arg + 1 || argc > arg + 2) {
        fprintf(stderr, "Usage: %s [--smoke] CARD_DIRECTORY [SAVE.HAR]\n", argv[0]);
        return 2;
    }
    SDL_PathInfo card;
    if (!SDL_GetPathInfo(argv[arg], &card) || card.type != SDL_PATHTYPE_DIRECTORY) {
        fprintf(stderr, "Missing card directory: %s\n", argv[arg]);
        return 2;
    }
    SDL_Window *window = NULL;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD) ||
        !SDL_CreateWindowAndRenderer("EVA2 | Memory card", 1280, 800, SDL_WINDOW_RESIZABLE, &window, &renderer) ||
        !SDL_SetRenderLogicalPresentation(renderer, 640, 400, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        fprintf(stderr, "%s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    if (argc > arg + 1)
        portraits(argv[arg + 1]);
    if (smoke && argc > arg + 1) {
        for (int i = 0; i < 16; i++)
            if (!faces[i]) {
                fprintf(stderr, "Missing or invalid facesv%02d.zpt\n", i + 1);
                goto cleanup;
            }
    }
    desktop_run(argv[arg], pump, draw);
cleanup:
    for (int i = 0; i < 16; i++)
        if (faces[i])
            SDL_DestroyTexture(faces[i]);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return smoke && !returned;
}
