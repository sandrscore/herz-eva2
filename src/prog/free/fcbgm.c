#include "common.h"
#include "im.h"

/* The music: one tune for the map, and one that an event may put over it. */
typedef struct Bgm {
    signed char playing;
    signed char loaded;
    signed char event;              /* +0x2 */
    signed char map;                /* +0x3 */
    signed char ready;              /* +0x4 */
    int flags;                      /* +0x8 */
} Bgm;

#define BGM_LOADED 1
#define BGM_PLAYING 2
#define BGM_EVENT 8                 /* the event's tune is wanted */

extern Bgm *D_free_01FD3524;
#define my D_free_01FD3524

int func_free_01F40BD8(int no)
{
    return no >= 2 && no <= 30;
}

static inline void bgm_stopped(void)
{
    func_001109B0(0x7F);
    my->flags &= ~BGM_PLAYING;
    my->playing = 0;
}

void func_free_01F40BE8(void)
{
    my = func_0014A420(sizeof(Bgm));
    func_001BD148(my, 0, sizeof(Bgm));
}

void func_free_01F40C28(void)
{
    func_free_01F40F18();
    func_0014A530(my);
}

/* An event's tune (0: back to the map's). Returns the tune that was loaded. */
int func_free_01F40C50(int no)
{
    int old;

    my->event = no;
    if (no == 0) {
        my->flags &= ~BGM_EVENT;
        old = func_free_01F40D00(my->map);
    } else if (func_free_01F40BD8(no)) {
        my->flags |= BGM_EVENT;
        old = func_free_01F40D00(no);
        my->map = old;
    } else {
        my->ready = 0;
    }
    return old;
}

/* The map's tune. */
int func_free_01F40D00(int no)
{
    Bgm *bgm = my;
    int old = 0;

    if (!(bgm->flags & BGM_EVENT)) {
        if (func_free_01F40BD8(no)) {
            old = func_free_01F40E98(no);
            func_free_01F40F80();
        } else {
            bgm->ready = 0;
        }
    } else {
        bgm->map = no;
        old = func_free_01F40E98(my->event);
        func_free_01F40F80();
    }
    return old;
}

void func_free_01F40DA0(int frames)
{
    if (func_free_01F41018()) {
        func_00110A88(frames);
        bgm_stopped();
    }
}

void func_free_01F40DF8(int frames)
{
    if (func_free_01F41018())
        func_00110AC8(0, 120);
}

void func_free_01F40E30(void)
{
    if (func_free_01F41018()) {
        while (!func_00110B78())
            hhTaskTrans();
        bgm_stopped();
    }
}

#ifdef NON_MATCHING /* two pointers swap registers (diff 5) */
int func_free_01F40E98(int no)
{
    int old = 0;

    if (no != my->loaded) {
        old = func_free_01F40F18();
        if (no) {
            func_00110600(no);
            my->loaded = no;
            my->flags |= BGM_LOADED;
        }
    }
    return old;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fcbgm", func_free_01F40E98);
#endif

int func_free_01F40F18(void)
{
    int old = -1;

    if (func_free_01F41030()) {
        Bgm *bgm;

        func_free_01F41048();
        func_00110708();
        bgm = my;
        bgm->flags &= ~BGM_LOADED;
        old = bgm->loaded;
        bgm->ready = 0;
        bgm->loaded = 0;
    }
    return old;
}

void func_free_01F40F80(void)
{
    if (func_free_01F41030()) {
        func_00110780();
        my->ready = my->playing = my->loaded;
        my->flags |= BGM_PLAYING;
    }
}

void func_free_01F40FD8(void)
{
    if (func_free_01F41030() && my->ready)
        func_free_01F40F80();
}

int func_free_01F41018(void)
{
    return my->flags & BGM_PLAYING;
}

int func_free_01F41030(void)
{
    return my->flags & BGM_LOADED;
}

void func_free_01F41048(void)
{
    if (my->flags & BGM_PLAYING) {
        func_00110848();
        bgm_stopped();
    }
}

int func_free_01F410A8(void)
{
    int no = 0;

    if (my->flags & BGM_PLAYING)
        no = my->playing;
    func_001BD148(my, 0, sizeof(Bgm));
    return no;
}
