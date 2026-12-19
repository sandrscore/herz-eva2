#include "common.h"
#include "free.h"

/* freedbgm.c: how long parts of a frame take. */
#define T0_COUNT (*(volatile unsigned int *)0x10000000)

enum { FREEDBGPROFILE_SLOT_BEGIN, FREEDBGPROFILE_SLOT_MAX = 16 };

typedef struct Profile {
    int start;                      /* < 0: not running */
    int time;
    int calls;
    const char *name;
    int total;                      /* +0x10 of the frames before */
    int frames;
} Profile;

extern Profile D_free_01FB62A8[FREEDBGPROFILE_SLOT_MAX];

void func_free_01F2FC40(void)
{
    int i;

    for (i = 0; i < FREEDBGPROFILE_SLOT_MAX; i++) {
        D_free_01FB62A8[i].start = -1;
        D_free_01FB62A8[i].time = 0;
        D_free_01FB62A8[i].name = "";
        D_free_01FB62A8[i].calls = 0;
        D_free_01FB62A8[i].total = 0;
        D_free_01FB62A8[i].frames = 0;
    }
}

void func_free_01F2FC88(void)
{
    func_free_01F2FCA0();
}

void func_free_01F2FCA0(void)
{
    int i;

    for (i = 0; i < FREEDBGPROFILE_SLOT_MAX; i++) {
        D_free_01FB62A8[i].start = -1;
        D_free_01FB62A8[i].total += D_free_01FB62A8[i].time;
        D_free_01FB62A8[i].frames++;
        D_free_01FB62A8[i].time = 0;
        D_free_01FB62A8[i].name = "";
        D_free_01FB62A8[i].calls = 0;
    }
}

#define CHECK_SLOT(line) \
    ASSERT_AT("freedbgm.c", line, (slot >= FREEDBGPROFILE_SLOT_BEGIN) && (slot < FREEDBGPROFILE_SLOT_MAX))

void func_free_01F2FD00(int slot, const char *name)
{
    CHECK_SLOT(89);
    if (D_free_01FB62A8[slot].start < 0) {
        D_free_01FB62A8[slot].name = name ? name : "";
        D_free_01FB62A8[slot].start = T0_COUNT;
    }
}

void func_free_01F2FD98(int slot)
{
    CHECK_SLOT(110);
    if (D_free_01FB62A8[slot].start >= 0) {
        D_free_01FB62A8[slot].time += T0_COUNT - D_free_01FB62A8[slot].start;
        D_free_01FB62A8[slot].start = -1;
        D_free_01FB62A8[slot].calls++;
    }
}

int func_free_01F2FE38(int slot)
{
    CHECK_SLOT(131);
    return D_free_01FB62A8[slot].time;
}

const char *func_free_01F2FE90(int slot)
{
    CHECK_SLOT(144);
    return D_free_01FB62A8[slot].name;
}

int func_free_01F2FEE8(int slot)
{
    CHECK_SLOT(157);
    return D_free_01FB62A8[slot].calls;
}

/* The average of a frame. */
int func_free_01F2FF40(int slot)
{
    int ave = 0;

    if (D_free_01FB62A8[slot].frames > 0)
        ave = D_free_01FB62A8[slot].total / D_free_01FB62A8[slot].frames;
    return ave;
}
