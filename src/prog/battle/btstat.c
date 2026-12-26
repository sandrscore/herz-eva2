#include "common.h"
#include "desktop_place.h"
#include "battle.h"

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74E68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74E78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74E88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74E98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74EA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74EB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74EC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74ED8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74EE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74EF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74F08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74F18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74F28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74F38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F74F48);

void func_battle_01F49A00(void)
{
    HHTex *ret_5;
    HHTex *ret_2;
    void *ret_3;
    D_battle_01FDEEF0 = 0;
    ret_2 = func_00130BF8((char *) D_battle_01F64250, 0);
    D_battle_01FDE610 = ret_2;
#ifdef EVA2_DESKTOP
    {
        /* The disc cuts Arael's name out 10 pixels too high, half on Iruel's. */
        extern void func_00130DC8(HHTex *t, int i, int x, int y, int w, int h);
        struct { short x, y, w, h; } r;
        func_00130FC0(ret_2, (HHTexCell *) &r, 0x34);
        if (r.x == 298 && r.y == 270) {
            func_00130DC8(ret_2, 0x34, r.x, 280, r.w, r.h);
        }
    }
#endif
    ret_5 = func_00130BF8("status.hpt", 0);
    D_battle_01FDE614 = ret_5;
    ret_3 = func_battle_01F407F0((int) D_battle_01F64250);
    D_battle_01FDE618 = ret_3;
}

void func_battle_01F49A68(void)
{
    ((void (*)(int)) func_00116708)(D_battle_01FDE618);
    ((void (*)(int)) func_00130728)(D_battle_01FDE614);
    ((void (*)(int)) func_00130728)(D_battle_01FDE610);
}

struct Stat { int x[47]; };
BtUobj *func_battle_01F49AA0(BtUnit *arg0)
{
    struct Stat *s;
    if (D_battle_01FDEEF0 >= 0xC) {
        func_001051D0("btstat.c", 0xE2, "btstat_num<btSTAT_SIZE");
    }
    s = &((struct Stat *) D_battle_01FDE620)[D_battle_01FDEEF0++];
    func_battle_01F49B60((void *) s, arg0);
    return (BtUobj *) s;
}

void func_battle_01F49B38(BtUobj *uobj)
{
    if (uobj != NULL) {
        func_battle_01F49CA0(uobj);
    }
}

static inline int btStatKind(signed char *t, int k)
{
    return t[4] == k;
}
void func_battle_01F49B60(BtStat *arg0, BtUnit *arg1)
{
    typedef union { long l[2]; float f[4]; } Qw;
    Qw q;
    signed char *t;
    int x, y;
    func_001BD148(arg0, 0, 0xBC);
    arg0->xA0 = arg1;
    arg0->xA4 = 0;
    arg0->x94 = 0;
    t = (signed char *) func_battle_01F3FD58(arg1->x4, D_battle_01F63BD8, 0xC0, 0xC);
    switch (t[4]) {
    default:
        func_001051D0("btstat.c", 0x108, "0");
    case 0:
        func_battle_01F4A5E0(arg0, arg1, t);
        break;
    case 1:
        func_battle_01F4A0F0(arg0, arg1, t);
        break;
    }
    q = *(Qw *) ((char *) arg0->x4 + 0x80);
    arg0->x98 = (int) q.f[0];
    arg0->x9A = (int) q.f[1];
    arg0->x9C = arg0->x98 + (btStatKind(t, 0) ? 0x40 : -0x40);
    arg0->x9E = arg0->x9A + (btStatKind(t, 0) ? 0x40 : -0x40);
    func_0010CF78(&arg0->x54, D_battle_01F63DE0, 0x40);
}

void func_battle_01F49CA0(BtUobj *uobj)
{
    hhObjectDestroy((HHObject *) uobj->x4);
    hhObjectDestroy((HHObject *) uobj->x14);
}

void func_battle_01F49CD0(BtUobj *uobj, int b)
{
    func_001213D8((HHObject *) uobj->x4, b);
    func_001213D8((HHObject *) uobj->x14, b);
}

void func_battle_01F49D10(BtUobj *uobj, int b)
{
    func_00123280((HHObject *) uobj->x4, b);
    func_00123280((HHObject *) uobj->x14, b);
}

void func_battle_01F49D50(BtUobj *uobj)
{
    BtPos *pos;

    pos = uobj->x4;
    *(float *) ((char *) pos + 0x80) = (float) *(short *) ((char *) uobj + 0x98);
    *(float *) ((char *) pos + 0x84) = (float) *(short *) ((char *) uobj + 0x9A);
    *(int *) ((char *) pos + 0x104) = (int) (*(int *) ((char *) pos + 0x104) | 0x440000);
    func_battle_01F593A0((HHObject *) uobj->x14, 0x80808080);
    func_battle_01F49CD0(uobj, 1);
}

void func_battle_01F49DC0(BtUobj *uobj)
{
    *(short *) ((char *) uobj + 0x94) = 1;
}

int func_battle_01F49DD0(BtUobj *uobj)
{
    return *(short *) ((char *) uobj + 0x94) == 0;
}

void func_battle_01F49DE0(BtUobj *uobj)
{
    *(short *) ((char *) uobj + 0x94) = 5;
}

int func_battle_01F49DF0(BtUobj *uobj)
{
    return *(short *) ((char *) uobj + 0x94) == 0;
}

static inline int grey(int n)
{
    return n | n << 8 | n << 16 | n << 24;
}
static inline void posXyI(HHObject *o, int x, int y)
{
    btObjPosSet(o, x, y);
}
void func_battle_01F49E00(BtStat *arg0)
{
    int x, c;
    switch (arg0->x94) {
    case 0:
        break;
    case 1:
        func_battle_01F49CD0((BtUobj *) arg0, 1);
        func_battle_01F593A0(arg0->x14, 0);
        arg0->x94 = 2;
        arg0->x96 = 0;
    case 2:
        x = func_0014FAF8(arg0->x9C, arg0->x98, arg0->x96, 20);
        posXyI(arg0->x4, x, func_0014FAF8(arg0->x9E, arg0->x9A, arg0->x96, 20));
        if (++arg0->x96 <= 20) {
            break;
        }
        arg0->x96 = 0;
        arg0->x94 = 3;
    case 3:
        c = func_0014FAA0(0, 0xA0, arg0->x96, 20);
        func_battle_01F593A0(arg0->x14, grey(c));

        if (++arg0->x96 <= 20) {
            break;
        }
        arg0->x96 = 0;
        arg0->x94 = 4;
    case 4:
        c = func_0014FAA0(0xA0, 0x80, arg0->x96, 5);
        func_battle_01F593A0(arg0->x14, grey(c));

        if (++arg0->x96 <= 5) {
            break;
        }
        func_battle_01F593A0(arg0->x14, 0x80808080);
        arg0->x94 = 0;
        break;
    case 5:
        arg0->x96 = 0;
        arg0->x94 = 6;
    case 6:
        c = func_0014FAA0(0x80, 0, arg0->x96, 20);
        func_battle_01F593A0(arg0->x14, grey(c));

        if (++arg0->x96 < 20) {
            break;
        }
        arg0->x96 = 0;
        arg0->x94 = 7;
    case 7:
        x = func_0014FB68(arg0->x98, arg0->x9C, arg0->x96, 20);
        posXyI(arg0->x4, x, func_0014FB68(arg0->x9A, arg0->x9E, arg0->x96, 20));
        if (++arg0->x96 <= 20) {
            break;
        }
        arg0->x94 = 0;
        func_battle_01F49CD0((BtUobj *) arg0, 0);
        break;
    default:
        func_001051D0("btstat.c", 0x1BB, "0");
        break;
    }
}

struct Np { short x, y, ex, ey; };
static inline int bitOn(unsigned char *f, int n)
{
    return f[n / 8] & (1 << (n % 8));
}
static inline int bitIs(unsigned char *f, int n)
{
    return (f[n / 8] >> (n % 8)) & 1;
}
struct Bf { char pad[6]; unsigned char a; };
static inline int nameId(int id)
{
    if (id == 0xF) {
        return 0x3A;
    }
    return func_battle_01F548B0(func_battle_01F44958());
}
static inline int nameId2(int id)
{
    return id == 0xF ? 0x3A : func_battle_01F548B0(func_battle_01F44958());
}
void func_battle_01F4A0F0(BtStat *arg0, BtUnit *arg1, BtUnitData *arg2)
{
    struct Np p;
    int k;
    HHObject *o;
    PLACE(BAR);
    o = (HHObject *) func_battle_01F573A0(0x3E, "b_a00.hpt", 0);
    btObjPosSet(o, 0.0f, -2.0f);
    arg0->x4 = o;
    PLACE(HUD_LEFT);
    arg0->xC = (HHObject *) func_battle_01F573A0(0x3D, (int) *(char **) &arg2->x8, 0);
    func_battle_01F59368(arg0->xC, arg0->x4);
    btObjPosSet(arg0->xC, 0.0f, 0.0f);
    if (bitOn((unsigned char *) arg2 + 6, 0)) {
        arg0->x8 = (HHObject *) func_battle_01F573A0(0x3D, "b_f01.hpt", func_battle_01F44958() - 1);
        func_battle_01F59368(arg0->x8, arg0->x4);
        btObjPosSet(arg0->x8, 65.0f, (func_battle_01F57538(arg0->x4) - func_battle_01F57538(arg0->x8)) / 2);
    } else {
        arg0->x8 = NULL;
    }
    PLACE(BAR_RIGHT);
    arg0->x14 = (HHObject *) func_battle_01F573A0(0x3C, "b_status", 0);
    PLACE(MIDDLE);
    func_001214E0(arg0->x14, arg0->x4);
    btObjPosSet(arg0->x14, 0.0f, 10.0f);
    arg0->x18 = (HHObject *) func_battle_01F573A0(0x3E, "b_stat0", 0);
    func_battle_01F59368(arg0->x18, arg0->x14);
    btObjPosSet(arg0->x18, 132.0f, 8.0f);
    k = nameId(*(int *) arg2);
    arg0->x20 = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, k);
    func_battle_01F59368(arg0->x20, arg0->x14);
    btObjPosSet(arg0->x20, 404.0f, (func_battle_01F57538(arg0->x14) - func_battle_01F57538(arg0->x20)) / 2);
    if (*(int *) arg2 == 0xF) {
        arg0->x1C = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0);
        func_0012B458(arg0->x1C);
        func_0012B7A0(arg0->x1C);
        p.y = 0;
        p.x = 0;
        func_battle_01F57558(arg0->x1C, func_battle_01F54888(0), &p.x, 0x80808080);
        p.x = p.ex;
        func_battle_01F57558(arg0->x1C, func_battle_01F54888(((signed char *) arg1)[0x2F] + 1), &p.x, 0x80808080);
        func_0012B4A8(arg0->x1C);
        func_001214E0(arg0->x1C, arg0->x20);
        hhObjectGroupMasterSet(arg0->x1C, arg0->x14);
        btObjPosSet(arg0->x1C, 50.0f, 20.0f);
    } else {
        arg0->x1C = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, ((int (*)(int)) func_battle_01F548E0)(*(int *) arg2));
        func_001214E0(arg0->x1C, arg0->x20);
        hhObjectGroupMasterSet(arg0->x1C, arg0->x14);
        btObjPosSet(arg0->x1C, 50.0f, 0.0f);
    }
    arg0->x24 = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0x35);
    func_battle_01F59368(arg0->x24, arg0->x14);
    btObjPosSet(arg0->x24, 138.0f, 24.0f);
    arg0->x30 = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0x37);
    func_battle_01F59368(arg0->x30, arg0->x14);
    btObjPosSet(arg0->x30, 331.0f, 26.0f);
    arg0->x34 = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0x38);
    func_battle_01F59368(arg0->x34, arg0->x14);
    btObjPosSet(arg0->x34, 380.0f, 28.0f);
    *(HHObject **) &arg0->x3C = (HHObject *) func_battle_01F4B140(0x163, 7);
    func_battle_01F59368(*(HHObject **) &arg0->x3C, arg0->x14);
    arg0->x48 = -1;
    func_battle_01F4AB08(arg0, arg1);
    *(HHObject **) &arg0->x4C = (HHObject *) func_battle_01F4AB48(0x9C, 8);
    func_battle_01F59368(*(HHObject **) &arg0->x4C, arg0->x14);
    func_battle_01F4ABA8(arg0, arg1);
    arg0->x40 = (int) func_battle_01F4AE60;
}

struct Pa { int a, b; char *x8, *xC; short x10, x12; };
void func_battle_01F4A5E0(BtStat *arg0, BtUnit *arg1, BtUnitData *arg2)
{
    struct Np p;
    HHObject *o;
    struct Pa *e;
    int i, a, b, c;
    if (arg1->x8 != 0) {
        for (i = 0, e = (struct Pa *) D_battle_01F63D18; i < 10; i++, e++) {
            if ((e->a == arg1->x4 && e->b == arg1->x8) || (e->a == arg1->x8 && e->b == arg1->x4)) {
                goto found;
            }
        }
        func_001051D0("btstat.c", 0x258, "0");
    }
    e = NULL;
found:
    PLACE(BAR);
    arg0->x4 = (HHObject *) func_battle_01F573A0(0x3E, "b_e.hpt", 0);
    PLACE(HUD_RIGHT);
    btObjPosSet(arg0->x4, 0.0f, 0x1C2 - func_battle_01F57538(arg0->x4));
    if (e != NULL) {
        arg0->xC = (HHObject *) func_battle_01F573A0(0x3D, (int) e->x8, 0);
        func_battle_01F59368(arg0->xC, arg0->x4);
        btObjPosSet(arg0->xC, func_battle_01F57518(arg0->x4) - func_battle_01F57518(arg0->xC), 0.0f);
        arg0->x10 = (HHObject *) func_battle_01F573A0(0x3D, (int) e->xC, 0);
        func_battle_01F59368(arg0->x10, arg0->x4);
        btObjPosSet(arg0->x10, func_battle_01F57518(arg0->x4) - func_battle_01F57518(arg0->x10), 0.0f);
    } else {
        arg0->xC = (HHObject *) func_battle_01F573A0(0x3D, (int) *(char **) &arg2->x8, 0);
        func_battle_01F59368(arg0->xC, arg0->x4);
        btObjPosSet(arg0->xC, func_battle_01F57518(arg0->x4) - func_battle_01F57518(arg0->xC), 0.0f);
    }
    PLACE(BAR_LEFT);
    arg0->x14 = (HHObject *) func_battle_01F573A0(0x3C, "b_status", 1);
    PLACE(MIDDLE);
    func_001214E0(arg0->x14, arg0->x4);
    btObjPosSet(arg0->x14, 0.0f, 0.0f);
    arg0->x18 = (HHObject *) func_battle_01F573A0(0x3E, "b_stat1", 0);
    func_battle_01F59368(arg0->x18, arg0->x14);
    btObjPosSet(arg0->x18, 165.0f, 7.0f);
    if (e != NULL) {
        arg0->x1C = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0);
        func_battle_01F59368(arg0->x1C, arg0->x14);
        o = arg0->x1C;
        func_0012B458(o);
        func_0012B7A0(o);
        p.y = 0;
        p.x = 0;
        func_battle_01F57558(o, e->x10, &p.x, 0x80808080);
        p.x = p.ex;
        func_battle_01F57558(o, e->x12, &p.x, 0x80808080);
        p.x = p.ex;
        func_battle_01F57558(o, 0x10, &p.x, 0x80808080);
        func_0012B4A8(o);
        btObjPosSet(arg0->x1C, 0.0f, (func_battle_01F57538(arg0->x14) - 0x28) / 2);
    } else {
        arg0->x1C = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, func_battle_01F54980(*(int *) arg2));
        func_battle_01F59368(arg0->x1C, arg0->x14);
        btObjPosSet(arg0->x1C, 0.0f, (func_battle_01F57538(arg0->x14) - func_battle_01F57538(arg0->x1C)) / 2);
    }
    arg0->x24 = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0x35);
    func_battle_01F59368(arg0->x24, arg0->x14);
    btObjPosSet(arg0->x24, 171.0f, 25.0f);
    arg0->x28 = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0x36);
    func_battle_01F59368(arg0->x28, arg0->x14);
    btObjPosSet(arg0->x28, 90.0f, 24.0f);
    arg0->x2C = (HHObject *) func_battle_01F573A0(0x3B, D_battle_01F64250, 0x39);
    func_battle_01F59368(arg0->x2C, arg0->x14);
    btObjPosSet(arg0->x2C, 143.0f, 24.0f);
    *(HHObject **) &arg0->x38 = (HHObject *) func_battle_01F4B0D0(0x7B, 6);
    func_battle_01F59368(*(HHObject **) &arg0->x38, arg0->x14);
    arg0->x44 = -1;
    func_battle_01F4AB08(arg0, arg1);
    *(HHObject **) &arg0->x4C = (HHObject *) func_battle_01F4AB48(0xBE, 8);
    func_battle_01F59368(*(HHObject **) &arg0->x4C, arg0->x14);
    func_battle_01F4ABA8(arg0, arg1);
    arg0->x40 = (int) func_battle_01F4AF28;
}

struct Us { char pad[0x1E]; short x1E; char p2[10]; short x2A; char p3[6]; short x32; };
void func_battle_01F4AB08(BtStat *arg0, struct Us *arg1)
{
    int n = arg1->x1E + arg1->x32 + 100;
    n += arg1->x2A;
    arg0->x50 = 175.0f / n;
}

int func_battle_01F4AB48(int a, int b)
{
    HHObject *obj;

    obj = hhPrimCreate(0x3D);
    obj->flags |= 0x440000;
    obj->pos[0] = (float) a;
    obj->pos[1] = (float) b;
    return (int) obj;
}

static inline void updA(BtStat *stat, BtUnit *unit)
{
    func_battle_01F4AD08(stat, unit, (int) unit->x24, (BtStatInfo3 *) (stat + 1));
    func_battle_01F4AD88(stat, (BtStatInfo3 *) (stat + 1));
}
void func_battle_01F4ABA8(BtStat *stat, BtUnit *unit)
{
    if (!btFlagGet(&stat->x0, 0)) {
        func_battle_01F4AD08(stat, unit, (int) unit->x24, (BtStatInfo3 *) (stat + 1));
        func_battle_01F4AD88(stat, (BtStatInfo3 *) (stat + 1));
    } else {
        BtStatInfo3 sp0[1];
        func_battle_01F4AD08(stat, unit, (int) (short) unit->x26, sp0);
        func_battle_01F4AC38((BtStatInfo *) stat, (BtStatInfo2 *) sp0);
        func_battle_01F4AC38((BtStatInfo *) stat, (BtStatInfo2 *) sp0);
        func_battle_01F4AD88(stat, (BtStatInfo3 *) (stat + 1));
    }
}

void func_battle_01F4AC38(BtStatInfo *self, BtStatInfo2 *info)
{
    if (self->xB4 > info->xC) {
        self->xB4--;
    } else if (self->xB0 > info->x8) {
        self->xB0--;
    } else if (self->xAC > info->x4) {
        self->xAC--;
    } else if (self->xA8 > info->x0) {
        self->xA8--;
    } else {
        btFlagOff((char *) &self->x0, 1);
        return;
    }
    if (self->xB8 == -1) {
        self->xB8 = func_0010FBB0(0x9070);
    }
}

void func_battle_01F4AD08(BtStat *stat, BtUnit *unit, int c, BtStatInfo3 *self)
{
    union Hs { short s; };
    if (unit->x20 == 0) {
        self->xC = 0;
        self->x8 = 0;
        self->x4 = 0;
        self->x0 = 0;
        return;
    }
    self->x0 = unit->x20 * stat->x50;
    self->x4 = ((union Hs *) ((char *) unit + 0x3A))->s * stat->x50;
    self->x8 = c * stat->x50;
    self->xC = unit->x2A * stat->x50;
}

void func_battle_01F4AD88(BtStat *stat, BtStatInfo3 *self)
{
    short r[4];
    func_0012B458((HHObject *) stat->x4C);
    func_0012B7A0((HHObject *) stat->x4C);
    r[3] = 14;
    r[2] = self->x0;
    r[1] = 0;
    r[0] = 0;
    hhPrimAddGRect((HHObject *) stat->x4C, (void *) r, (void *) &stat->x54);
    r[0] = r[2];
    r[2] += self->x4;
    hhPrimAddGRect((HHObject *) stat->x4C, (void *) r, (void *) &stat->x64);
    r[0] = r[2];
    r[2] += self->x8;
    hhPrimAddGRect((HHObject *) stat->x4C, (void *) r, (void *) &stat->x74);
    r[0] = r[2];
    r[2] += self->xC;
    hhPrimAddGRect((HHObject *) stat->x4C, (void *) r, (void *) &stat->x84);
    func_0012B4A8((HHObject *) stat->x4C);
}

void func_battle_01F4AE60(BtStat *stat, int b, int c)
{
    int n;
    int n2;
    char n3;

    if (stat->xA4 == 0) {
        n2 = func_battle_01F301B8((int) stat->xA0, b, c);
        if (stat->x48 != n2) {
            stat->x48 = n2;
            goto block_3;
        }
    } else {
block_3:
        n = stat->x48;
        hhTextPrintf((HHObject *) stat->x3C, "%l%2d.%1d", n / 10, n % 10);
    }
    func_battle_01F4ABA8(stat, stat->xA0);
    func_battle_01F49E00(stat);
    n3 = stat->x0;
    if ((n3 & 1) && !(n3 & 2)) {
        stat->x0 &= ~0x1;
        func_battle_01F4B338((BtStatInfo8 *) stat);
    }
}

void func_battle_01F4AF28(BtStat *stat)
{
    char n;

    func_battle_01F4AFA8(stat, stat->xA0);
    func_battle_01F4ABA8(stat, stat->xA0);
    func_battle_01F49E00(stat);
    n = stat->x0;
    if ((n & 1) && !(btBit(n, 2)) && !(n & 4)) {
        stat->x0 &= ~0x1;
        func_battle_01F4B338((BtStatInfo8 *) stat);
    }
}

void func_battle_01F4AFA8(BtStat *stat, BtUnit *unit)
{
    if (stat->xA4 == 0) {
        if (btFlagGet(&stat->x0, 0)) {
            goto count;
        }
        if (stat->x44 == unit->x28) {
            return;
        }
        stat->x44 = unit->x28;
    }
print:
    hhTextPrintf((HHObject *) stat->x38, "%l%3d", stat->x44);
    return;
count:
    if (stat->x44 != unit->x28) {
        if (D_001D3A38 & 7) {
            return;
        }
        if (stat->x44 < unit->x28) {
            stat->x44++;
        } else {
            stat->x44--;
        }
        func_0010FBB0(0x1071);
        goto print;
    }
    btFlagOff(&stat->x0, 2);
}

typedef union { long l[2]; float f[4]; } Qwa;
static inline void posGet(HHObject *o, Qwa *q)
{
    *q = *(Qwa *) o->pos;
}
void func_battle_01F4B068(BtStatInfo4 *arg0, BtStatInfo5 *arg1)
{
    posGet((HHObject *) arg0->x4, (Qwa *) arg1);
}

void func_battle_01F4B080(BtStatInfo6 *self, BtPos *pos2)
{
    HHObject *o = (HHObject *) self->x4;
    *(BtPos *) o->pos = *pos2;
    o->flags |= 0x440000;
}

void func_battle_01F4B0B8(BtUobj *uobj)
{
    func_battle_01F4AB08((BtStat *) uobj, *(int *) ((char *) uobj + 0xA0));
}

int func_battle_01F4B0D0(int a, int b)
{
    HHObject *obj;

    obj = func_00132968((HHTextFont *) D_battle_01FDE618, 3, 1, 0x3B);
    obj->pos[0] = (float) a;
    obj->pos[1] = (float) b;
    obj->flags |= 0x440000;
    return (int) obj;
}

int func_battle_01F4B140(int a, int b)
{
    HHObject *obj;

    obj = func_00132968((HHTextFont *) D_battle_01FDE618, 4, 1, 0x3B);
    obj->pos[0] = (float) a;
    obj->pos[1] = (float) b;
    obj->flags |= 0x440000;
    return (int) obj;
}

void func_battle_01F4B1B0(BtUobj *uobj, int *p, int *p2)
{
    BtPos *pos;

    pos = uobj->x4;
    *p = (int) *(float *) ((char *) pos + 0x80);
    *p2 = (int) *(float *) ((char *) pos + 0x84);
}

void func_battle_01F4B1D8(BtUobj *uobj, int b, int c)
{
    BtPos *pos;

    pos = uobj->x4;
    *(float *) ((char *) pos + 0x80) = (float) b;
    *(float *) ((char *) pos + 0x84) = (float) c;
    *(int *) ((char *) pos + 0x104) = (int) (*(int *) ((char *) pos + 0x104) | 0x440000);
}

void func_battle_01F4B208(BtStat *stat, int b, void *p)
{
    if (b < 0 || b > 3) {
        func_001051D0("btstat.c", 0x435, "which>=btSTAT_LIFECOL0 && which<=btSTAT_LIFECOL3");
    }
    if (p == NULL) {
        p = &((BtPos *) D_battle_01F63DE0)[b];
    }
    func_0010CF78((void *) &((BtPos *) ((char *) stat + 0x54))[b], p, 0x10);
    func_battle_01F4ABA8(stat, stat->xA0);
}

void func_battle_01F4B2A0(int a, int b, void *p)
{
    if ((unsigned int) b >= 4U) {
        func_001051D0("btstat.c", 0x444, "which>=btSTAT_LIFECOL0 && which<=btSTAT_LIFECOL3");
    }
    func_0010CF78(p, a + (b * 0x10) + 0x54, 0x10);
}

void func_battle_01F4B310(BtUobj *uobj)
{
    *(int *) ((char *) uobj + 0xB8) = -1;
    *(char *) &uobj->x0 |= 7;
}

int func_battle_01F4B328(BtUobj *uobj)
{
    return !btFlagGet((char *) uobj, 0);
}

void func_battle_01F4B338(BtStatInfo8 *self)
{
    int n;

    n = self->xB8;
    if (n != -1) {
        func_0010FEE0(n);
        self->xB8 = -1;
    }
}

struct Hn { int a, b; int name; };
static inline void objXY(HHObject *o, float x, float y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
void func_battle_01F4B380(void)
{
    HHObject *o;
    int i;
    for (i = 0; i < 16; i++) {
        o = (void *) func_battle_01F573A0(0x3C, ((struct Hn *) &D_battle_01F63BD8)[i].name, 0);
        objXY(o, 100.0f, 100.0f);
        func_001213D8(o, 1);
        func_battle_01F3E7E8();
        hhObjectDestroy(o);
    }
    for (i = 0;; i++) {
        o = (void *) func_battle_01F573A0(0x3C, (int) "b_f00.hpt", i);
        objXY(o, 100.0f, 100.0f);
        func_001213D8(o, 1);
        func_battle_01F3E7E8();
        hhObjectDestroy(o);
    }
}

struct Mi { char *name; void (*fn)(void); };
static inline void miRun(struct Mi *m, int i)
{
    m[i].fn();
}
void func_battle_01F4B478(void)
{
    int i = 0;
    func_battle_01F065F0();
loop:
    i = func_0015B4F8((void *) D_battle_01F63E20, 3, 0x4000, 0x4000, i);
    if (i >= 0) {
        ((void (**)(void)) D_battle_01F63E20)[i * 2 + 1]();
        goto loop;
    }
    func_battle_01F06670();
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F75068);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F75070);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btstat", D_battle_01F75078);

void func_battle_01F4B4F0(void)
{
    int cur = 0;
    int m, n;
    func_battle_01F4BAD8(D_battle_01FDE4B0);
    D_battle_01FDE4B0->x4 = 6;
    n = func_battle_01F44958();
    D_battle_01FDE4B0->x4 = func_battle_01F449A0();
    m = func_0014DAB0(0x4000, 0x20, 0xA, 4, -1);
loop:
        func_0014E3C0(m);
        func_0014DD50(m, "●表示");
        func_0014DD50(m, "　第%d使徒", n + 2);
        func_0014DD50(m, "　%s", func_battle_01F566B0(D_battle_01FDE4B0->x4));
        func_0014DD50(m, "  %d", D_battle_01FDE4B0->x2F);
        cur = func_0014DDF8(m, cur);
        switch (cur) {
        case 0:
            func_00138758(0x80, 0xFF, 0x800000FF);
            func_0014E4A0(m);
            func_battle_01F4B8A0(D_battle_01FDE4B0);
            func_0014E438(m);
            func_00138838(0x80);
            break;
        case 1:
            if (++n >= 18) {
                n = 1;
            }
            func_battle_01F44A18(n);
            break;
        case 2:
            func_battle_01F426C8(D_battle_01F63E38, &D_battle_01FDE4B0->x4, 0x4000, 0x100);
            break;
        case 3:
            if (++D_battle_01FDE4B0->x2F >= 10) {
                D_battle_01FDE4B0->x2F = 0;
            }
            break;
        default:
            goto end;
        }
        goto loop;
end:
    func_0014DC50(m);
}

void func_battle_01F4B6E8(void)
{
    struct St { int x0, id, id2; } *s = (struct St *) D_battle_01FDE560;
    int cur = 0;
    int m;
    func_battle_01F4BAD8(D_battle_01FDE560);
    s->id = 2;
    s->id2 = 0;
    m = func_0014DAB0(0x4000, 0x20, 0xA, 3, -1);
loop:
        func_0014E3C0(m);
        func_0014DD50(m, "●表示");
        func_0014DD50(m, "　%s", func_battle_01F566B0(((struct St *) D_battle_01FDE560)->id));
        func_0014DD50(m, "　%s", func_battle_01F566B0(((struct St *) D_battle_01FDE560)->id2));
        cur = func_0014DDF8(m, cur);
        switch (cur) {
        case 0:
            func_00138758(0x80, 0xFF, 0x800000FF);
            func_0014E4A0(m);
            func_battle_01F4B8A0(D_battle_01FDE560);
            func_0014E438(m);
            func_00138838(0x80);
            goto loop;
        case 1:
            func_battle_01F426C8(D_battle_01F63E60, &((struct St *) D_battle_01FDE560)->id, 0x4000, 0x100);
            break;
        case 2:
            func_battle_01F426C8(D_battle_01F63E60, &((struct St *) D_battle_01FDE560)->id2, 0x4000, 0x100);
            break;
        default:
            goto end;
        }
        {
        struct St *t = (struct St *) D_battle_01FDE560;
        if (t->id == t->id2) {
            t->id2 = 0;
        }
        if (t->id == 0) {
            t->id = 2;
        }
        }
    goto loop;
end:
    func_0014DC50(m);
}

static inline void btStatDec(BtStat *s)
{
    s->x48--;
    s->x44--;
}
static inline void btStatInc(BtStat *s)
{
    s->x48++;
    s->x44++;
}
static inline void btStatRun(BtStat *s, BtEnv *env)
{
    ((void (*)(BtStat *, BtEnv *)) s->x40)(s, env);
}
void func_battle_01F4B8A0(BtUnit *arg0)
{
    struct { BtStat s; char pad[0x10]; } u;
    BtStat *p = &u.s;
    float f;
    func_battle_01F49B60(p, arg0);
    f = 1.0f;
    p->xA4 = 1;
    p->x44 = p->x48 = 0;
    func_battle_01F49CD0((BtUobj *) p, 1);
    while (1) {
        hhTaskTrans();
        func_001137C8(2, 0xA, "X button ... Escape");
        func_001137C8(2, 0xB, "L1,R1    ... Number Inc/Dec");
        func_001137C8(2, 0xC, "L2,R2    ... Meter Inc/Dec");
        func_001137C8(2, 0xD, "Rup button ... Frame In");
        func_001137C8(2, 0xE, "Rlf button ... Frame Out");
        if (func_battle_01F3E770(0x40) != 0) {
            break;
        }
        if (func_battle_01F3E770(0x10) != 0) {
            func_battle_01F49DC0((BtUobj *) p);
        }
        if (func_battle_01F3E770(0x80) != 0) {
            func_battle_01F49DE0((BtUobj *) p);
        }
        if (func_battle_01F3E770(4) != 0) {
            btStatDec(p);
        }
        if (func_battle_01F3E770(8) != 0) {
            btStatInc(p);
        }
        if (func_battle_01F3E7A0(1) != 0) {
            f = f * 15.0f / 16.0f;
            func_battle_01F4BB40(arg0, f);
        }
        if (func_battle_01F3E7A0(2) != 0) {
            f = f * 17.0f / 16.0f;
            if (f >= 1.0f) {
                f = 1.0f;
            }
            func_battle_01F4BB40(arg0, f);
        }
        btStatRun(p, D_battle_01F63440);
    }
    func_battle_01F49CA0((BtUobj *) p);
}

void func_battle_01F4BAD8(BtUnit *unit)
{
    int n;

    unit->x1E = 0xC8;
    unit->x30 = 0x3C0000;
    unit->x22 = 0x64;
    unit->x60.x = 0.0f;
    unit->x60.y = 0.0f;
    unit->x60.z = 0.0f;
    n = func_0010CC00(0x32);
    unit->x2F = 0;
    unit->x28 = n + 0x32;
    func_battle_01F4BB40(unit, 1.0f);
}

void func_battle_01F4BB40(BtUnit *unit, float f)
{
    unit->x38 = (int) ((float) unit->x30 * f);
    unit->x2A = (short) (int) (f * 100.0f);
    unit->x20 = (short) (int) ((float) unit->x1E * f);
    unit->x24 = (short) (int) ((float) unit->x22 * f);
}
