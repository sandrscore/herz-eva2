#include "common.h"
#include "im.h"

/* The item (by its place among a person's things) an event is about. */
typedef struct PresentWork {
    int sno;                        /* -1: none */
    int unk4;
} PresentWork;

extern PresentWork D_free_01FD3438;

void func_free_01F3D828(void)
{
}

void func_free_01F3D830(void)
{
    func_001BD148(&D_free_01FD3438, 0, sizeof(D_free_01FD3438));
    D_free_01FD3438.sno = -1;
}

void func_free_01F3D870(void)
{
}

int func_free_01F3D878(void)
{
    return D_free_01FD3438.sno;
}

void func_free_01F3D888(int sno)
{
    D_free_01FD3438.sno = sno;
}

/* Uses an item; some are used up. */
void func_free_01F3D898(int cid, int sno)
{
    int ino = func_00166838(cid, sno);

    func_001661B8(cid, sno);
    if (func_001653B0(ino, 4))
        func_00165EC8(cid, sno);
}

int func_free_01F3D910(int cid, int sno)
{
    int ino = func_00166838(cid, sno);
    int r = func_001661E8(cid, sno);

    if (func_001653B0(ino, 4))
        func_00165EC8(cid, sno);
    return r;
}

void func_free_01F3D988(int cid, int sno)
{
    func_00165EC8(cid, sno);
}
