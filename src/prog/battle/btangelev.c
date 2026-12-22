#include "common.h"
#include "battle.h"

void func_battle_01F2BF10(BtWork *work)
{
    func_battle_01F58B18();
    func_battle_01F2BF40(work);
    func_battle_01F58B38();
}

void func_battle_01F2BF40(BtWork *work)
{
    struct { BtAngelevInfo14 a; char pad[0x80 - sizeof(BtAngelevInfo14)]; } ss;
#define s ss.a
    if (D_001D3914 == 1 && !(D_001DC368 & 0x1000)) {
        func_battle_01F41F58("使徒出現イベント", 1);
    }
    if (func_battle_01F44BA8() != 0) {
        func_battle_01F2C278(&s, (int) work);
    } else {
        if (func_battle_01F44BE8() != 0) {
            if (func_battle_01F42A20() != 0) {
                return;
            }
            func_battle_01F2C228();
        }
        switch (func_battle_01F449A0()) {
        case 11:
        case 23:
        case 30:
            return;
        case 6:
        default:
            func_battle_01F2C270((BtAngelevInfo *) &s, (int) work);
            break;
        case 7:
            func_battle_01F2C288((BtAngelevInfo3 *) &s, (int) work);
            break;
        case 8:
            func_battle_01F2C298((BtAngelevInfo4 *) &s, (int) work);
            break;
        case 9:
            func_battle_01F2C2A8((BtAngelevInfo5 *) &s, work);
            break;
        case 10:
            func_battle_01F2C368((BtAngelevInfo6 *) &s, (int) work);
            break;
        case 12:
            func_battle_01F2C378((BtAngelevInfo7 *) &s, (int) work);
            break;
        case 13:
            func_battle_01F2C388((BtAngelevInfo8 *) &s, (int) work);
            break;
        case 29:
            func_battle_01F2C398((BtAngelevInfo9 *) &s, (int) work);
            break;
        case 24:
            func_battle_01F2C3A8((BtAngelevInfo10 *) &s, (int) work);
            break;
        case 25:
            func_battle_01F2C3B8((BtAngelevInfo11 *) &s, (int) work);
            break;
        case 27:
            func_battle_01F2C3C8((BtAngelevInfo12 *) &s, (int) work);
            break;
        case 28:
            func_battle_01F2C3D8((BtAngelevInfo13 *) &s, (int) work);
            break;
        }
    }
    if (func_battle_01F42A20() == 0) {
        s.x2C = func_battle_01F44958() + 2;
        s.x34 = func_battle_01F2C168((int) work);
        s.x38 = 15 - func_battle_01F2C1C8((int) work);
        func_battle_01F2C3E8((int) &s);
    }
}

int func_battle_01F2C168(int a)
{
    int n;
    int n2;

    n = (int) ((func_battle_01F4E370((BtWork *) a) / 3.2f) + 0.5f);
    n2 = (n < 0) ? 0 : n;
    return (n2 >= 8) ? 7 : n2;
}

int func_battle_01F2C1C8(int a)
{
    int n;
    int n2;

    n = (int) ((func_battle_01F4E3A0((BtWork *) a) / 2.7999998f) + 0.5f);
    n2 = (n < 0) ? 0 : n;
    return (n2 >= 0xF) ? 0xE : n2;
}

void func_battle_01F2C228(void)
{
    Event ev;

    if (func_00167FA0(4) != 0) {
        func_battle_01F15F58();
        ev.x4 = 0x10;
        func_battle_01F2C400(&ev, 0x100);
        func_battle_01F15FC0();
    }
}

void func_battle_01F2C270(BtAngelevInfo *self, int b)
{
    self->x4 = 0;
}

void func_battle_01F2C278(BtAngelevInfo2 *self, int b)
{
    self->x4 = 0xF;
}

void func_battle_01F2C288(BtAngelevInfo3 *self, int b)
{
    self->x4 = 1;
}

void func_battle_01F2C298(BtAngelevInfo4 *self, int b)
{
    self->x4 = 2;
}

void func_battle_01F2C2A8(BtAngelevInfo5 *self, BtWork *work)
{
    int n;
    int n2;

    self->x4 = 3;
    if (func_battle_01F08AE0(NULL) < 2) {
        n2 = 0xC;
        work->xD4 = 3;
        self->x10 = n2;
        return;
    }
    func_battle_01F085C8(work);
    n = func_00152BC8(work->x14[0]);
    if (((int) (n + func_00152BC8(work->x14[1])) / 2) < 0x1E) {
        work->xD4 = 3;
        self->x10 = 0xD;
        return;
    }
    self->x24 = work->x14[0];
    self->x10 = 0xB;
    self->x28 = work->x14[1];
}

void func_battle_01F2C368(BtAngelevInfo6 *self, int b)
{
    self->x4 = 4;
}

void func_battle_01F2C378(BtAngelevInfo7 *self, int b)
{
    self->x4 = 5;
}

void func_battle_01F2C388(BtAngelevInfo8 *self, int b)
{
    self->x4 = 6;
}

void func_battle_01F2C398(BtAngelevInfo9 *self, int b)
{
    self->x4 = 7;
}

void func_battle_01F2C3A8(BtAngelevInfo10 *self, int b)
{
    self->x4 = 9;
}

void func_battle_01F2C3B8(BtAngelevInfo11 *self, int b)
{
    self->x4 = 0xA;
}

void func_battle_01F2C3C8(BtAngelevInfo12 *self, int b)
{
    self->x4 = 0xB;
}

void func_battle_01F2C3D8(BtAngelevInfo13 *self, int b)
{
    self->x4 = 0xC;
}

void func_battle_01F2C3E8(int a)
{
    func_battle_01F2C400((BtEvent1Info *) a, 0x70);
}

void func_battle_01F2C400(Event *ev, int b)
{
    int arg[20];
    int out[8];
    BtEnv *e = D_battle_01F63440;
    BtWork *w = D_battle_01F632C0;
    func_00182E78((GmEventArg *) arg, 0);
    ev->x0 = 6;
    ev->xC = (int) arg;
    e->x208 = w;
    func_battle_01F20268(&e->x22C, e);
    func_battle_01F20288((BtEnv *) &e->x22C, b);
    ev->x4C = (int) func_battle_01F202B8;
    ev->x50 = &e->x22C;
    func_battle_01F58F68(ev, out);
    func_battle_01F20280((int) &e->x22C);
}

enum E1 { E1a, E1b };
struct Ev { int id; int kind; };
struct Dv { int x0; int x4; char pad[0x18]; int x20; int x24, x28, x2C, x30, x34, x38; char pad2[0x44]; };
struct EvT { struct Ev e[12]; };
void func_battle_01F2C4B0(void)
{
    struct Dv v;
    int m;
    int cur = 0;
    int i, k;
    struct Ev *e;
    v.x2C = 3;
    *(float *) &v.x34 = 0.0f;
    *(enum E1 *) &v.x38 = 1;
    v.x24 = 1;
    v.x28 = 2;
loop:
    m = func_0014DAB0(0x4000, 0x4000, 0xA, 8, -1);
    for (i = 0; i < 0xC; i++) {
        func_0014DD50(m, "%s", func_battle_01F566B0(((struct Ev *) D_battle_01F611A8)[i].id));
    }
    cur = func_0014DDF8(m, cur);
    func_0014DC50(m);
    if (cur >= 0) {
        ((void (*)(void *)) func_battle_01F2C5B8)(&v);
        v.x4 = ((struct EvT *) D_battle_01F611A8)->e[cur].kind;
        ((void (*)(void *)) func_battle_01F2C3E8)(&v);
        goto loop;
    }
}

void func_battle_01F2C5B8(BtAngelevInfo14 *self)
{
    int cur = 0;
    int m = func_0014DAB0(0x4000, 0x4000, 0xC, 5, -1);
    while (1) {
        func_0014E3C0(m);
        func_0014DD50(m, "エリア１:%s", func_battle_01F56DE8(self->x34));
        func_0014DD50(m, "エリア２:%s", func_001527C8(self->x38));
        func_0014DD50(m, "使徒番号:%d", self->x2C);
        func_0014DD50(m, "パイロット１:%s", func_battle_01F560E0(self->x24));
        func_0014DD50(m, "パイロット２:%s", func_battle_01F560E0(self->x28));
        cur = func_0014DDF8(m, cur);
        if (cur < 0) {
            break;
        }
        switch (cur) {
        case 0:
            if (++self->x34 >= 8) {
                self->x34 = 0;
            }
            break;
        case 1:
            if (++self->x38 >= 16) {
                self->x38 = 1;
            }
            break;
        case 2:
            if (++self->x2C >= 20) {
                self->x2C = 3;
            }
            break;
        case 3:
            self->x24 = func_battle_01F43150(self->x24);
            break;
        case 4:
            self->x28 = func_battle_01F43150(self->x28);
            break;
        }
    }
    func_0014DC50(m);
}
