#include "common.h"
#include "battle.h"

void func_battle_01F07AE0(BtWork *work)
{
    BtVirtuaInfo info;

    if (D_001D3914 != 0) {
        func_battle_01F41F58("非プレイ戦闘");
    }
    info.x0 = func_battle_01F3FD58(func_battle_01F449A0(), D_battle_01F5AB80, 0xB4, 0xC);
    func_battle_01F085C8(work);
    func_battle_01F29488(work);
    if ((func_battle_01F59020(func_00159D20()) != 0) && (func_battle_01F570B8(func_00159D20(), work) == 0)) {
        func_battle_01F0A748(work);
    }
    func_battle_01F07BA0(work, &info);
    func_battle_01F2B038(work);
}

void func_battle_01F07BA0(BtWork *work, BtVirtuaInfo *self)
{
    BtUnitData *d = (BtUnitData *) self->x0;
    int s1, s2, n, i, k, r, e, q;
    s1 = func_battle_01F07FB8(work, d);
    if (s1 >= 0x8000) {
        func_001051D0("btvirtua.c", 0x9F, "str1<0x8000");
    }
    s2 = func_battle_01F07F88(d);
    if (s2 >= 0x8000) {
        func_001051D0("btvirtua.c", 0xA0, "str2<0x8000");
    }
    n = s1 * s1 * (func_00152690(10, 10) + 50) / 100 - s2 * s2;
    func_001433A8("味方戦力:%d , 敵戦力:%d , 判定:%d(%s)\n", s1, s2, n, n > 0 ? "勝利" : "敗北");
    if (n > 0) {
        n = sqrtf(n);
    } else {
        q = func_battle_01F080B8((BtVirtuaInfo2 *) work, d);
        n = 0;
        if (q == 0) {
            if (!(((int *) d)[2] & 4)) {
                *(int *) &work->xD4 = 3;
                return;
            }
        } else {
            func_battle_01F45370(work, q, 0);
        }
    }
    *(int *) &work->xD4 = 1;
    e = s1 - n;
    *(int *) &self->x4 = func_00152BC8(work->x14[0]);
    if (e >= 0) {
        k = func_battle_01F081C8(work, d);
        for (i = 0; i < work->x4; i++) {
            r = func_battle_01F08280(work->x8[i], e, k);
            func_battle_01F453E8(work, work->x8[i], r, func_battle_01F58DC0(work->x8[i], r));
            func_battle_01F29EE0(work->x14[i], r);
        }
        if (((int *) d)[2] & 1) {
            *(int *) &work->xC8 = func_battle_01F08280(0x11, e, k);
        }
        if (((int *) d)[2] & 2) {
            r = func_battle_01F08280(0x1F, e, k);
            *(int *) &work->xCC = r;
            func_battle_01F084E0(work, r);
        }
        func_battle_01F45328(work, e);
    }
    if (((int *) d)[2] & 4) {
        func_battle_01F136E0();
    }
    if (((int *) d)[0] == 0x1C) {
        func_battle_01F29EA0(work);
    }
    if (((int *) d)[0] == 0x1D) {
        if (*(int *) &self->x4 >= 0x46) {
            func_battle_01F29670();
            func_00164C18(0xA00, 1);
        } else {
            func_battle_01F296A8();
            btFlagOn((char *) work + 2, 7);
            func_battle_01F57260(0xF);
        }
    }
}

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
