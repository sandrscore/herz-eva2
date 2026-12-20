#include "common.h"
#include "fmmap.h"

extern HHObject *D_free_01FD9BA8[PID_MAX], *D_free_01FD9BF0[PID_MAX], *D_free_01FD9C34;
extern struct ShadowLight {
    int map, id;
} D_free_01F8B360[4];

void func_free_01F60850(void)
{
    int i;
    D_free_01FD9C34 = func_001171F8(func_free_01F60988, NULL, NULL);
    hhObjectUpdatePrioSet(D_free_01FD9C34, 193);
    for (i = PID_BEGIN; i < PID_MAX; i++) {
        D_free_01FD9BA8[i] = NULL;
        D_free_01FD9BF0[i] = NULL;
    }
}

void func_free_01F608C8(void)
{
    int i;
    if (D_free_01FD9C34) {
        func_001172A0(D_free_01FD9C34);
        D_free_01FD9C34 = NULL;
    }
    for (i = PID_BEGIN; i < PID_MAX; i++) {
        if (D_free_01FD9BA8[i]) {
            hhObjectDestroy(D_free_01FD9BA8[i]);
            D_free_01FD9BA8[i] = NULL;
        }
        if (D_free_01FD9BF0[i]) {
            hhObjectDestroy(D_free_01FD9BF0[i]);
            D_free_01FD9BF0[i] = NULL;
        }
    }
}

void func_free_01F60988(HHObject *self, void *work)
{
    func_free_01F609A8();
    func_free_01F610A8();
}

void func_free_01F609A8(void)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        if (func_free_01F62730(cid) && !D_free_01FD9BA8[cid])
            func_free_01F60A50(cid);
        else if (!func_free_01F62730(cid) && D_free_01FD9BA8[cid])
            func_free_01F60C98(cid);
        if (D_free_01FD9BA8[cid])
            func_free_01F60CF8(cid);
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmape19", func_free_01F60A50);

void func_free_01F60C98(int cid)
{
    hhObjectDestroy(D_free_01FD9BA8[cid]);
    hhObjectDestroy(D_free_01FD9BF0[cid]);
    D_free_01FD9BA8[cid] = NULL;
    D_free_01FD9BF0[cid] = NULL;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmape19", func_free_01F60CF8);

void func_free_01F610A8(void)
{
    int i;
    for (i = 0; i < 4; i++)
        func_free_01F6AB00(D_free_01F8B360[i].id, func_free_01F5CF98(D_free_01F8B360[i].map, 0) * 128 / 1000);
}
