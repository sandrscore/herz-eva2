#include "common.h"
#include "battle.h"

void func_battle_01F317B0(void)
{
    D_battle_01F7B650 = 0;
}

void func_battle_01F317C0(void)
{

}

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
BtUnitWork *func_battle_01F317C8(BtUnit *arg0)
{
    struct Uw { char pad[0x110]; void *f; char pad2[0xC]; } *w;
    int n;
    if (D_battle_01F7B650 >= 0x14) {
        func_001051D0("btunitwk.c", 0x2F, "bt_unitwork_num<btUNITWORK_SIZE");
    }
    n = D_battle_01F7B650;
    D_battle_01F7B650 = n + 1;
    w = &((struct Uw *) D_battle_01F79FD0)[n];
    if (btFlagGet(arg0->flag, 3)) {
        w->f = func_battle_01F32358;
        func_battle_01F322B0((BtUnitWork *) w, arg0);
    } else if (btFlagGet(arg0->flag, 1)) {
        w->f = func_battle_01F31A90;
        func_battle_01F31930((BtUnitWork *) w, arg0);
    } else if (btIsId(arg0, 0x11)) {
        w->f = func_battle_01F32E60;
        func_battle_01F32E08((BtUnitstInfo3 *) w, arg0);
    } else if (btIsId(arg0, 0x10)) {
        w->f = func_battle_01F113B0;
        func_battle_01F11370((BtTabrisInfo *) w, arg0);
    } else {
        func_001051D0("btunitwk.c", 0x40, "0");
    }
    return (BtUnitWork *) w;
}

void func_battle_01F31910(BtSimulaInfo *self)
{
    ((void (*)()) self->x110)(self);
}

void func_battle_01F31930(BtUnitWork *uw, BtUnit *unit)
{
    float r;
    int *m;
    uw->x0 = unit;
    func_battle_01F35DD0((BtLaughInfo *) &uw->x4, unit);
    func_battle_01F31BA8(uw);
    uw->x30 = 0;
    uw->x40.x = func_battle_01F4E3D0(unit->x60.x);
    uw->x40.y = 0.0f;
    uw->x40.z = func_battle_01F4E410(unit->x60.z);
    uw->x50 = (unsigned short) unit->x70;
    uw->x28 = 0;
    uw->x2C = 0;
    m = (int *) &unit->xAC->x60;
    uw->x70 = m[0] * 0.1f - 0.1f;
    uw->x78 = uw->x74 = m[1] * 0.1f - 0.1f;
    r = ((int *) func_0015CDC8(unit->x4))[4] * 0.1f / 12.5f;
    uw->x8C = r;
    uw->x90 = r * 1.25f;
    func_battle_01F320E0(uw, unit->x4);
    uw->xA4 = 0x3C;
    uw->xA8 = 0;
    uw->xAC = NULL;
    uw->xB8 = 0.256f;
    if (unit->x74 != NULL && unit->x74->x4 > 0.256f) {
        uw->xB8 = unit->x74->x4;
    }
    func_battle_01F32068(uw);
    uw->xD0 = func_battle_01F30790();
    uw->xD4 = func_battle_01F30FD0(unit->x2F);
}

void func_battle_01F31A90(BtUnitWork *uw)
{
    func_battle_01F35E20((int) &uw->x4);
}

void func_battle_01F31AA8(BtUnitWork *uw, BtUnit *unit)
{
    int c;
    if (uw->x2C == 0) {
        uw->x2C = func_battle_01F31E18(uw);
    }
    uw->x28++;
    func_battle_01F31BF0(uw);
    c = uw->x7D;
    if (uw->x2C != 0 || btFlagGet(unit->flag, 26) || uw->x8 != 0) {
        c = 0x80;
        uw->x2C = 0;
    }
    uw->x40 = unit->x60;
    uw->x30 = uw->x28;
    uw->x50 = (unsigned short) unit->x70;
    if (D_001DC368 & 0x80) {
        c = c < 0x40 ? 0x40 : c;
    }
    func_battle_01F36D90(unit, c | (c << 8) | (c << 16) | (c << 24));
    func_battle_01F36CF0(unit, c != 0);
}

void func_battle_01F31BA8(BtUnitWork *uw)
{
    int n;

    uw->x7C = 0;
    n = func_battle_01F41C20();
    uw->x84 = 0;
    uw->x7D = 0;
    uw->x88 = n;
    uw->x80 = (int) (n + ((unsigned int) n >> 0x1F)) >> 1;
}

static inline void setTime(BtUnitWork *w, int a, int b)
{
    w->x84 = b;
    w->x80 = a;
}
void func_battle_01F31BF0(BtUnitWork *arg0)
{
    int n;
    if (--arg0->x80 == 0) {
        *(char *) &arg0->x7C = !*(char *) &arg0->x7C;
        if (*(char *) &arg0->x7C) {
            arg0->x84 = 0x1E;
            arg0->x80 = 0x3C;
        } else {
            arg0->x84 = 0x1E;
            arg0->x80 = arg0->x88;
        }
    }
    if (arg0->x84 > 0) {
        arg0->x84--;
        n = arg0->x84 * 128 / 30;
        arg0->x7D = n;
        if (*(char *) &arg0->x7C) {
            n = 0x80 - n;
            arg0->x7D = n;
        }
    }
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline int btFrameSub(unsigned int a, unsigned int b)
{
    int d = a - b;
    if (a < b) {
        d = (long) a - (long) b + 0x100000000;
    }
    return d;
}
BtPos *func_battle_01F31C78(BtUnitWork *arg0)
{
    BtUnit *u = arg0->x0;
    float d, v, w;
    if (arg0->x54 != arg0->x28) {
        arg0->x54 = arg0->x28;
        d = u->x48 * (unsigned int) btFrameSub(arg0->x28, arg0->x30);
        if ((unsigned int) (arg0->x50 - 0x2000) >= 0x4000) {
            d = 0.0f;
        }
        w = arg0->x40.x + d * btCos(arg0->x50);
        if (w < 0.1f) {
            w = 0.1f;
        }
        if (w > arg0->x70) {
            w = arg0->x70;
        }
        arg0->x60.x = w;
        v = arg0->x40.z + d * btSin(arg0->x50);
        if (v < 0.1f) {
            v = 0.1f;
        }
        if (v > arg0->x74) {
            v = arg0->x74;
        }
        arg0->x60.z = v;
    }
    return &arg0->x60;
}

static inline int btIsKaworu(BtUnit *u)
{
    return u->x4 == 0x11;
}
int func_battle_01F31E18(BtUnitWork *arg0)
{
    BtUnit *self = arg0->x0;
    BtUnit *u;
    float d;
    for (u = self->xAC->x80; u != NULL; u = u->x0) {
        if (u == self) {
            continue;
        }
        if (btFlagGet(u->flag, 3)) {
            d = *(float *) &u->xA8->x2C;
        } else if (btIsKaworu(u)) {
            d = 0.7999999f;
        } else {
            continue;
        }
        if (func_battle_01F40318(&self->x60, &u->x60) < d) {
            return 1;
        }
    }
    return 0;
}

int func_battle_01F31EC0(BtUnitWork *uw)
{
    return 1;
}

BtUnit *func_battle_01F31EC8(BtUnitWork *uw)
{
    BtUnit *u = (BtUnit *) uw->xAC;
    if (u != NULL) {
        if (!btFlagGet(u->flag, 2) || (u->x4 == 0x15 && func_battle_01F3DF90(u) != 0)) {
            func_battle_01F31F38(uw);
            u = NULL;
        }
    }
    return u;
}

void func_battle_01F31F38(BtUnitWork *uw)
{
    uw->xAC = NULL;
    uw->xA8 = 0;
}

void func_battle_01F31F48(BtAngel *angel, int b, int c)
{
    angel->xC8 = b;
    angel->xC4 = c;
    angel->xBC = angel->xB8;
    angel->xC0 = 0;
}

void func_battle_01F31F60(BtAngel *angel, BtUnitwkInfo *self)
{
    int dir;
    float len;
    func_battle_01F40518((BtPos *) ((char *) angel->x0 + 0x60), &self->x60, &dir, &len);
    if (angel->xC4 == 2 && (unsigned int) (((dir - angel->xA0) & 0xFFFF) + 0x800) > 0x1000) {
        return;
    }
    if (angel->xBC > len) {
        angel->xBC = len;
        *(BtUnitwkInfo **) &angel->xC0 = self;
    }
}

void func_battle_01F31FF0(BtAngel *angel, BtUnitwkInfo *self)
{
    switch (self->x4) {
    case 0x16:
        if (!(angel->xC8 & 4)) {
            return;
        }
        break;
    case 0x15:
        if (self->x8C != 0) {
            return;
        }
    case 0x13:
    case 0x14:
        if (!(angel->xC8 & 8)) {
            return;
        }
        break;
    default:
        return;
    }
    func_battle_01F31F60(angel, self);
}

void func_battle_01F32068(BtUnitWork *uw)
{
    BtUnit *unit;

    unit = uw->x0;
    uw->xCC = 0;
    unit->x48 = unit->x44;
}
