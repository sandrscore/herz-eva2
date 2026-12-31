#include "session.h"
#include "input.h"
#include "loop.h"
#include "menu.h"
#include "tasks.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern CROSS void func_00106950(void);
extern CROSS void func_00106BD0(void);
extern CROSS void func_0015C348(void);
extern CROSS int func_0017E950(int slot);
extern CROSS int func_0017F688(void);
extern CROSS void func_0015AA50(void);
extern CROSS void func_0015AAD0(int stop);
extern CROSS int func_0015AAF0(void);
extern CROSS void func_0015ABA0(int interval);
extern CROSS int func_0017C780(void);
extern CROSS int func_0017C800(void);
extern CROSS int func_0015C8A0(void);
extern CROSS void func_00106330(int mode);

/* Frame and mode globals owned by cdfile.c and gmmain.c in the EE image. */
int D_001D3A38, D_001D3A4C;
int D_00317BE8;
GmGame D_00333A30;

static DesktopSession session;
static const char *directory;
static int (*pump_frame)(const DesktopSession *);
static void (*draw_frame)(const DesktopSession *);

static SDL_IOStream *open_slot(int slot)
{
    if ((unsigned)slot >= CARD_SLOTS)
        return NULL;
    char *path = NULL;
    if (SDL_asprintf(&path, "%s/BISLPS-25299-%02d/BISLPS-25299-%02d",
                     directory, slot + 1, slot + 1) < 0)
        return NULL;
    SDL_IOStream *file = SDL_IOFromFile(path, "rb");
    SDL_free(path);
    return file;
}

static void refresh_slots(void)
{
    for (int i = 0; i < CARD_SLOTS; i++) {
        DesktopSlot *s = &session.slots[i];
        *s = (DesktopSlot){0};
        SDL_IOStream *f = open_slot(i);
        if (!f)
            continue;
        s->status = INVALID;
        if (SDL_ReadIO(f, &s->info, sizeof(s->info)) == sizeof(s->info) &&
            s->info.magic == 0x20030729 && s->info.size == sizeof(GmGame) &&
            SDL_GetIOSize(f) == sizeof(GmGame))
            s->status = AVAILABLE;
        SDL_CloseIO(f);
    }
}

int desktop_read_slot(int slot, void *data, int size)
{
    SDL_IOStream *f = open_slot(slot);
    if (!f)
        return -1;
    int bytes = SDL_GetIOSize(f) == size ? (int)SDL_ReadIO(f, data, size) : -1;
    SDL_CloseIO(f);
    return bytes;
}

void desktop_file_used(void) {}
void desktop_cheats_off(void) {}
void notice_scene_begins(int type) { (void)type; }
void notice_scenes_end(void) {}
void notice_scene_over(int type, int number, int result, int days) { (void)type, (void)number, (void)result, (void)days; }
void desktop_loaded_slot(int slot)
{
    session.slot = slot;
}

static int title(void)
{
    refresh_slots();
    for (;;) {
        session.screen = PICK_SLOT;
        int slot = desktop_choose_slot(session.slot);
        if (slot < 0) {
            func_00106BD0();
            return 0;
        }
        session.slot = slot;
        session.error = func_0017E950(slot);
        /* TITLE.BIN 0x1f0013c selects ending for a cleared scenario. */
        if (!session.error)
            return func_0017F688() == 3 ? 4 : 2;
        /* A short read can leave a partially filled game record. */
        memset(&D_00333A30, 0, sizeof(D_00333A30));
        refresh_slots();
    }
}

static void read_state(void)
{
    /* The original day calculation subtracts signed minutes. Avoid
     * overflowing it on a damaged card with a valid header. */
    const int start = D_00333A30.unk50C8C, now = D_00333A30.unk50C88;
    session.day = start >= 0 && now >= start && now - start <= INT32_MAX - 1439
                      ? func_0017C780() : -1;
    session.time = func_0017C800();
    session.money = func_0015C8A0();
}

static int view_state(void)
{
    read_state();
    session.screen = VIEW_STATE;
    session.running = 0;
    /* Reset host timers, then restore the saved interval at 0x3846c4.
     * Keep scenario endings and malformed clock values paused. */
    func_0015AA50();
    func_0015AAD0(1);
    int interval = D_00333A30.minutes;
    session.clock_available = func_0015C590() == 2 && session.day > 0 &&
                              interval > 0 && interval < INT32_MAX;
    if (session.clock_available)
        func_0015ABA0(interval);
    for (;;) {
        hhTaskTrans();
        int buttons = D_00215BC0[0].trig;
        if (buttons & 0x40)
            break;
        if (!session.clock_available)
            continue;
        if (D_00333A30.unk50C88 == INT32_MAX || session.day < 0) {
            session.running = session.clock_available = 0;
            func_0015AAD0(1);
            continue;
        }
        if (buttons & 0x800) {
            session.running = !session.running;
            func_0015AAD0(!session.running);
        }
        func_0015AAF0();
        read_state();
    }
    func_0015AAD0(1);
    session.running = 0;
    return 1;
}

/* The original dispatcher selects modes and keeps the previous mode.
 * These desktop handlers cover the read-only load path only. */
int desktop_mode(const char *name, int previous)
{
    int next;
    if (!strcmp(name, "prog/title.bin") && (previous == 0 || previous == 2 || previous == 4))
        next = title();
    else if (previous == 1 && (!strcmp(name, "prog/free.bin") || !strcmp(name, "prog/ending.bin")))
        next = view_state();
    else {
        fprintf(stderr, "Unsupported desktop mode %s after %d\n", name, previous);
        func_00106BD0();
        next = 0;
    }
    session.screen = TRANSITION;
    return next;
}

int desktop_begin_frame(void)
{
    if (!pump_frame(&session))
        return 0;
    desktop_input_step();
    return 1;
}

void desktop_end_frame(void)
{
    session.frame = D_001D3A38;
    if (draw_frame)
        draw_frame(&session);
}

void desktop_run(const char *card, int (*pump)(const DesktopSession *),
                 void (*draw)(const DesktopSession *))
{
    session = (DesktopSession){0};
    directory = card;
    pump_frame = pump;
    draw_frame = draw;
    D_001D3A38 = D_001D3A4C = D_00317BE8 = 0;
    memset(&D_00333A30, 0, sizeof(D_00333A30));
    desktop_tasks_init();
    desktop_input_init(true);
    func_00106330(1);
    hhTaskMake(func_0015C348, 1);
    func_00106950();
    desktop_input_close();
    desktop_menu_reset();
    desktop_tasks_shutdown();
}
