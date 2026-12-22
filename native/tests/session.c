#include "session.h"
#include "input.h"
#include "menu.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif

extern CROSS int func_0015B198(GameFunc fn, unsigned period, unsigned start, unsigned mask);
extern CROSS int func_0015B208(GameFunc fn, unsigned at, unsigned mask);
static int stage, entered, ticking, ticks, periodic, once;
static CROSS void every_minute(void) { periodic++; }
static CROSS void midnight(void) { once++; }
static GmGame expected;

static void tap(SDL_Scancode code)
{
    SDL_Event key = {.key = {.type = SDL_EVENT_KEY_DOWN, .scancode = code}};
    desktop_input_event(&key);
    key.type = SDL_EVENT_KEY_UP;
    desktop_input_event(&key);
}

static int pump(const DesktopSession *s)
{
    assert(s->frame < 200);
    int mode = expected.head.kind == 3 ? 4 : 2;
    if (s->screen == PICK_SLOT) {
        assert(func_0015C590() == 1);
        if (stage == 0) {
            assert(func_0015C5A0() == 0 && desktop_menu_row() == 0);
            assert(s->slots[0].status == ABSENT);
            assert(s->slots[10].status == AVAILABLE);
            tap(SDL_SCANCODE_UP);
            stage++;
        } else if (stage == 1) {
            assert(desktop_menu_row() == 10);
            tap(SDL_SCANCODE_RETURN);
            entered = s->frame;
            stage++;
        } else {
            assert(stage == 3 && func_0015C5A0() == mode && desktop_menu_row() == 10);
            tap(SDL_SCANCODE_BACKSPACE);
            stage++;
        }
    } else if (s->screen == VIEW_STATE) {
        assert(stage == 2 && s->slot == 10 && s->frame == entered + 17 + ticks);
        assert(func_0015C590() == mode && func_0015C5A0() == 1);
        if (mode == 4)
            assert(!s->clock_available);
        if (ticking) {
            /* Interval 60 expires on the 61st active frame. Pause across
             * several frames at midnight and resume for one more minute. */
            assert(s->clock_available);
            if (ticks == 0) {
                assert(!func_0015B198(every_minute, 1, 1439, 1));
                assert(!func_0015B208(midnight, 1440, 1));
            }
            int elapsed = (ticks >= 61) + (ticks >= 126);
            assert(s->running == ((ticks > 0 && ticks <= 61) || ticks > 65));
            assert(periodic == elapsed && once == (elapsed > 0));
            assert(s->time == (1439 + elapsed) % 1440 && s->day == 1 + (elapsed > 0));
            if (ticks == 0 || ticks == 61 || ticks == 65)
                tap(SDL_SCANCODE_SPACE);
            if (ticks++ < 126)
                return 1;
            expected.unk50C88 += elapsed;
        }
        assert(!memcmp(&expected, &D_00333A30, sizeof(expected)));
        assert(s->money == expected.money);
        assert((unsigned)s->time == (unsigned)expected.unk50C88 % 1440);
        tap(SDL_SCANCODE_BACKSPACE);
        stage++;
    }
    return 1;
}

static int bad_code;
static int reject(const DesktopSession *s)
{
    assert(s->frame < 20 && s->screen != VIEW_STATE);
    if (s->screen != PICK_SLOT)
        return 1;
    if (desktop_menu_row() == 0)
        tap(SDL_SCANCODE_UP);
    else if (!s->error)
        tap(SDL_SCANCODE_RETURN);
    else {
        assert(s->error == bad_code && D_00333A30.head.magic == 0);
        stage++;
        return 0; /* window closed with a menu task waiting */
    }
    return 1;
}

static void write_slot(const char *file, int size)
{
    FILE *out = fopen(file, "wb");
    assert(out && fwrite(&expected, size, 1, out) == 1);
    assert(!fclose(out));
}

int main(int argc, char **argv)
{
    char dir[64], slot[100], path[150];
#ifdef _WIN32
    snprintf(dir, sizeof(dir), "build/windows/card-%llu", (unsigned long long)SDL_GetPerformanceCounter());
    assert(_mkdir(dir) == 0);
#else
    strcpy(dir, "build/native/card-XXXXXX");
    assert(mkdtemp(dir));
#endif
    snprintf(slot, sizeof(slot), "%s/BISLPS-25299-11", dir);
    assert(SDL_CreateDirectory(slot));
    snprintf(path, sizeof(path), "%s/BISLPS-25299-11", slot);
    assert(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD));
    expected.head.size = sizeof(expected);
    expected.head.magic = 0x20030729;
    expected.unk50C88 = 3300;
    expected.unk50C8C = 60;
    expected.money = 342;
    expected.tail[sizeof(expected.tail) - 1] = 0xA5;
    if (argc == 2) {
        FILE *f = fopen(argv[1], "rb");
        assert(f && fread(&expected, sizeof(expected), 1, f) == 1 && fgetc(f) == EOF);
        fclose(f);
    }
    write_slot(path, sizeof(expected));
    desktop_run(dir, pump, NULL);
    assert(stage == 4);
    puts("Title -> loaded state -> title passed, all 421608 bytes match");
    if (argc == 1) {
        expected.head.kind = 3;
        stage = 0;
        write_slot(path, sizeof(expected));
        desktop_run(dir, pump, NULL);
        assert(stage == 4);
        expected.head.kind = 1;
        expected.unk50C88 = 1439;
        expected.minutes = 60;
        stage = 0;
        ticking = 1;
        write_slot(path, sizeof(expected));
        desktop_run(dir, pump, NULL);
        assert(stage == 4);
        /* Reload the same file to verify clock changes stayed in memory. */
        expected.unk50C88 = 1439;
        ticking = ticks = stage = 0;
        desktop_run(dir, pump, NULL);
        assert(stage == 4);
        puts("Ending route, clock rollover, pause, timers and unchanged card passed");
    }
    bad_code = 7;
    write_slot(path, sizeof(expected) - 1);
    desktop_run(dir, reject, NULL);
    expected.head.magic = 0;
    write_slot(path, sizeof(expected));
    bad_code = 11;
    desktop_run(dir, reject, NULL);
    expected.head.magic = 0x20030729;
    expected.head.size = 0;
    write_slot(path, sizeof(expected));
    bad_code = 12;
    desktop_run(dir, reject, NULL);
    assert(stage == 7);
    assert(SDL_RemovePath(path) && SDL_RemovePath(slot) && SDL_RemovePath(dir));
    SDL_Quit();
    puts("Short, invalid magic and wrong size rejected");
    return 0;
}
