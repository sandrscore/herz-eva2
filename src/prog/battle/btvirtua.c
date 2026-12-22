#include "common.h"
#include "battle.h"

void func_battle_01F07AE0(BtWork *work)
{
    BtUnitData *data;

    if (D_001D3914 != 0) {
        func_battle_01F41F58("非プレイ戦闘");
    }
    data = func_battle_01F3FD58(func_battle_01F449A0(), D_battle_01F5AB80, 0xB4, 0xC);
    func_battle_01F085C8(work);
    func_battle_01F29488(work);
    if ((func_battle_01F59020(func_00159D20()) != 0) && (func_battle_01F570B8(func_00159D20(), work) == 0)) {
        func_battle_01F0A748(work);
    }
    func_battle_01F07BA0(work, &data);
    func_battle_01F2B038(work);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btvirtua", func_battle_01F07BA0);

float func_battle_01F07EF0(BtWork *work)
{
    BtUnitData *data;
    int n;

    data = func_battle_01F3FD58(func_battle_01F449A0(), D_battle_01F5AB80, 0xB4, 0xC);
    n = func_battle_01F07FB8(work, data);
    return (float) func_battle_01F07F88(data) / (float) n;
}

int func_battle_01F07F70(int a)
{
    return func_battle_01F08070(a);
}

int func_battle_01F07F88(BtUnitData *data)
{
    int n;

    n = data->x0;
    return func_battle_01F41D48(n, func_battle_01F44958());
}

int func_battle_01F07FB8(BtWork *work, BtUnitData *data)
{
    int *ptr;
    int n;
    int n4;
    int n3;

    n3 = 0;
    n4 = 0;
    if (work->x4 > 0) {
        ptr = &work->x8;
        do {
            n = *ptr;
            ptr += 1;
            n3 += 1;
            n4 += func_battle_01F08070(n);
        } while (n3 < work->x4);
    }
    if (data->x8 & 1) {
        n4 += func_battle_01F40268(0x11);
    }
    if (data->x8 & 2) {
        n4 += func_battle_01F40268(0x1F);
    }
    return n4;
}

int func_battle_01F08070(int a)
{
    int n;

    n = func_00152BC8(func_0015CCC0(a));
    return n + func_battle_01F40268(a);
}

struct Vi { char pad[0x14]; int id[4]; };
int func_battle_01F080B8(BtVirtuaInfo2 *arg0, BtUnitData *arg1)
{
    int i;
    int v[4];
    if (arg0->x4 != 1 && func_battle_01F44C78() == 0) {
        for (i = 0; i < arg0->x4; i++) {
            v[i] = ((struct Vi *) arg0)->id[i];
        }
        func_00158AF8(1, v, arg0->x4, 4);
        func_00158B18(v, arg0->x4);
        for (i = 0; i < arg0->x4; i++) {
            if (v[i] != func_00159D20() && !(((int) arg1->x4 >> v[i]) & 1)) {
                return v[i];
            }
        }
    }
    return 0;
}

int func_battle_01F081C8(BtWork *work, BtUnitData *data)
{
    int *ptr;
    int n;
    int n4;
    int n3;

    n3 = 0;
    n4 = 0;
    if (work->x4 > 0) {
        ptr = &work->x8;
        do {
            n = *ptr;
            ptr += 1;
            n3 += 1;
            n4 += func_battle_01F082C8(n);
        } while (n3 < work->x4);
    }
    if (data->x8 & 1) {
        n4 += func_battle_01F082C8(0x11);
    }
    if (data->x8 & 2) {
        n4 += func_battle_01F082C8(0x1F);
    }
    return n4;
}

int func_battle_01F08280(int a, int b, int c)
{
    return (int) (b * func_battle_01F082C8(a)) / c;
}

int func_battle_01F082C8(int a)
{
    return func_battle_01F402C0(a);
}

void func_battle_01F082E0(short *p)
{
    int i;
    int w = func_0014C5D0(0x4000, 0x4000, 6, 4, -1);
    func_0014C6B0(w, "出撃メンバー");
    for (i = 0; i < p[2]; i++) {
        func_0014C6B0(w, "\n%s", func_battle_01F566B0(((int *) p + 2)[i]));
    }
    func_0014C7A0(w);
    func_0014C610(w);
}

struct Vd { short pad[2]; short n; short pad2; int id[42]; int dmg[6]; int un; int city; };
void func_battle_01F083A0(BtVirtuaInfo4 *arg0)
{
    int w = func_0014C5D0(0x4000, 0x4000, 0xF, 6, -1);
    int i;
    func_0014C6B0(w, "ダメージ");
    for (i = 0; i < ((struct Vd *) arg0)->n; i++) {
        func_0014C6B0(w, "\n%s :%d", func_battle_01F566B0(((struct Vd *) arg0)->id[i]), ((struct Vd *) arg0)->dmg[i]);
    }
    func_0014C6B0(w, "\n国連軍:%d", arg0->xC8);
    func_0014C6B0(w, "\n第３新東京市:%d", arg0->xCC);
    func_0014C7A0(w);
    func_0014C610(w);
}

int func_battle_01F084A0(void)
{
    return func_battle_01F3FD58(func_battle_01F449A0(), (unsigned int) D_battle_01F5AB80, 0xB4, 0xC)->x8 & 2;
}

static inline int vtRate(int n)
{
    if (n > 0x32) {
        return 10;
    }
    if (n > 0x28) {
        return 8;
    }
    if (n > 0x1E) {
        return 6;
    }
    if (n > 0x14) {
        return 4;
    }
    if (n > 10) {
        return 2;
    }
    return 0;
}
void func_battle_01F084E0(BtWork *arg0, int arg1)
{
    int n = arg1 * vtRate(func_battle_01F43F10(&arg0->xE0)) / 10;
    arg1 -= n;
    for (; n != 0; n--) {
        func_battle_01F43C70(&arg0->xE0);
    }
    for (; arg1 != 0; arg1--) {
        func_battle_01F43C70(&arg0->x104);
    }
}
