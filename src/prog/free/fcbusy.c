#include "common.h"
#include "im.h"
#include "shell.h"

/* Who is taken up with what (im0605.c): not too many at a time. */
extern int D_free_01FD3290[CP_MAX];

void func_free_01F3CCF0(void)
{
    func_001BD148(D_free_01FD3290, 0, sizeof(D_free_01FD3290));
}

void func_free_01F3CD18(void)
{
    func_001BD148(D_free_01FD3290, 0, sizeof(D_free_01FD3290));
}

int func_free_01F3CD40(int what)
{
    int i;
    int count = 0;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (what == D_free_01FD3290[i])
            count++;
    }
    return count;
}

void func_free_01F3CD80(int cid, int what)
{
    D_free_01FD3290[cid] = what;
}

void func_free_01F3CD98(int cid)
{
    D_free_01FD3290[cid] = 0;
}

void func_free_01F3CDB0(int id, int on)
{
    if (!on)
        func_free_01F4A238(id, 2);
    else
        func_free_01F4A238(id, 1);
}
