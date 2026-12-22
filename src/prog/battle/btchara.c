#include "common.h"
#include "battle.h"

int func_battle_01F56FA0(int a, int b)
{
    int n2;

    n2 = func_0014DAB0(0, 0, a, b, -1);
    func_0014E4A0(n2);
    return n2;
}

void func_battle_01F56FE8(int a)
{
    func_0014DC50(a);
}

void func_battle_01F57000(int a, int b, int c, int d)
{
    func_0014E900(a, b, c);
    func_0014E300(a, d);
    func_0014E438(a);
}

void func_battle_01F57040(int a, int b)
{
    if (b != 0) {
        func_0014E438(a);
        return;
    }
    func_0014E4A0(a);
}

int func_battle_01F57068(int cid)
{
    int n;
    if (!(cid >= PID_BEGIN && cid <= PID_MAX)) {
        func_001051D0("btchara.c", 0x2B, "cid>=PID_BEGIN && cid<=PID_MAX");
    }
    n = cid - 1;
    return ((char *) &D_battle_01F64418)[n];
}

int func_battle_01F570B8(int a, BtWork *work)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (work->x14[i] == a) {
            return 1;
        }
    }
    return 0;
}

int func_battle_01F57100(int a)
{
    return (unsigned int) (a - 1) >= 0x10U;
}

void func_battle_01F57110(void)
{
    int n;
    int i;

    for (i = 1; i < 0x11; i += 1) {
        func_00152ED8(i);
    }
}

void func_battle_01F57150(void)
{
    int n;
    int i;

    for (i = 1; i < 0x11; i += 1) {
        n = i;
        (D_battle_01FE5C08 + 1)[i - 1] = func_00153A88(n);
    }
}

void func_battle_01F571A0(void)
{
    int i;
    for (i = 1; i < 17; i++) {
        func_00153BA0(i, D_battle_01FE5C08[i]);
    }
}

void func_battle_01F571F8(void)
{
    func_battle_01F57150();
    D_battle_01FE5C4C = func_00167EE0();
}

void func_battle_01F57228(void)
{
    func_battle_01F571A0();
    func_00167F00(D_battle_01FE5C4C);
}

void func_battle_01F57250(int a)
{
    D_battle_01FE5C4C = a;
}

void func_battle_01F57260(int a)
{
    func_00166BA0(a, 4);
    func_00166BE8(a, 1);
    func_00166D10(a);
}

int func_battle_01F57298(int a)
{
    if (a == 3 && func_00182DB8(a) != 0) {
        return 1;
    }
    return 0;
}

int func_battle_01F572C8(int a)
{
    int n2;

    n2 = 0;
    if (func_00166B80(a) == 3) {
        n2 = func_00166BC8(a) == 2;
    }
    return n2;
}

void func_battle_01F57310(int a)
{
    if (func_001680F8(a) == 0) {
        func_001433A8("btCharaReturnFromGiveUp(cid:%s)\n", func_battle_01F560E0(a));
        func_001433A8("cidがパイロットではありません\n");
    }
    func_00166BA0(a, 1);
    func_00166BE8(a, 0);
}
