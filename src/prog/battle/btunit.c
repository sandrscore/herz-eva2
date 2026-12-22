#include "common.h"
#include "battle.h"

void func_battle_01F36490(void)
{
    HHObject *ret_15;
    BtUnit *unit;
    int n;

    n = 0x1FF;
    func_battle_01F40170(D_battle_01F91680);
    D_battle_01F91694 = NULL;
    unit = D_battle_01F7B680;
    do {
        n -= 1;
        func_battle_01F37000(unit);
        unit += 1;
    } while (n >= 0);
    ret_15 = hhObjectCreate();
    D_battle_01F91698 = ret_15;
}

void func_battle_01F36500(void)
{
    hhObjectDestroy((HHObject *) D_battle_01F91698);
}

void func_battle_01F36520(BtUnit *unit)
{
    BtUnit *unit2;
    BtUnit *unit3;

    unit3 = unit;
    if (unit3 != NULL) {
        do {
            unit2 = unit3->x0;
            func_battle_01F36CC8(unit3);
            unit3 = unit2;
        } while (unit3 != NULL);
    }
}

__asm__(".align 3");

BtUnit *func_battle_01F36558(int a, int b)
{
    struct Ut { int x0; int x4; void *x8; int xC; unsigned char x10; } *d;
    BtUnit *u;
    d = (struct Ut *) func_battle_01F3FD58(a, D_battle_01F616A0, 0x244, 0x14);
    u = func_battle_01F36F90();
    u->x60.x = 0.0f;
    u->x60.y = 0.0f;
    u->x60.z = 0.0f;
    func_001BD148(u->flag, 0, 8);
    u->x4 = a;
    u->x8 = b;
    u->x84 = (void (*)(BtUnit *, BtEnv *)) d->x8;
    *(int *) &u->x88 = d->xC;
    *(int *) &u->xC = 0;
    u->x10 = 0;
    u->x2E = d->x10;
    func_battle_01F37018(u, (void *) d, b);
    switch (d->x4) {
    default:
        func_001051D0("btunit.c", 0xCC, "0");
    case 0:
        func_battle_01F369F8(u);
        break;
    case 1:
        func_battle_01F36908(u);
        break;
    case 6:
        func_battle_01F368A8(u);
        break;
    case 3:
        func_battle_01F36848(u);
        break;
    case 5:
        func_battle_01F367F0(u);
        break;
    case 2:
        func_battle_01F367A8(u);
        break;
    case 4:
        func_battle_01F36758(u);
        break;
    case 7:
        func_battle_01F36998(u);
        break;
    case 8:
        func_battle_01F36700(u);
        break;
    }
    switch (d->x4) {
    case 0:
    case 1:
    case 7:
        func_battle_01F37658(u);
        break;
    }
    return u;
}

static inline int kindOf(BtUnit *u)
{
    int id = u->x4;
    return u->x8 == 0 ? id : 0x122;
}
static inline int kindOf2(int id, int b)
{
    if (b != 0) {
        return 0x122;
    }
    return id;
}
void func_battle_01F36700(BtUnit *arg0)
{
    int id;
    *(int *) &arg0->x4C = 0x10000;
    arg0->x44 = 0.064999994f;
    func_battle_01F36F48(arg0);
    id = arg0->x4;
    arg0->x80 = func_battle_01F470D8(arg0->x8 != 0 ? 0x122 : id, 0);
}

void func_battle_01F36758(BtUnit *unit)
{
    unit->x44 = 0.064999994f;
    unit->x4C = 0x10000;
    func_battle_01F36F48(unit);
    unit->x80 = func_battle_01F470D8(unit->x4, 0);
}

void func_battle_01F367A8(BtUnit *unit)
{
    btFlagOn(unit->flag, 17);
    btFlagOn(unit->flag, 6);
    unit->x60.y = -0.2f;
    func_battle_01F36F48(unit);
}

void func_battle_01F367F0(BtUnit *unit)
{
    btFlagOn(unit->flag, 17);
    unit->x60.y = -0.2f;
    unit->xC = 0;
    func_battle_01F36F48(unit);
    unit->x80 = func_battle_01F470D8(unit->x4, 0);
}

void func_battle_01F36848(BtUnit *unit)
{
    btFlagOn(unit->flag, 17);
    btFlagOn(unit->flag, 15);
    unit->x28 = 0x64;
    func_battle_01F36F48(unit);
    unit->x80 = func_battle_01F470D8(unit->x4, 0);
}

void func_battle_01F368A8(BtUnit *unit)
{
    btFlagOn(unit->flag, 17);
    btFlagOn(unit->flag, 15);
    unit->x28 = 0x64;
    func_battle_01F36F48(unit);
    unit->x80 = func_battle_01F470D8(unit->x4, 0);
}

void func_battle_01F36908(BtUnit *unit)
{
    if (unit->x4 == 0xF) {
        btFlagOn(unit->flag, 17);
    }
    btFlagOn(unit->flag, 1);
    if (unit->x4 == 0xF) {
        unit->x2F = (char) (unsigned char) unit->x8;
        unit->x8 = 0;
    }
    unit->x7C = D_battle_01F91680;
    func_battle_01F36F48(unit);
    unit->x80 = func_battle_01F470D8(unit->x4, (int) unit->x2F);
    unit->x98 = func_battle_01F49AA0(unit);
}

void func_battle_01F36998(BtUnit *unit)
{
    btFlagOn(unit->flag, 1);
    unit->x7C = D_battle_01F91680;
    func_battle_01F36F48(unit);
    unit->x80 = func_battle_01F470D8(unit->x4, (int) unit->x2F);
    unit->x98 = func_battle_01F49AA0(unit);
}

void func_battle_01F369F8(BtUnit *unit)
{
    btFlagOn(unit->flag, 17);
    btFlagOn(unit->flag, 3);
    btFlagOn(unit->flag, 15);
    unit->xC = func_0015CCC0(unit->x4);
    func_00152ED8(unit->xC);
    if (unit->x8 != 0) {
        unit->x10 = func_0015CCC0(unit->x8);
        func_00152ED8(unit->x10);
    }
    func_battle_01F3C7C0(unit);
    unit->x7C = func_battle_01F36B48(unit->x4);
    unit->x9C = func_battle_01F50820(unit);
    unit->xA0 = func_battle_01F4F790(unit);
    if (func_battle_01F44B80() != 0) {
        func_battle_01F35BC0(unit);
    } else if (func_battle_01F44BA8() == 0) {
        unit->x1E = func_0015D170(unit->x4);
    }
    func_battle_01F36F48(unit);
    if (unit->x8 == 0) {
        unit->x80 = func_battle_01F470D8(unit->x4, 0);
    } else {
        unit->x80 = func_battle_01F470D8(0x22, 0);
    }
    unit->x98 = func_battle_01F49AA0(unit);
    if (unit->x4 == 2 && func_00164CA0(0xA25) != 0) {
        btFlagOn(unit->flag, 12);
        unit->x2C = 3;
    }
}

BtUnit *func_battle_01F36B48(int a)
{
    return (void *) ((char *) func_0015CE38(a) + 8);
}

void func_battle_01F36B68(void)
{

}

void func_battle_01F36B70(BtUnit *unit)
{
    int n, k;
    BtWork *w;
    if (btFlagGet(unit->flag, 3) && func_battle_01F44BA8() == 0 && func_battle_01F35C28(unit) == 0) {
        func_001433A8("stamina:%d now:%d\n", unit->x1E, unit->x20);
        func_battle_01F3E390(unit);
        n = unit->x1E - unit->x20;
        if (n < 0) {
            n = 0;
        }
        k = func_battle_01F58DC0(unit->x4, n);
        if (unit->xAC != NULL) {
            w = unit->xAC->x208;
            func_battle_01F453E8(w, unit->x4, n, k);
            func_battle_01F45328(w, n);
        }
    }
    if (unit->xA8 != NULL) {
        func_battle_01F31910((BtSimulaInfo *) unit->xA8);
        unit->xA8 = NULL;
    }
    if (unit->xA0 != NULL) {
        func_battle_01F4F820((int) unit->xA0);
        unit->xA0 = NULL;
    }
    if (unit->x98 != NULL) {
        func_battle_01F49B38(unit->x98);
        unit->x98 = NULL;
    }
    if (unit->x80 != NULL) {
        func_battle_01F47188((BtCable *) unit->x80);
        unit->x80 = NULL;
    }
    if (unit->x9C != NULL) {
        func_battle_01F50978(unit->x9C);
        unit->x9C = NULL;
    }
    if (unit->xA4 != NULL) {
        func_battle_01F52E20(unit->xA4);
        unit->xA4 = NULL;
    }
}

void func_battle_01F36CC8(BtUnit *unit)
{
    func_battle_01F36B70(unit);
    func_battle_01F37000(unit);
}

void func_battle_01F36CF0(BtUnit *unit, int b)
{
    btFlagSet(unit->flag, 0, b);
    if (unit->x80 != NULL) {
        func_battle_01F476B0(unit->x80, b);
    }
    if (unit->x9C != NULL) {
        func_battle_01F50990(unit->x9C, b);
    }
    if (unit->xA4 != NULL) {
        func_battle_01F53020(unit->xA4, b);
    }
}

void func_battle_01F36D90(BtUnit *unit, int b)
{
    BtUobj *uobj;

    uobj = unit->x80;
    if (uobj != NULL) {
        func_battle_01F477A0(uobj, (HHObject *) b);
    }
}

int func_battle_01F36DC0(BtUnit *unit)
{
    BtUobj *uobj;

    uobj = unit->x80;
    if (uobj != NULL) {
        return func_battle_01F47890(uobj);
    }
    return 0x80808080;
}

void func_battle_01F36DF8(BtUnit *unit, int b)
{
    BtCable *cable;
    BtCable *cable2;
    BtUobj *uobj;

    uobj = unit->x80;
    if (uobj != NULL) {
        func_battle_01F47950(uobj, b);
    }
    cable = unit->x9C;
    if (cable != NULL) {
        func_battle_01F509F0(cable, b);
    }
    cable2 = unit->xA4;
    if (cable2 != NULL) {
        func_battle_01F53058(cable2, b);
    }
}

void func_battle_01F36E70(BtUnit *unit, int b, int c)
{
    BtUobj *uobj;

    uobj = unit->x80;
    unit->x60.x = (float) b * 0.1f;
    unit->x60.z = (float) c * 0.1f;
    if (uobj != NULL) {
        func_battle_01F47638(uobj, (int) &unit->x60);
    }
}

void func_battle_01F36ED8(BtUnit *unit, BtPos *pos)
{
    BtUobj *uobj;

    uobj = unit->x80;
    unit->x60.x = pos->x;
    unit->x60.z = pos->z;
    if (uobj != NULL) {
        func_battle_01F47638(uobj, (int) &unit->x60);
    }
}

void func_battle_01F36F28(BtUnit *unit, int b)
{
    int n;

    n = b & 0xFFFF;
    unit->x70 = n;
    func_battle_01F47670(unit->x80, n);
}

void func_battle_01F36F48(BtUnit *unit)
{
    unit->x20 = unit->x1E;
    unit->x90 = 0;
    unit->x38 = unit->x30;
    unit->x2A = 0;
    unit->x24 = unit->x22;
    unit->x48 = unit->x44;
    unit->x94 = 0;
    *(int *) &unit->x50 = *(int *) &unit->x4C;
    btFlagOn(unit->flag, 2);
    btFlagOn(unit->flag, 7);
}

BtUnit *func_battle_01F36F90(void)
{
    BtUnit *u;
    if (D_battle_01F91694 == NULL) {
        func_001051D0("btunit.c", 0x293, "free!=NULL");
    }
    u = D_battle_01F91694;
    D_battle_01F91694 = u->x0;
    func_001BD148(u, 0, 0xB0);
    return u;
}

void func_battle_01F37000(BtUnit *unit)
{
    unit->x0 = D_battle_01F91694;
    D_battle_01F91694 = unit;
}

void func_battle_01F37018(BtUnit *unit, BtUnitData *data, int c)
{
    char b[32];
    int id;
    char *p = b;
    id = data->x0;
    switch (data->x4) {
    case 0:
        if (func_battle_01F44B80() != 0) {
            p = (char *) D_battle_01F7B660;
            func_battle_01F35B08((void *) p, data->x0, c);
            goto end;
        }
        break;
    case 8:
        id = 0x20;
        break;
    }
    func_battle_01F41B40(&id, func_battle_01F44990());
    func_0010CF78(p, func_0015CDC8(id), 0x20);
    func_battle_01F371F0((void *) p, data);
end:
    func_battle_01F37100(unit, (void *) p);
}

static inline int btDeg(int a)
{
    return a * 65536 / 360;
}
void func_battle_01F37100(BtUnit *arg0, UnitData *arg1)
{
    arg0->x1E = arg1->x0;
    func_battle_01F379F0(arg0, arg1->x0, arg1->x4);
    arg0->x28 = (int) (arg1->x8 * 100.0f);
    arg0->x22 = arg1->xC;
    arg0->x3C = *(int *) &arg1->x10 * 0.1f / 12.5f;
    arg0->x44 = *(int *) &arg1->x14 * 0.1f / 12.5f / 60.0f;
    arg0->x4C = btDeg(arg1->x18) / 60;
}

void func_battle_01F371F0(UnitData *p, BtUnitData *data)
{
    int n;
    int n2;

    if (data->x4 == 1) {
        n = func_battle_01F44958();
        n2 = func_battle_01F44990();
        p->x0 = func_battle_01F417B8(data->x0, n, n2);
        p->x8 = func_battle_01F418F8(data->x0, n, n2);
        p->x14 = func_battle_01F41A38(data->x0, n, n2);
    }
}

void func_battle_01F37288(BtUnit *unit, int b)
{
    int buf[4];

    buf[0] = unit->x70;
    func_00152638(buf, b, *(int *)&unit->x50);
    func_battle_01F36F28(unit, buf[0]);
}

void func_battle_01F372C8(BtUnit *unit, int b)
{
    unit->x90 = b;
    unit->x92 = 0;
}

int func_battle_01F372D8(BtUnit *unit)
{
    short n;

    n = unit->x90;
    if (n == 0) {
        return 0;
    }
    if (unit->x92 < n) {
        unit->x92 = (unsigned short) unit->x92 + 1;
        return 1;
    }
    unit->x90 = 0;
    return 2;
}

void func_battle_01F37318(BtUnit *unit)
{
    float f = (float) *(short *) ((char *) unit + 0x92) / (float) *(short *) ((char *) unit + 0x90);
    if (unit->x80 != NULL) {
        func_battle_01F48FD8((BtUobj *) &unit->x80->x30, f);
        func_battle_01F49020((BtUobj *) &unit->x80->x30, 1);
    }
}

void func_battle_01F37390(BtUnit *unit, int b)
{
    unit->x94 = b;
    unit->x96 = 0;
}

int func_battle_01F373A0(BtUnit *unit)
{
    short n;

    n = unit->x94;
    if (n == 0) {
        return 0;
    }
    if (unit->x96 < n) {
        unit->x96 = (unsigned short) unit->x96 + 1;
        return 1;
    }
    unit->x94 = 0;
    return 2;
}

void func_battle_01F373E0(BtUnitInfo *self)
{
    float f = (float) *(short *) ((char *) self + 0x96) / (float) *(short *) ((char *) self + 0x94);
    if (self->x80 != NULL) {
        func_battle_01F49008((BtUobj *) &self->x80->x30, f);
        func_battle_01F49058((BtUobj *) &self->x80->x30, 1);
    }
}

void func_battle_01F37458(BtUnit *unit, BtEnv *env)
{
    int dir;
    float len;
    int n, a, b;
    BtUnit *u;
    if (!(((unsigned short *) unit->x80)[1] & 4)) {
        return;
    }
    a = 0;
    btFlagOff(unit->flag, 14);
    n = 0;
    for (u = env->x80; u != NULL; u = u->x0) {
        if (u == unit) {
            continue;
        }
        if (!(((unsigned short *) u->x80)[1] & 4)) {
            continue;
        }
        func_battle_01F40518(&unit->x60, &u->x60, &dir, &len);
        if (len < 0.8f) {
            if (len < 0.0049999997f) {
                n = 1;
            }
            a += dir;
            btFlagOn(unit->flag, 14);
        }
    }
    if (btFlagGet(unit->flag, 14)) {
        b = a + 0x8000;
        if (n != 0) {
            b += unit->x2F * 0xAAA;
        }
        func_battle_01F48D78((BtUobj *) &unit->x80->x30, b);
    } else {
        func_battle_01F48D78((BtUobj *) &unit->x80->x30, unit->x70 + 0x8000);
    }
}

void func_battle_01F375B8(BtUnit *unit, int b)
{
    unit->x84 = b;
}

void func_battle_01F375C0(BtUnit *unit, BtUnitInfo3 *self)
{
    unit->x74 = self;
    func_battle_01F474D0(unit->x80, self);
}

void func_battle_01F375E0(BtUnit *unit, BtUnitInfo4 *self)
{
    unit->x78 = self;
    func_battle_01F47578(unit->x80, self);
}

int func_battle_01F37600(BtUnit *unit)
{
    BtEnv *env;
    BtUnit *unit2;

    env = unit->xAC;
    unit2 = env->xA0;
    if (unit2 == NULL) {
        return 0;
    }
    if (func_battle_01F40318(&unit->x60, &unit2->x60) < env->xF0) {
        return 1;
    }
    return 0;
}

static inline int btTurnDeg(int a)
{
    return a * 360 / 65536;
}
void func_battle_01F37658(BtUnit *arg0)
{
    float local;
    double m;
    func_001433A8("uid          :%d(%s)\n", arg0->x4, func_battle_01F566B0(arg0->x4));
    func_001433A8("pilot        :%d(%s)\n", arg0->xC, func_0015B9A8(arg0->xC));
    func_001433A8("stamina      :%d\n", arg0->x1E);
    func_001433A8("n_stamina    :%d\n", arg0->x20);
    func_001433A8("hayflick     :%g\n", arg0->x30 / 65536.0f);
    func_001433A8("hayflick_add :%g\n", arg0->x34 / 65536.0f);
    func_001433A8("atf          :%d\n", arg0->x22);
    func_001433A8("atfrange     :%g\n", arg0->x3C);
    func_001433A8("synchro      :%d\n", arg0->x28);
    local = arg0->x44;
    m = local * 12.5f / 0.1f;
    func_001433A8("speed        :%g(%g Meter)\n", local, m);
    func_001433A8("rotate       :%d(%d Degree)\n", arg0->x4C, btTurnDeg(arg0->x4C));
}

void func_battle_01F37808(BtUnitInfo4 *self)
{
    while (1) {
        hhTaskTrans();
        if (func_battle_01F3E770(0xFF) != 0) {
            break;
        }
        func_001137C8(2, 2, "%s", func_0015BD80(self->x4));
        func_001137C8(2, 3, "atf:%d", self->x22);
        func_001137C8(2, 4, "synchoro:%d", self->x28);
    }
}

void func_battle_01F378B0(BtUnit *unit, int b)
{
    BtUobj *uobj;

    uobj = unit->x80;
    if (uobj != NULL) {
        func_battle_01F48290(uobj, b);
    }
}

int func_battle_01F378E0(BtEvaInfo *self)
{
    return self->x20 + self->x32 + self->x2A;
}

void func_battle_01F378F8(BtUnit *unit)
{
    if (btFlagGet(unit->flag, 1)) {
        func_battle_01F36D90(unit, 0x80808080);
    }
    func_battle_01F36CF0(unit, 1);
}

void func_battle_01F37940(BtUnit *unit, int b)
{
    BtUobj *uobj;

    if (b != 0) {
        btFlagOn(unit->flag, 47);
    } else {
        btFlagOff(unit->flag, 47);
    }
    func_battle_01F484F8(unit->x80, b);
    if (b != 0) {
        uobj = unit->x98;
        if (uobj != NULL) {
            func_battle_01F49CD0(uobj, 0);
        }
        func_battle_01F48290(unit->x80, 0x78);
        return;
    }
    func_battle_01F48290(unit->x80, -1);
}

void func_battle_01F379E0(BtUnit *unit)
{
    unit->x20 = (short) (unsigned short) unit->x1E;
}

void func_battle_01F379F0(BtUnit *unit, int b, float f)
{
    int n;

    n = (int) ((float) (b << 0x10) * f);
    unit->x30 = n;
    unit->x34 = n / 300;
    unit->x38 = n;
}

void func_battle_01F37A30(BtUnit *unit)
{
    BtUobj *uobj;

    func_battle_01F372C8(unit, 0);
    uobj = unit->x80;
    if (uobj != NULL) {
        func_battle_01F48600(uobj);
    }
}

void func_battle_01F37A78(BtUnit *unit)
{
    BtUobj *uobj;

    btFlagOn(unit->flag, 7);
    func_battle_01F37390(unit, 0);
    uobj = unit->x80;
    if (uobj != NULL) {
        func_battle_01F49058((BtUobj *) &uobj->x30, 0);
    }
}

int func_battle_01F37AD0(BtUnit *unit)
{
    UnitData *ptr;

    if (btFlagGet(unit->flag, 3) && (func_battle_01F44B80() != 0)) {
        ptr = D_battle_01F7B660;
    } else {
        ptr = func_0015CDC8(unit->x4);
    }
    return (int) ((ptr->x4 * 100.0f) + 0.5f);
}
