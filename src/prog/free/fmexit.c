#include "common.h"
#include "fmmap.h"

extern HHTask *D_001D838C;

int func_free_01F4AF90(int cid)
{
    return func_free_01F4AFE0(cid);
}

int func_free_01F4AFA8(int cid)
{
    return func_free_01F4AFE0(cid);
}

static inline void finish_move(int cid)
{
    fmAutoMoveDone(cid, 0);
}

void func_free_01F4AFC0(int cid)
{
    finish_move(cid);
    return;
}

int func_free_01F4AFE0(int cid)
{
    int (*choose)(int) = D_001D838C ? func_free_01F4B0A0 : func_free_01F4B020;
    return choose(cid);
}

/* Leave by the other exit when the previous map is one of the neighbours. */
int func_free_01F4B020(int cid)
{
    int prev = fmCharaPrevMap(cid);
    int map = func_free_01F4D128(cid);
    int a = func_free_01F43C18(cid, map, 0);
    int b = func_free_01F43C18(cid, map, 1);
    int next = prev == a ? b : 0;
    return prev == b ? a : next;
}

int func_free_01F4B0A0(int cid)
{
    return func_free_01F4B020(cid);
}

int func_free_01F4B0B8(int cid)
{
    return 0;
}
