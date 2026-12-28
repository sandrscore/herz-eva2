#include "common.h"
#include "desktop_place.h"
#include "battle.h"
#include "desktop_pointer.h"

void func_battle_01F05510(int a, BtWork *work)
{
    func_battle_01F065F0();
    func_battle_01F05558(D_battle_01F63440, work, a);
    func_battle_01F06670();
}

void func_battle_01F05558(BtEnv *env, BtWork *work, int c)
{
    void *r;
    func_battle_01F0C5A8(env, 3);
    func_battle_01F0C600(env, work);
    r = &env->x11C;
    func_battle_01F066F0(env, work);
    func_battle_01F0E118(env);
    func_battle_01F0E338(env);
    func_battle_01F0C8B0(env, 1);
    func_battle_01F58A90(0x3C);
    while (1) {
        hhTaskTrans();
        if (func_battle_01F3E848() != 0) {
            func_battle_01F0ADD0(r, 0);
            if (func_battle_01F05678(c) != 0) {
                break;
            }
            func_battle_01F0ADD0(r, 1);
        }
        func_battle_01F0CC70(env);
        func_battle_01F0FA20(env);
        func_battle_01F0FE48(env);
        func_battle_01F0DA80(env);
        func_battle_01F0AA60(r, env);
    }
    func_battle_01F58AD0(0x3C);
    func_battle_01F0E468(env);
    func_battle_01F0C800(env);
    hhTaskSleep(8U);
}

int func_battle_01F05678(int a)
{
    return func_001615B0((char **) D_battle_01F5AB30) == 0;
}

void func_battle_01F056A0(BtWork *work)
{
    BtMissi4Info2 local;

    *(BtWork * *) &local.x1C = work;
    func_battle_01F05710(&local);
    while (1) {
        hhTaskTrans();
        DESKTOP_NEXT();
        if (func_battle_01F3E770(0x2026) != 0) {
            break;
        }
        if (func_battle_01F3E770(0x4043) != 0) {
            func_0010FBB0(0x3E);
        }
    }
    func_0010FBB0(0x3D);
    func_battle_01F058E0((BtMissi4Info2 *) &local);
}

void func_battle_01F05710(BtMissi4Info *self)
{
    struct Ms { int x0; short n; short x6; int x8[3]; int a[3]; int b[3]; } *f = (struct Ms *) self->x1C;
    struct Mi { int x0, x4, x8; HHObject *o[3]; int x18, x1C; } *s = (struct Mi *) self;
    HHObject *o;
    int i, w;
    s->x0 = hhFileArchiveLoad("btl/missio.har");
    func_001433A8("work->entry_num:%d\n", f->n);
    for (i = 0; i < f->n; i++) {
        o = func_battle_01F05B68(f->a[i], f->b[i]);
        btObjPosSet(o, ((short (*)[2]) D_battle_01F5AB40)[i][0], ((short (*)[2]) D_battle_01F5AB40)[i][1]);
        s->o[i] = o;
    }
    s->x4 = func_0014B898(D_battle_01F64170, 0, 0, 0x34);
    PLACE(BAR);
    s->x8 = func_0014B898("rslt_bg.hpt", 0, 0, 0x3E);
    PLACE(MIDDLE);
    func_0016A3D8(s->x4, 1, 2, s->x8, 0x34);
    func_battle_01F58B18();
    func_0016A9D8();
    func_battle_01F05990(self, 0x1E);
    w = func_battle_01F55E88(0x17, 1);
    func_battle_01F55EE8(w, 0, 0x16C, 0x34);
    ((void (*)(int, int)) func_0014CC18)(w, 2);
    func_0014C6B0(w, "%1iエヴァ配置確認へ");
    s->x18 = w;
}

void func_battle_01F058E0(BtMissi4Info2 *self)
{
    BtRefInfo3 *info;
    HHObject *obj;
    int i;

    info = self->x1C;
    func_battle_01F55ED0(self->x18);
    func_battle_01F05A90(self, 0x1E);
    func_0016AA48();
    func_0016A4C8();
    func_0014B988(self->x4);
    func_0014B988(self->x8);
    for (i = 0; i < info->x4; i++) {
        obj = (&self->xC)[i];
        func_battle_01F05F00(obj);
    }
    func_00114F88(self->x0);
}

void func_battle_01F05990(BtMissi4Info *self, int b2)
{
    int i, j;
    BtMissi4Info *p = (void *) self->x1C;
    for (i = 0; i <= b2; i++) {
        hhTaskTrans();
        for (j = 0; j < *(short *) ((char *) p + 4); j++) {
            BtCell *a = (BtCell *) D_battle_01F5AB40;
            BtCell *b = (BtCell *) D_battle_01F5AB50;
            int *c = &self->xC;
            int *q = c + j;
            func_battle_01F05F30(*q, func_0014FAF8(a[j].x0, b[j].x0, i, b2));
            func_battle_01F05F18(*q, 1);
        }
    }
}

void func_battle_01F05A90(BtMissi4Info2 *self, int b)
{
    int *l = (int *) self->x1C;
    int i, j, n, c;
    for (i = 0; i <= b; i++) {
        hhTaskTrans();
        n = func_0014FAA0(0x80, 0, i, b);
        c = n | (n << 8) | (n << 16) | (n << 24);
        for (j = 0; j < ((short *) l)[2]; j++) {
            func_battle_01F05F50(((int *) &self->xC)[j], c);
        }
    }
}

static inline void posXy(HHObject *o, int x, int y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
static inline float txtW(HHObject *o)
{
    return func_battle_01F57518(o);
}
static inline HHObject *mkEqu(int id, HHObject *b)
{
    HHObject *e;
    if (id != 0) {
        e = (HHObject *) func_battle_01F573A0(0x34, (int) D_battle_01F64190, func_battle_01F54280(id));
        func_battle_01F59368(e, b);
        posXy(e, 238, 8);
    } else {
        e = NULL;
    }
    return e;
}
HHObject *func_battle_01F05B68(int arg0, int arg1)
{
    HHObject *g, *a, *b, *c, *d, *e, *f;
    int n;
    int y, x;
    float fy;
    func_001433A8("pilot_create(cid:%s,equ:%s)\n", func_battle_01F560E0(arg0), func_battle_01F41710(arg1));
    g = (HHObject *) hhPrimCreate(0x34);
    a = (HHObject *) func_battle_01F573A0(0x34, func_battle_01F05F68(arg0), 0);
    btObjScaleSet(a, 1.0f, 1.0f, 1.0f);
    func_001214E0(a, g);
    b = (HHObject *) func_battle_01F573A0(0x34, (int) D_battle_01F641A0, 0);
    func_001214E0(b, g);
    y = func_battle_01F57538(a) + 6.0f - func_battle_01F57538(b);
    posXy(b, 0, y);
    c = (HHObject *) func_battle_01F573A0(0x34, (int) D_battle_01F64180, func_battle_01F54208(arg0));
    func_001214E0(c, g);
    posXy(c, (int) txtW(a) + 8, 4);
    d = (HHObject *) func_battle_01F573A0(0x34, (int) D_battle_01F64120, func_battle_01F544F8(func_0015CD38(arg0)));
    func_001214E0(d, b);
    y = -func_battle_01F57538(d);
    posXy(d, 238, y - 4);
    e = mkEqu(arg1, b);
    n = func_battle_01F04F68(arg0);
    switch (n) {
    case 2:
    case 3:
        f = (HHObject *) func_battle_01F573A0(0x34, (int) D_battle_01F64160, func_battle_01F54480(n));
        func_001214E0(f, c);
        posXy(f, 4, func_battle_01F57538(c) + 4);
        break;
    default:
        func_001051D0("btmissi4.c", 0x134, "0");
    case 1:
        f = NULL;
        break;
    }
    hhObjectGroupMasterSet(a, g);
    hhObjectGroupMasterSet(b, g);
    hhObjectGroupMasterSet(c, g);
    hhObjectGroupMasterSet(d, g);
    if (e != NULL) {
        hhObjectGroupMasterSet(e, g);
    }
    if (f != NULL) {
        hhObjectGroupMasterSet(f, g);
    }
    return g;
}

void func_battle_01F05F00(HHObject *obj)
{
    hhObjectDestroy(obj);
}

void func_battle_01F05F18(HHObject *obj, int b)
{
    func_001213D8(obj, b);
}

void func_battle_01F05F30(HHObject *obj, int b)
{
    obj->flags |= 0x440000;
    obj->pos[0] = (float) b;
}

void func_battle_01F05F50(int a, int b)
{
    func_battle_01F593A0((HHObject *) a, b);
}

char *func_battle_01F05F68(int a)
{
    switch (a) {
    default:
    case 1:
        return "face_01p.hpt";
    case 2:
        return "face_02p.hpt";
    case 3:
        return "face_03p.hpt";
    case 13:
        return "face_13p.hpt";
    case 15:
        return "face_15p.hpt";
    }
}

int func_battle_01F05FE0(BtWork *work)
{
    if (func_battle_01F42A60((int) work) != 0) {
        return 0;
    }
    if (D_001D3914 == 1) {
        func_battle_01F450A0(work);
        func_battle_01F41F58("作戦伝達画面");
    }
    if (func_battle_01F449A0() == 0xF) {
        return 0;
    }
    func_battle_01F589F0();
    return func_battle_01F06070(work);
}

int func_battle_01F06070(BtWork *work)
{
    BtMissi4Info3 info;
    int r;
    func_battle_01F061C0(&info, work);
    func_battle_01F58B18();
    func_battle_01F20138(work);
    func_battle_01F056A0(work);
    func_battle_01F58B38();
    func_battle_01F05510((int) &info, work);
    r = func_battle_01F18F50(work);
    if (r != 0) {
        btFlagOn((char *) &work->x0, 0);
        btFlagOff((char *) &work->x0, 2);
        btFlagOn((char *) &work->x2, 3);
    }
    func_battle_01F062B8((void *) &info);
    if (r == 0) {
        func_battle_01F29488(work);
    }
    return r;
}

int func_battle_01F06120(BtWork *work)
{
    BtMissi4Info3 local;
    int r;
    if (func_battle_01F42A60((int) work) != 0) {
        return 0;
    }
    if (D_001D3914 == 1) {
        func_battle_01F450A0(work);
        func_battle_01F41F58("作戦伝達画面");
    }
    if (func_battle_01F06218(&local, work) == 0) {
        return 0;
    }
    func_battle_01F589F0();
    func_battle_01F061C0(&local, work);
    r = func_battle_01F18F50(work);
    func_battle_01F062B8((void *) &local);
    return r;
}

void func_battle_01F061C0(BtMissi4Info3 *self, BtWork *work)
{
    self->x10 = work;
    self->x4 = func_battle_01F590B0();
    func_battle_01F06218(self, work);
    self->x0 = hhFileArchiveLoad("btl/brief.har");
}

int func_battle_01F06218(BtMissi4Info3 *self, BtWork *work)
{
    int i;
    self->xC = 0;
    self->x8 = 0;
    for (i = 0; i < work->x4; i++) {
        if (func_00166C40(work->x14[i]) != 0) {
            self->xC++;
        } else {
            self->x8++;
        }
    }
    return self->x8;
}

void func_battle_01F062B8(int *p)
{
    func_00114F88(*p);
}

void func_battle_01F062D0(void)
{
    BtWork *w = D_battle_01F632C0;
    int who = func_00159D20();
    if (func_001680F8(func_00159D20()) != 0) {
        func_00159D30(1, "btMissionTest");
    }
    func_battle_01F44D08(w);
    func_battle_01F085C8(w);
    func_battle_01F0A8A0(w);
    func_battle_01F08C80(w);
    func_battle_01F06070(w);
    func_battle_01F44EC8(w);
    func_00159D30(who, "btMissionTest");
}
