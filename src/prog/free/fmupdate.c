#include "common.h"
#include "fmmap.h"

/* What is kept up to date on every frame: who likes whom, and the doors that open by themselves. */
#define THINGS 0x15B

extern HHObject *D_free_01FD5534;

void func_free_01F43330(void)
{
    D_free_01FD5534 = func_001171F8((void (*)(HHObject *, void *))func_free_01F43388, NULL, NULL);
}

void func_free_01F43360(void)
{
    int end;

    func_001172A0(D_free_01FD5534);
    GM_NO_SIBCALL(end);
}

void func_free_01F43388(void)
{
    func_free_01F433A8();
    func_free_01F43420();
}

void func_free_01F433A8(void)
{
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++)
        func_free_01F72F20(i, func_00152BC8(i));
    for (i = 1; i < 6; i++)
        func_free_01F73DC8(i, func_00180300(func_00159D20(), i));
}

void func_free_01F43420(void)
{
    static int shut[14] = { 3, 1, 2, 4, 19, 21, 22, 51, 47, 111, 21, 22, 96, 53 };
    static int open[6] = { 51, 47, 21, 22, 96, 53 };
    unsigned char used[THINGS];
    Vec4 pos;
    int i, map;
    Gimmick *thing;

    func_001BD148(used, 0, sizeof(used));
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (func_free_01F62730(i)) {
            map = func_free_01F4D128(i);
            fmCharaPosGet(i, &pos);
            thing = func_free_01F6FDA0(map, &pos, i);
            if (thing)
                used[func_free_01F492E8(thing->kind)] = 1;
        }
    }
    for (i = 0; i < 14; i++) {
        int id = shut[i];

        if (!used[id] && func_free_01F48A28(id))
            func_free_01F4A2A8(id, 2, 0);
    }
    for (i = 0; i < 6; i++) {
        int id = open[i];

        if (used[id] && func_free_01F48958(id))
            func_free_01F4A2A8(id, 1, 0);
    }
}
