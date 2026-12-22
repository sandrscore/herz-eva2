/* The sound driver's calls (IOP memory, SPU memory and libsk). Data is kept in
 * two blocks with the PS2's sizes. Nothing is played yet. */
#include "platform.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef struct { unsigned data, addr, size, mode; } Transfer;
enum { IOP_SIZE = 0x200000, SPU_SIZE = 0x200000, BLOCKS = 64 };

static unsigned char iop[IOP_SIZE], spu[SPU_SIZE];

/* First-fit areas with addresses in the order they are free. */
typedef struct { unsigned start, end, step; struct { unsigned at, size; } used[BLOCKS]; int count; } Area;
static Area iop_area = {.start = 0x100000, .end = IOP_SIZE, .step = 0x100};

static int take(Area *a, unsigned size)
{
    unsigned at = a->start;
    int i = 0;
    size = (size + a->step - 1) / a->step * a->step;
    for (; i < a->count && a->used[i].at - at < size; i++)
        at = a->used[i].at + a->used[i].size;
    if (at + size > a->end || a->count == BLOCKS)
        return -1;
    memmove(&a->used[i + 1], &a->used[i], (a->count++ - i) * sizeof(a->used[0]));
    a->used[i].at = at, a->used[i].size = size;
    return at;
}

static int give(Area *a, unsigned at)
{
    for (int i = 0; i < a->count; i++)
        if (a->used[i].at == at) {
            memmove(&a->used[i], &a->used[i + 1], (--a->count - i) * sizeof(a->used[0]));
            return 0;
        }
    return -1;
}

CROSS int sceSifAllocSysMemory(int type, int size, int addr) { (void)type; (void)addr; int at = take(&iop_area, size); return at < 0 ? 0 : at; }
CROSS int sceSifFreeSysMemory(int addr) { return give(&iop_area, addr); }
CROSS int sceSifAllocIopHeap(int size) { return sceSifAllocSysMemory(0, size, 0); }
CROSS int sceSifFreeIopHeap(int addr) { return give(&iop_area, addr); }

CROSS int sceSifSetDma(const Transfer *t, int count)
{
    for (int i = 0; i < count; i++)
        if (t[i].addr < IOP_SIZE && t[i].size <= IOP_SIZE - t[i].addr)
            memcpy(iop + t[i].addr, (const void *)(uintptr_t)t[i].data, t[i].size);
    return 1;
}
CROSS int sceSifDmaStat(int id) { (void)id; return -1; }

/* Copy from IOP to SPU memory. Returns the size, as the driver does. */
CROSS int func_001ABB58(int channel, unsigned from, unsigned to, unsigned size)
{
    (void)channel;
    if (from < IOP_SIZE && size <= IOP_SIZE - from && to < SPU_SIZE && size <= SPU_SIZE - to)
        memcpy(spu + to, iop + from, size);
    return size;
}

#define SILENT(name) CROSS int name(void) { return 0; }
SILENT(func_001ABA60) SILENT(func_001ABA68) SILENT(func_001ABA98) SILENT(func_001ABC08) SILENT(func_001ABCE0)
SILENT(func_001ABF00) SILENT(func_001ABFB0)
SILENT(func_001AC1A8) SILENT(func_001AC268) SILENT(func_001AC310) SILENT(func_001AC3E0)
SILENT(func_001AC490) SILENT(func_001AC538) SILENT(func_001AC638) SILENT(func_001AC6E8) SILENT(func_001ACE68)
SILENT(func_001AD440) SILENT(func_001AD4A8) SILENT(sceSdRemote)

/* System settings: 0x71 is stereo or mono. */
static int settings[256];
CROSS int func_001ABD88(int target, int what, int value)
{
    if (target == 0)
        settings[what & 255] = value;
    return 0;
}
CROSS int func_001ABE48(int target, int what) { return target == 0 ? settings[what & 255] : 0; }

/* Sequences: 0 plays a track, 2 stops it. */
static bool playing[128];
CROSS int func_001AC050(int track, int what)
{
    if (what == 0 || what == 2)
        playing[track & 127] = what == 0;
    return 0;
}
CROSS int func_001AC108(int track) { return playing[track & 127]; }
