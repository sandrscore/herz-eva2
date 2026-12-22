#include "common.h"
#include "battle.h"

void func_battle_01F2B038(BtWork *work)
{
    int *t;
    int n;
    D_battle_01F79FA0 = work;
    t = (int *) func_battle_01F3FD58(func_battle_01F449A0(), (BtMiscInfo2 *) &D_battle_01F60D30, 0xC0, 0xC);
    if (work->xD4 == 1) {
        n = btFlagGet((char *) &work->x2, 1) ? 7 : 6;
    } else {
        n = 8;
    }
    if (t[0] == 0x1D && work->xD4 == 1) {
        n = btFlagGet((char *) &work->x2, 7) ? 10 : 9;
    }
    func_00110848();
    func_001382D8();
    func_battle_01F2B100(t[1], n);
}

void func_battle_01F2B100(int a, int b)
{
    Event ev;
    int out[8];
    int arg[20];
    ev.x0 = 5;
    ev.x4 = a;
    ev.x10 = b;
    func_00182E78((GmEventArg *) arg, 0);
    *(int **) &ev.xC = arg;
    ev.x2C = func_battle_01F44958() + 2;
    *(void **) &ev.x48 = func_battle_01F2B168;
    func_battle_01F58F68(&ev, out);
}

int func_battle_01F2B168(int a)
{
    if (func_00164CA0(0xA25) != 0) {
        switch (a) {
        case 2:
            return 0;
        case 36:
            a = 2;
            break;
        }
    } else if (a == 0x24) {
        return 0;
    }
    return func_battle_01F45298(D_battle_01F79FA0, a) >= 0;
}

struct Fr { int id; int a, b; };
void func_battle_01F2B1D8(void)
{
    int i;
    int sel = 0;
    int m = func_0014DAB0(0x4000, 0x4000, 0xA, 6, -1);
    for (i = 0; i < 0x10; i++) {
        func_001433A8("%d:%s\n", i, func_battle_01F566B0(((struct Fr *) &D_battle_01F60D30)[i].id));
        func_0014DD50(m, "%s", func_battle_01F566B0(((struct Fr *) &D_battle_01F60D30)[i].id));
    }
loop:
    sel = func_0014DDF8(m, sel);
    if (sel >= 0) {
        func_0014E4A0(m);
        func_battle_01F2B2E0(&((struct Fr *) &D_battle_01F60D30)[sel]);
        func_0014E438(m);
        goto loop;
    }
    func_0014DC50(m);
}

void func_battle_01F2B2E0(BtUlogInfo *self)
{
    BtWork w;
    int list[32];
    int m, i, cur;
    int n;
    D_battle_01F79FA0 = &w;
    func_battle_01F44EF8(&w);
    func_battle_01F44F58(&w, 1);
    func_00164C18(0xA25, 1);
    func_battle_01F44F58(&w, 2);
    func_battle_01F44F58(&w, 3);
    cur = 0;
    m = func_0014DAB0(0x4000, 0x4000, 0xA, 5, -1);
loop:
    func_0014E3C0(m);
    func_0014DD50(m, "○%s\n", *D_battle_01F60DF0 != 0 ? "ミサト" : "ダミさん");
    func_0014DD50(m, "○第%s使徒\n", func_001527C8(D_battle_01F60DF4));
    n = 0;
    for (i = 0; i < 32; i++) {
        if (((int) self->x8 >> i) & 1) {
            list[n] = i;
            func_0014DD50(m, "●%s\n", func_battle_01F56610(i));
            n++;
        }
    }
    cur = func_0014DDF8(m, cur);
    switch (cur) {
    case 0:
        *D_battle_01F60DF0 = !*D_battle_01F60DF0;
        goto loop;
    case 1:
        if (++D_battle_01F60DF4 >= 18) {
            D_battle_01F60DF4 = 3;
        }
        goto loop;
    }
    func_0014DC50(m);
    if (cur > 0) {
        if (*D_battle_01F60DF0 != 0) {
            func_00166BA0(4, 1);
        } else {
            func_00166BA0(4, 4);
            func_00166BE8(4, 2);
        }
        func_battle_01F44A18(D_battle_01F60DF4 - 3);
        func_battle_01F2B100(self->x4, list[cur - 2]);
    }
}
