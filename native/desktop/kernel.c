/* Game side: the PS2 kernel, DMA and IOP calls the engine makes. There is one
 * PC thread. The few PS2 threads are contexts that run until they wait. */
#include "movie.h"
#include "platform.h"
#include "desktop_pointer.h"

typedef struct {
    int count, max, initial, waiting;
    unsigned attr, option;
} Sema;
typedef struct {
    int status;
    void (*entry)(void *);
    void *stack;
    int stack_size;
    void *gp;
    int priority;
} ThreadParam;

/* Sleeps until the next display period. Returns how many have passed. */
CROSS int desktop_vblank_wait(void);
CROSS int desktop_vblank_due(void);
CROSS void desktop_gif_send(const void *packet, int qwc);
CROSS void desktop_vif_chain(int unit, const void *tag);
CROSS void desktop_gif_chain(const void *tag);

#define fail(what) platform_fail(__FILE__, __LINE__, what)

enum { SEMAS = 32, THREADS = 4 };
static struct { Sema s; int used; } semas[SEMAS];
static struct {
    void (*entry)(void *);
    void *arg;
    int state;                  /* 0 free, 1 made, 2 ready, 3 waiting, 4 ended */
    int sema, back;             /* waits for, context that resumed it */
} threads[THREADS];
static int running = -1;

int CreateSema(const Sema *p)
{
    for (int i = 1; i < SEMAS; i++)
        if (!semas[i].used) {
            semas[i].used = 1;
            semas[i].s = *p;
            semas[i].s.count = p->initial;
            return i;
        }
    fail("semaphore table");
}

static Sema *sema(int id)
{
    if (id <= 0 || id >= SEMAS || !semas[id].used)
        fail("semaphore id");
    return &semas[id].s;
}

int DeleteSema(int id)
{
    sema(id);
    semas[id].used = 0;
    return id;
}

int ReferSemaStatus(int id, Sema *out) { *out = *sema(id); return id; }
int iReferSemaStatus(int id, Sema *out) { return ReferSemaStatus(id, out); }

static void run_threads(void)
{
    for (int i = 0; running < 0 && i < THREADS; i++) {
        if (threads[i].state == 3 && semas[threads[i].sema].s.count > 0)
            threads[i].state = 2;
        if (threads[i].state != 2)
            continue;
        running = i;
        threads[i].back = platform_context_current();
        platform_context_switch(threads[i].back, PLATFORM_THREADS + i);
        running = -1;
        i = -1;                 /* it may have woken an earlier one */
    }
}

int SignalSema(int id)
{
    Sema *s = sema(id);
    if (s->count < s->max)
        s->count++;
    run_threads();
    return id;
}

int iSignalSema(int id)
{
    Sema *s = sema(id);
    if (s->count < s->max)
        s->count++;
    return id;
}

static struct { int (*f)(int); int cause; } handlers[8];

int desktop_catching_up;

static void vblank(int periods)
{
    for (int n = 0; n < periods; n++) {
        desktop_catching_up = n > 0;
        for (int i = 0; i < 8; i++)
            if (handlers[i].f && (handlers[i].cause == 2 || handlers[i].cause == 3))
                handlers[i].f(handlers[i].cause);
    }
}

int WaitSema(int id)
{
    Sema *s = sema(id);
    while (s->count == 0) {
        if (running >= 0) {
            int self = running;
            threads[self].state = 3;
            threads[self].sema = id;
            platform_context_switch(PLATFORM_THREADS + self, threads[self].back);
        } else {
            run_threads();
            if (s->count == 0)
                vblank(desktop_vblank_wait());
        }
    }
    s->count--;
    return id;
}

static void thread_entry(void)
{
    int self = running;
    threads[self].entry(threads[self].arg);
    threads[self].state = 4;
    platform_context_switch(PLATFORM_THREADS + self, threads[self].back);
    fail("resumed a finished thread");
}

int CreateThread(const ThreadParam *p)
{
    for (int i = 0; i < THREADS; i++)
        if (!threads[i].state) {
            threads[i].state = 1;
            threads[i].entry = p->entry;
            return i + 2;
        }
    fail("thread table");
}

int StartThread(int id, void *arg)
{
    threads[id - 2].arg = arg;
    threads[id - 2].state = 2;
    platform_context_make(PLATFORM_THREADS + id - 2, thread_entry);
    run_threads();
    return id;
}

int TerminateThread(int id) { threads[id - 2].state = 4; return id; }
int DeleteThread(int id) { threads[id - 2].state = 0; return id; }
int GetThreadId(void) { return running < 0 ? 1 : running + 2; }
int ChangeThreadPriority(int id, int priority) { (void)id; return priority; }

int AddIntcHandler(int cause, int (*f)(int), int next)
{
    (void)next;
    for (int i = 0; i < 8; i++)
        if (!handlers[i].f) {
            handlers[i].f = f;
            handlers[i].cause = cause;
            return i;
        }
    fail("interrupt handler table");
}

int RemoveIntcHandler(int cause, int id) { (void)cause; handlers[id].f = 0; return 0; }
int AddDmacHandler(int channel, int (*f)(int), int next) { (void)channel; (void)f; (void)next; return 0; }
int RemoveDmacHandler(int channel, int id) { (void)channel; (void)id; return 0; }
int EnableIntc(int cause) { (void)cause; return 1; }
int DisableIntc(int cause) { (void)cause; return 1; }
int EnableDmac(int channel) { (void)channel; return 1; }
int DisableDmac(int channel) { (void)channel; return 1; }
int SetAlarm(unsigned short time, void (*f)(int, unsigned short, void *), void *arg)
{
    f(1, time, arg);
    return 1;
}
void FlushCache(int mode) { (void)mode; }
void func_0019A550(int mode) { (void)mode; }                    /* iFlushCache */
void func_0019A030(void) {}                                     /* a system call used by the video code */
void func_001A24E0(void *stack) { (void)stack; }                /* exception handler stack */
void func_001B9CE8(void) {}                                     /* static constructors: none */
int func_001BDDA0(void *env) { (void)env; return 0; }           /* setjmp */
__attribute__((noreturn)) void func_001BDDF8(void *env, int v) { (void)env; (void)v; fail("longjmp"); }

/* Transfers finish at once, so nothing has to be waited for. */
static int channels[10][32];
int *sceDmaGetChan(int channel) { return channels[channel]; }
int sceDmaSync(void *channel, int mode, int timeout) { (void)channel; (void)mode; (void)timeout; return 0; }
void sceDmaSend(int *channel, void *tag)
{
    int n = (channel - channels[0]) / 32;
    if (n == 2)
        desktop_gif_chain(tag);
    else if (n < 2)
        desktop_vif_chain(n, tag);
    else
        fail("DMA channel");
}
int sceGsSyncPath(int mode, int timeout) { (void)mode; (void)timeout; return 0; }
void sceGsResetPath(void) {}
void func_001995B0(void) {}                                     /* sceDevVif1Reset */
int func_00199790(int mode) { (void)mode; return 0; }           /* sceDmaReset */
int sceGsSyncV(int mode)
{
    (void)mode;
    vblank(desktop_vblank_wait());
    return *(volatile unsigned long long *)0x12001000 >> 13 & 1;
}

/* A movie: a picture every two display periods, until the end or the start button. The keyboard's
 * and the mouse's buttons for going on and back end it too. */
int func_00183668(void);
extern unsigned short D_00215804;
static int skipped(void) { return desktop_using() != USING_PAD && (D_00215804 & 0x60); }
void desktop_movie(unsigned lsn, unsigned size)
{
    desktop_movie_open(lsn, size);
    for (int due = 2, on = 1; on && !func_00183668() && !skipped();) {
        for (; on && due >= 2; due -= 2)
            on = desktop_movie_next();
        int passed = desktop_vblank_wait();
        vblank(passed);
        due += passed;
    }
    desktop_movie_close();
}

/* IOP start-up. */
void sceSifInitRpc(int mode) { (void)mode; }
int sceSifRebootIop(const char *image) { (void)image; return 1; }
int sceSifSyncIop(void) { return 1; }
int sceSifLoadModule(const char *name, int size, const char *args) { (void)name; (void)size; (void)args; return 1; }
void func_001A0CB8(void) {}                                     /* sceSifInitIopHeap */
int func_001A0FB8(void) { return 0x200000; }
int func_001A1028(void) { return 0x100000; }
int func_001A1098(void) { return 0x100000; }

/* Overlays. Their data starts from its first values each time, as if loaded. */
extern char desktop_ram[];
int func_title_01F00000(void);
int func_free_01F00000(void *arg);
int func_battle_01F00000(void *arg);
int func_ending_01F00000(void);
int func_mini_01F00000(void);
int func_00146FA8(const char *name, void *to);
static const char *overlay;

void desktop_overlay_load(const char *name)
{
    overlay = name;
    __builtin_memset(desktop_ram + 0x1F00000, 0, 0x100000);
    func_00146FA8(name, desktop_ram + 0x1F00000);
}

/* --then: go somewhere else than the title screen chose. */
CROSS int desktop_test_mode(int *ending);
extern int D_0038DAB8[4];               /* the chosen ending: kind, on, song, variant (src/ending.c) */
static int after_title(int mode)
{
    int ending = 0, test = mode == 1 ? 0 : desktop_test_mode(&ending);
    if (test == 4) {
        D_0038DAB8[0] = ending % 10;
        D_0038DAB8[1] = 1;
        D_0038DAB8[2] = ending % 10 == 2 || ending % 10 == 4 ? 15 : 0;
        D_0038DAB8[3] = ending / 10;
    }
    return test ? test : mode;
}

CROSS int desktop_overlay_reset(const char *name);
int desktop_overlay_run(int arg)     /* the next mode */
{
    switch (desktop_overlay_reset(overlay)) {
    case 1: return after_title(func_title_01F00000());
    case 2: return func_free_01F00000((void *)arg);
    case 3: return func_battle_01F00000((void *)arg);
    case 4: return func_ending_01F00000();
    case 5: return func_mini_01F00000();
    }
    fail(overlay);
}

/* The display is set up by hig.c. */
int sceGsResetGraph(int mode, int interlace, int video, int field) { (void)mode; (void)interlace; (void)video; (void)field; return 0; }
void sceGsPutDispEnv(void *env) { (void)env; }

/* Files on the developers' PC. */
int sceOpen(const char *name, int mode) { (void)name; (void)mode; return -1; }
int sceClose(int file) { (void)file; return -1; }
int sceRead(int file, void *out, int size) { (void)file; (void)out; (void)size; return -1; }
int sceWrite(int file, const void *data, int size) { (void)file; (void)data; (void)size; return -1; }
int sceLseek(int file, int offset, int origin) { (void)file; (void)offset; (void)origin; return -1; }
int sceIoctl(int file, int command, void *arg) { (void)file; (void)command; (void)arg; return -1; }

int scePadInit(int mode) { (void)mode; return 1; }
int scePadEnd(void) { return 1; }
int scePadPortOpen(int port, int slot, void *buffer) { (void)port; (void)slot; (void)buffer; return 1; }

/* Sound memory. The game walks this list itself to report its use (sound.c). */
typedef struct SpuBlock {
    unsigned at;                /* bit 31: free */
    int size;
    struct SpuBlock *next;
} SpuBlock;
#define SPU_FREE 0x80000000u
static SpuBlock *spu_blocks;
static int spu_block_count;

int func_001AD518(SpuBlock *blocks, int count, int reverb)
{
    __builtin_memset(blocks, 0, (count + 1) * sizeof(*blocks));
    spu_blocks = blocks;
    spu_block_count = count;
    blocks->at = 0x5010 | SPU_FREE;
    blocks->size = reverb ? 0x1FAFF0 : 0x1BAFF0;
    return 0;
}

void func_001AD618(void) { spu_blocks = 0; }

int func_001AD660(int size)
{
    size = (size + 15) & ~15;
    for (SpuBlock *b = spu_blocks; b; b = b->next) {
        if (!(b->at & SPU_FREE) || b->size < size)
            continue;
        for (int i = 1; b->size > size && i < spu_block_count; i++) {
            SpuBlock *rest = &spu_blocks[i];
            if (rest->at)
                continue;
            *rest = (SpuBlock){b->at + size, b->size - size, b->next};
            b->size = size;
            b->next = rest;
        }
        b->at &= ~SPU_FREE;
        return b->at;
    }
    return -1;
}

void func_001AD870(unsigned at)
{
    SpuBlock *last = 0;
    for (SpuBlock *b = spu_blocks; b; last = b, b = b->next) {
        if (b->at != at)
            continue;
        b->at |= SPU_FREE;
        SpuBlock *next = b->next;
        if (next && next->at & SPU_FREE) {
            b->size += next->size;
            b->next = next->next;
            *next = (SpuBlock){0};
        }
        if (last && last->at & SPU_FREE) {
            last->size += b->size;
            last->next = b->next;
            *b = (SpuBlock){0};
        }
        return;
    }
}

CROSS void desktop_sound_note(const int *arguments);
int func_001AC538(int track, int what, int id, int slot, int program, int bank, int key, int volume, int pan)
{
    int a[9];
    a[0] = track, a[1] = what, a[2] = id, a[3] = slot, a[4] = program, a[5] = bank, a[6] = key, a[7] = volume, a[8] = pan;
    desktop_sound_note(a);
    return 0;
}

/* The voice player on the IOP (adpcm.c) */
CROSS int desktop_voice(int command, int argument);
int sceSifBindRpc(int *client, unsigned id, int mode) { (void)id; (void)mode; client[9] = 1; return 0; }
int func_0019CEB8(void *client, int function, int mode, void *send, int send_size, void *reply, int reply_size,
                  void *done, void *arg)                        /* sceSifCallRpc */
{
    int status = desktop_voice(function & 0xFF, *(int *)send);
    (void)client; (void)mode; (void)send_size; (void)done; (void)arg;
    if (reply_size)
        *(int *)reply = status;
    return 0;
}
int func_0019BE00(void) { return 0; }                           /* sceSifInitIopHeap */
