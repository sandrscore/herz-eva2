#include "common.h"
#include "battle.h"

void func_battle_01F20268(BtEvfunc *evf, BtEnv *env)
{
    D_battle_01F79100 = evf;
    evf->x8 = env;
    evf->x4 = 0;
}

void func_battle_01F20280(int a)
{

}

void func_battle_01F20288(BtEnv *env, int b)
{
    *(int *) env = b;
}

void func_battle_01F20290(BtEnv *env, BtUnit *unit)
{
    env->x10.x10.w = *(float *)&unit;
}

void func_battle_01F20298(BtEnv *env)
{
    func_001433A8("btEvfncExec: unknown seq:$%x\n", *(int *) env);
}

void func_battle_01F202B8(BtEnv *env)
{
    int n;

    *(int *) &env->flag[2] = 1;
    n = *(int *) &env->x0 & ~0xF;
    switch (n) {
    case 0:
        func_battle_01F20E80(env);
        break;
    case 0x10:
        func_battle_01F214A0((void *) env);
        break;
    case 0x30:
        func_battle_01F215B8(env);
        break;
    case 0x40:
        func_battle_01F217D0((void *) env);
        break;
    case 0x50:
        func_battle_01F21900((void *) env);
        break;
    case 0x60:
        func_battle_01F21AD0((void *) env);
        break;
    case 0x70:
        func_battle_01F21E10(env);
        break;
    case 0x80:
        func_battle_01F21C60(env);
        break;
    case 0x90:
        func_battle_01F21E70(env);
        break;
    case 0xa0:
        func_battle_01F21EF8((void *) env);
        break;
    case 0xb0:
        func_battle_01F22248(env);
        break;
    case 0xc0:
        func_battle_01F224C0(env);
        break;
    case 0xd0:
        func_battle_01F22650((void *) env);
        break;
    case 0xe0:
        func_battle_01F22758((void *) env);
        break;
    case 0xf0:
        func_battle_01F228B8((void *) env);
        break;
    case 0x100:
        func_battle_01F22928((int *) env);
        break;
    case 0x110:
        func_battle_01F229C8(env);
        break;
    case 0x120:
        func_battle_01F22AF0(env);
        break;
    case 0x130:
        func_battle_01F22CD8(env);
        break;
    case 0x140:
        func_battle_01F22D30((int *) env);
        break;
    case 0x150:
        func_battle_01F22E90((void *) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
    *(int *) &env->flag[2] = 0;
    *(int *) &env->x0 = (int) (*(int *) &env->x0 + 1);
}

void func_battle_01F20598(BtEnv *env, int b)
{
    int n;

    if (b > 0) {
        n = b;
        do {
            func_battle_01F0CF70(env, 1);
            func_battle_01F59200(8);
            n -= 1;
            func_battle_01F0CF70(env, 0);
            hhTaskSleep(8U);
        } while (n != 0);
    }
}

void func_battle_01F20600(void)
{
    BtEnv *env;

    env = D_battle_01F79100->x8;
    while (1) {
        func_battle_01F0CF70(env, 1);
        hhTaskSleep(8U);
        func_battle_01F0CF70(env, 0);
        hhTaskSleep(8U);
    }
}

void func_battle_01F20650(BtEvfuncInfo *self)
{
    self->x1C = hhTaskMake(func_battle_01F20600, 0xA);
}

void func_battle_01F20688(BtEvfuncInfo2 *self)
{
    hhTaskKill((HHTask *) self->x1C);
    func_battle_01F0CF70(self->x8, 0);
}

void func_battle_01F206B8(int a, int b)
{
    func_battle_01F0F5D8((BtEnv *) a, (BtPos *) b, -1, NULL, 0);
}

void func_battle_01F206D8(int a, int b)
{
    BtPos pos;

    pos = *(BtPos *) ((char *) b + 0x60);
    func_battle_01F206B8(a, (int) &pos);
}

void func_battle_01F20718(BtEnv *env, BtUnit *unit)
{
    BtPos pos;
    int n;

    n = 0x257;
    btFlagOn(unit->flag, 25);
    do {
        n -= 1;
        hhTaskTrans();
        unit->x84(unit, env);
        unit->x84(unit, env);
        unit->x84(unit, env);
        pos = unit->x60;
        func_battle_01F0D030(env, (int) &pos);
    } while (n >= 0);
    btFlagOff(unit->flag, 25);
}

void func_battle_01F207F0(BtEnv *env)
{
    BtPos pos;
    BtUnit *unit;
    BtUnit *unit2;

    unit = env->x98;
    unit2 = env->xA0;
    if (unit2 != unit) {
        if (unit2 != NULL) {
            pos = unit2->x60;
        } else {
            pos = env->x10.x20;
        }
        func_battle_01F36ED8(unit, &pos);
        func_battle_01F0CC58(env, env->x98);
    }
}

void func_battle_01F20888(BtEnv *env)
{
    BtUnit *unit;

    unit = env->x9C;
    if (unit != NULL) {
        func_battle_01F206D8((int) env, (int) unit);
        func_battle_01F0CC58(env, env->x9C);
    }
}

void func_battle_01F208D8(BtEnv *env2, int b)
{
    int n2;
    int n3;

    func_001433A8("sight_appear(env:%p,vspan:%d)\n", env2, b);
    n3 = 0;
    if (b >= 0) {
        do {
            hhTaskTrans();
            n2 = n3;
            func_battle_01F0D0B8(env2, func_0014FAA0(0, 0x70, n2, b));
            n3 += 1;
        } while (b >= n3);
    }
}

void func_battle_01F20968(BtEnv *env2, int b)
{
    int n2;
    int n3;

    func_001433A8("sight_erase(env:%p,vspan:%d)\n", env2, b);
    n3 = 0;
    if (b >= 0) {
        do {
            hhTaskTrans();
            n2 = n3;
            func_battle_01F0D0B8(env2, func_0014FAA0(0x70, 0, n2, b));
            n3 += 1;
        } while (b >= n3);
    }
}

void func_battle_01F209F8(BtEnv *env)
{
    func_battle_01F0E5F8(env, 1);
    env->x11C.x28 = env->xEC;
    func_battle_01F0E910(env, 2, 0x1E);
    func_battle_01F207F0(env);
}

void func_battle_01F20A40(BtEnv *env, int b)
{
    func_battle_01F20888(env);
    func_battle_01F0CF70(env, 0);
    func_battle_01F0E910(env, 3, 0x1E);
    func_battle_01F0E768(env, 1);
    func_battle_01F20A90(env);
}

void func_battle_01F20A90(BtEnv *env)
{
    BtPos pos;
    pos = env->x9C->x60;
    pos.z -= 13.599999f;
    func_battle_01F36ED8(env->xC0, &pos);
}

void func_battle_01F20AF0(int a)
{
    func_battle_01F20650((BtEvfuncInfo *) a);
}

void func_battle_01F20B08(int a)
{
    func_battle_01F20688((BtEvfuncInfo2 *) a);
}

void func_battle_01F20B20(BtEvfuncInfo3 *self)
{
    func_battle_01F378F8(self->xC0);
    func_battle_01F206D8((int) self, (int) self->xC0);
}

void func_battle_01F20B50(int a)
{
    func_battle_01F20650((BtEvfuncInfo *) a);
}

void func_battle_01F20B68(int a)
{
    func_battle_01F20688((BtEvfuncInfo2 *) a);
}

void func_battle_01F20B80(BtEvfuncInfo4 *self)
{
    BtPos pos;
    pos = self->x9C->x60;
    pos.z = *(int *) &self->x64 * 0.1f;
    func_battle_01F206B8((int) self, (int) &pos);
}

void func_battle_01F20BE0(BtEvfuncInfo5 *self)
{
    self->x34 = hhFileArchiveLoad("btl/simula.har");
    self->x38 = func_battle_01F573A0(0x69, (int) "geofron0.hpt", 0);
    self->x3C = func_battle_01F573A0(0x68, (int) "geofron1.hpt", 0);
    func_battle_01F20C68(NULL, self->x38, 0x3C);
    hhTaskSleep(0x5AU);
    func_battle_01F20C68(self->x38, self->x3C, 0x3C);
}

static inline int gray(int c)
{
    return ((c | (c << 8)) | (c << 16)) | (c << 24);
}
void func_battle_01F20C68(HHObject *arg0, HHObject *arg1, int arg2)
{
    int i, k, j;
    for (i = 0; i <= arg2; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = arg2;
        }
        k = func_0014FAA0(0, 0x80, i, arg2);
        if (arg1 != NULL) {
            func_battle_01F593A0(arg1, gray(k));
            func_001213D8(arg1, 1);
        }
        if (arg0 != NULL) {
            k = 0x80 - k;
            func_battle_01F593A0(arg0, gray(k));
        }
    }
    if (arg0 != NULL) {
        func_001213D8(arg0, 0);
    }
}

void func_battle_01F20D90(BtEvfuncInfo *self)
{
    func_battle_01F378B0(self->x8->x98, 0x67);
    func_battle_01F20650(self);
}

void func_battle_01F20DC8(BtEvfuncInfo2 *self)
{
    BtEnv *env;

    env = self->x8;
    func_battle_01F20688(self);
    func_battle_01F378B0(env->x98, 0x67);
    func_battle_01F20C68((HHObject *) self->x3C, NULL, 0x3C);
    hhObjectDestroy((HHObject *) self->x38);
    hhObjectDestroy((HHObject *) self->x3C);
    func_00114F88(self->x34);
    hhTaskSleep(8U);
}

void func_battle_01F20E30(BtEnv *env)
{
    func_battle_01F206D8((int) env, (int) env->xC0);
    hhTaskSleep(8U);
    func_battle_01F20718(env, env->xC0);
}

void func_battle_01F20E68(BtEnv *env)
{
    func_battle_01F20718(env, env->xC0);
}

void func_battle_01F20E80(BtEnv *env)
{
    unsigned int n;

    n = *(int *) &env->x0 & 0xF;
    switch (n) {
    case 0:
        func_battle_01F209F8(*(int *) &env->flag[6]);
        return;
    case 1:
        func_battle_01F20AF0((int) env);
        return;
    case 2:
        func_battle_01F20B08((int) env);
        return;
    case 3:
        func_battle_01F20B20((BtEvfuncInfo3 *) *(int *) &env->flag[6]);
        return;
    case 4:
        func_battle_01F20B50((int) env);
        return;
    case 5:
        func_battle_01F20B68((int) env);
        return;
    case 6:
        func_battle_01F20B80((BtEvfuncInfo4 *) *(int *) &env->flag[6]);
        return;
    case 7:
        func_battle_01F20BE0((BtEvfuncInfo5 *) env);
        return;
    case 8:
        func_battle_01F20D90((BtEvfuncInfo *) env);
        return;
    case 9:
        func_battle_01F20DC8((BtEvfuncInfo2 *) env);
        return;
    case 10:
        func_battle_01F20E30(*(int *) &env->flag[6]);
        return;
    case 11:
        func_battle_01F20E68(*(int *) &env->flag[6]);
        return;
    case 12:
        func_battle_01F20A40(*(int *) &env->flag[6], (int) env);
        return;
    default:
        func_battle_01F20298(env);
        return;
    }
}

void func_battle_01F20F90(void)
{
    BtEvfuncInfo7 *w = (BtEvfuncInfo7 *) D_battle_01F79100;
    while (1) {
        func_battle_01F4C2F0(((int *) w)[9], 0x80FFFFFF);
        hhTaskSleep(8);
        func_battle_01F4C2F0(((int *) w)[9], ((int *) w)[10]);
        hhTaskSleep(8);
    }
}

void func_battle_01F20FD8(BtEvfuncInfo7 *self, int b)
{
    ((int *) self)[9] = b;
    ((int *) self)[10] = func_battle_01F4C2E8(b);
    ((int *) self)[7] = (int) hhTaskMake(func_battle_01F20F90, 10);
}

void func_battle_01F21020(BtEvfuncInfo6 *self)
{
    hhTaskKill((HHTask *) self->x1C);
    func_battle_01F4C2F0(self->x24, self->x28);
}

void func_battle_01F21050(BtEvfuncInfo7 *self)
{
    int **p = (int **) self->x8->x9C;
    if (p == NULL) {
        func_001051D0("btevfunc.c", 0x235, "pceva!=NULL");
    }
    if (p[32] == NULL) {
        func_001051D0("btevfunc.c", 0x236, "pceva->uobj!=NULL");
    }
    if (p[32][8] == 0) {
        func_001051D0("btevfunc.c", 0x237, "pceva->uobj->fan1!=NULL");
    }
    func_battle_01F20FD8(self, p[32][8]);
}

void func_battle_01F210F8(int a)
{
    func_battle_01F21020((BtEvfuncInfo5 *) a);
}

void func_battle_01F21110(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F21050((BtEvfuncInfo7 *) env);
        break;
    case 1:
        func_battle_01F210F8((int) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}

void func_battle_01F21150(BtUobj *uobj, int b2)
{
    int a;
    int b;
    int i;
    func_battle_01F4B1B0(uobj, &a, &b);
    for (i = 0; i < 0x1F; i++) {
        hhTaskTrans();
        ((void (*)(BtUobj *, int, int)) func_battle_01F4B1D8)(uobj, a, func_0014FAA0(b, b2, i, 0x1E));
    }
}

void func_battle_01F211D0(void)
{
    BtEvfunc *evf;

    evf = D_battle_01F79100;
loop_1:
    func_battle_01F21228(evf->xC, evf->x18, (int) D_battle_01F5D800);
    hhTaskSleep(0x10U);
    func_battle_01F21228(evf->xC, evf->x18, 0);
    hhTaskSleep(0x10U);
    goto loop_1;
}

void func_battle_01F21228(BtStat *stat, int b, int c)
{
    int *ptr;
    int n;
    int n2;

    n2 = 3;
    ptr = D_battle_01F5D808;
    do {
        n = *ptr;
        ptr += 1;
        if ((b >> n) & 1) {
            func_battle_01F4B208(stat, n, (void *) c);
        }
        n2 -= 1;
    } while (n2 >= 0);
}

void func_battle_01F212A8(BtEvfuncInfo8 *self, int b)
{
    self->x18 = b;
    self->x1C = hhTaskMake(func_battle_01F211D0, 0xA);
}

void func_battle_01F212E0(BtEvfuncInfo8 *self)
{
    hhTaskKill((HHTask *) self->x1C);
    func_battle_01F21228(self->xC, self->x18, 0);
}

void func_battle_01F21318(BtEvfuncInfo9 *self)
{
    BtEnv *e = self->x8;
    self->xC = e->x90;
    ((void (*)(void *, char *, char *)) func_battle_01F4B1B0)(self->xC, (char *) self + 0x10, (char *) self + 0x14);
    func_battle_01F49CD0(self->x8->x94, 0);
    func_battle_01F21150(self->xC, 0x90);
    func_battle_01F0D0B8(e, 0);
    func_00138528(0x49, 0x40);
}

void func_battle_01F21388(int a)
{
    func_battle_01F212A8((BtEvfuncInfo6 *) a, 4);
}

void func_battle_01F213A0(BtEvfuncInfo6 *self)
{
    func_battle_01F212E0(self);
    hhTaskSleep(0x3CU);
    func_battle_01F212A8(self, 1);
}

void func_battle_01F213D8(int a)
{
    func_battle_01F212E0((BtEvfuncInfo6 *) a);
}

void func_battle_01F213F0(int a)
{
    func_battle_01F212A8((BtEvfuncInfo6 *) a, 2);
}

void func_battle_01F21408(BtEvfuncInfo6 *self)
{
    func_battle_01F212E0(self);
    hhTaskSleep(0x3CU);
    func_battle_01F212A8(self, 6);
}

void func_battle_01F21440(int a)
{
    func_battle_01F212E0((BtEvfuncInfo6 *) a);
}

void func_battle_01F21458(BtEvfuncInfo10 *self)
{
    BtEnv *env;

    env = self->x8;
    func_battle_01F21150(self->xC, self->x14);
    func_battle_01F49CD0(env->x94, 1);
    func_00138838(0x49);
    func_battle_01F0D0B8(env, 0x70);
}

__asm__(".align 3");

void func_battle_01F214A0(BtEvfuncInfo9 *self)
{
    unsigned int n;

    n = self->x0 & 0xF;
    switch (n) {
    case 0:
        func_battle_01F21318(self);
        return;
    case 1:
        func_battle_01F21388((int) self);
        return;
    case 2:
        func_battle_01F213A0((BtEvfuncInfo8 *) self);
        return;
    case 3:
        func_battle_01F213D8((int) self);
        return;
    case 4:
        func_battle_01F213F0((int) self);
        return;
    case 5:
        func_battle_01F21408((BtEvfuncInfo8 *) self);
        return;
    case 6:
        func_battle_01F21440((int) self);
        return;
    case 7:
        func_battle_01F21458((BtEvfuncInfo10 *) self);
        return;
    default:
        func_battle_01F20298((BtEnv *) self);
        return;
    }
}

void func_battle_01F21560(BtEnv *env)
{
    func_battle_01F0CC58(env, env->x98);
    func_battle_01F0CF70(env, 0);
    func_battle_01F378F8(env->xC0);
    func_battle_01F206D8((int) env, (int) env->xC0);
    hhTaskSleep(0x3CU);
    func_battle_01F384E8(env->xC0, 0x78);
}

void func_battle_01F215B8(BtEnv *env)
{
    int n;

    n = *(int *) &env->x0 & 0xF;
    if (n != 0) {
        if (n != 1) {
            func_battle_01F20298(env);
            return;
        }
        return;
    }
    func_battle_01F21560(*(int *) &env->flag[6]);
}

void func_battle_01F21600(void)
{
    HHObject *o = (HHObject *) ((int *) D_battle_01F79100)[12];
    while (1) {
        hhTaskSleep(8);
        ((void (*)(HHObject *, int)) func_battle_01F518C0)(o, 0x80FFFFFF);
        hhTaskSleep(8);
        ((void (*)(HHObject *)) func_battle_01F518E8)(o);
    }
}

void func_battle_01F21648(BtEvfuncInfo11 *self)
{
    BtUnit *u = (BtUnit *) ((int *) self)[2];
    int *e = (int *) ((int *) ((int *) u)[39])[39];
    int s = e[2];
    if (s == 0) {
        func_battle_01F207F0(u);
        func_battle_01F20968(u, 0x1E);
        return;
    }
    func_battle_01F207F0(u);
    func_battle_01F20968(u, 0x1E);
    ((int *) self)[12] = (int) e;
    ((int *) self)[7] = (int) hhTaskMake(func_battle_01F21600, 10);
    ((void (*)(BtUnit *, int, int, int, int)) func_battle_01F0F598)(u, s, 0x78, 0, 0);
    hhTaskKill((HHTask *) ((int *) self)[7]);
    ((void (*)(int *)) func_battle_01F518E8)(e);
}

void func_battle_01F21718(BtEnv *env)
{
    char buf[16];
    int *ptr;
    int n;
    int n2;
    int n3;

    n = func_battle_01F3AFD0(env->x118, (int) &env->x9C->x60, (int) buf, 4);
    if (n > 0) {
        n3 = n;
        ptr = buf;
        do {
            n2 = *ptr;
            ptr += 1;
            n3 -= 1;
            func_battle_01F206D8((int) env, n2);
            func_battle_01F20598(env, 3);
        } while (n3 != 0);
    }
}

void func_battle_01F217A0(BtEnv *env, int b)
{
    func_battle_01F20888(env);
    func_battle_01F208D8(env, 0x1E);
}

extern void func_battle_01F21648(BtEvfuncInfo11 *self);
extern void func_battle_01F21718(BtEnv *env);
extern void func_battle_01F217A0(BtEnv *env, int b);
void func_battle_01F217D0(BtEvfuncInfo11 *self2)
{
    int *p = (int *) self2;
    switch (p[0] & 0xF) {
    case 0:
        ((void (*)(void *)) func_battle_01F21648)(self2);
        break;
    case 1:
        ((void (*)(int)) func_battle_01F21718)(p[2]);
        break;
    case 2:
        ((void (*)(int)) func_battle_01F217A0)(p[2]);
        break;
    default:
        ((void (*)(void *)) func_battle_01F20298)(self2);
        break;
    }
}

void func_battle_01F21850(BtEnv *env)
{
    BtUnit *u;
    int buf[5];
    int i, n;
    u = env->x9C;
    func_battle_01F207F0(env);
    func_battle_01F20968(env, 0x1E);
    n = func_battle_01F3AFF8(env->x118, (int) &u->x60, (int) buf, 5);
    func_001433A8("num:%d\n", n);
    for (i = 0; i < n; i++) {
        func_battle_01F206D8(env, buf[i]);
        func_battle_01F20598(env, 3);
    }
    func_battle_01F20888(env);
    func_battle_01F208D8(env, 0x1E);
}

void func_battle_01F21900(BtEvfuncInfo12 *self)
{
    if (!(self->x0 & 0xF)) {
        func_battle_01F21850(self->x8);
        return;
    }
    func_battle_01F20298((BtEnv *) self);
}

void func_battle_01F21930(BtEvfuncInfo *self)
{
    int hit[4];
    BtEnv *e = self->x8;
    BtUnit *u = e->x9C;
    func_battle_01F207F0(e);
    func_battle_01F20968(e, 0x1E);
    if (func_battle_01F3B018(e->x118, (int) &u->x60, (int) hit, 1) > 0) {
        func_battle_01F206D8((int) e, hit[0]);
    }
    func_battle_01F20650(self);
}

void func_battle_01F219A8(int a)
{
    func_battle_01F20688((BtEvfuncInfo2 *) a);
}

void func_battle_01F219C0(BtEvfuncInfo *self)
{
    BtEnv *env;
    BtUnit *unit;

    env = self->x8;
    unit = func_battle_01F0DE78(env, 0x11);
    if (unit != NULL) {
        func_battle_01F206D8((int) env, (int) unit);
    }
    func_battle_01F20650(self);
}

void func_battle_01F21A10(int a)
{
    func_battle_01F20688((BtEvfuncInfo2 *) a);
}

void func_battle_01F21A28(BtEvfuncInfo *self)
{
    int hit[4];
    BtEnv *e = self->x8;
    if (func_battle_01F3B038(e->x118, (int) &e->x9C->x60, (int) hit, 1) > 0) {
        func_battle_01F206D8((int) e, hit[0]);
    }
    func_battle_01F20650(self);
}

void func_battle_01F21A88(int a)
{
    func_battle_01F20688((BtEvfuncInfo2 *) a);
}

void func_battle_01F21AA0(BtEvfuncInfo13 *self, int b)
{
    BtEnv *env;

    env = self->x8;
    func_battle_01F20888(env);
    func_battle_01F208D8(env, 0x1E);
}

void func_battle_01F21AD0(BtEvfuncInfo *self)
{
    unsigned int n;

    n = self->x0 & 0xF;
    switch (n) {
    case 0:
        func_battle_01F21930(self);
        return;
    case 1:
        func_battle_01F219A8((int) self);
        return;
    case 2:
        func_battle_01F219C0(self);
        return;
    case 3:
        func_battle_01F21A10((int) self);
        return;
    case 4:
        func_battle_01F21A28(self);
        return;
    case 5:
        func_battle_01F21A88((int) self);
        return;
    case 6:
        func_battle_01F21AA0((BtEvfuncInfo13 *) self, (int) self);
        return;
    default:
        func_battle_01F20298((BtEnv *) self);
        return;
    }
}

void func_battle_01F21B80(BtEvfuncInfo14 *self)
{
    func_battle_01F38598(self->xC0, 0x3C);
}

void func_battle_01F21BA0(BtEvfuncInfo15 *self)
{
    BtEvfuncInfo15 *info;
    int n;
    int n2;

    n2 = 0;
    if (self->xAC > 0) {
        info = self + 1;
        do {
            n = info->x0;
            if (n != self->x9C) {
                func_battle_01F206D8((int) self, n);
                func_battle_01F38598((BtUnit *) info->x0, 0x3C);
            }
            n2 += 1;
            info = (BtEvfuncInfo15 *) ((char *) info + 4);
        } while (n2 < self->xAC);
    }
    if ((int) self->x9C != 0) {
        func_battle_01F206D8((int) self, (int) self->x9C);
        func_battle_01F38598(self->x9C, 0x3C);
    }
}

void func_battle_01F21C60(BtEnv *env)
{
    int n;

    n = *(int *) &env->x0 & 0xF;
    switch (n) {
    case 0:
        func_battle_01F21B80((BtEvfuncInfo14 *) *(int *) &env->flag[6]);
        return;
    case 1:
        func_battle_01F21BA0(*(int *) &env->flag[6]);
        return;
    default:
        func_battle_01F20298(env);
        return;
    }
}

int fptodp(float);
void func_battle_01F21CB0(BtEvfuncInfo16 *self)
{
    BtPos p;
    BtEnv *e = self->x8;
    BtWork *w = e->x208;
    int x, z;
    func_battle_01F065F0();
    func_battle_01F0C5A8(e, 5);
    func_battle_01F0C600(e, w);
    func_battle_01F0E118(e);
    x = func_battle_01F2C168(w);
    z = func_battle_01F2C1C8(w);
    p.x = x * 3.2f + 1.6f;
    p.z = z * 2.7999998f + 1.3999999f;
    func_001433A8("work->enecxz(%d,%d)\n", ((short *) w)[0x32], ((short *) w)[0x33]);
    func_001433A8("pos(%g,%g)\n", (double) p.x, (double) p.z);
    func_battle_01F0D030(e, &p);
    func_battle_01F0CD58(e, 3);
    func_battle_01F0C8B0(e, 1);
    func_battle_01F4E4B0(e->x278, 1);
}

void func_battle_01F21DE8(BtEvfuncInfo17 *self)
{
    func_battle_01F0C800(self->x8);
    hhTaskSleep(8U);
    func_battle_01F06670();
}

void func_battle_01F21E10(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F21CB0((BtEvfuncInfo16 *) env);
        break;
    case 1:
        func_battle_01F21DE8((BtEvfuncInfo17 *) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}

void func_battle_01F21E50(BtEvfuncInfo18 *self)
{
    BtEnv *env;

    env = self->x8;
    func_battle_01F2FFA8(env->xC0, env, 0xB);
}

void func_battle_01F21E70(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F21E50((BtEvfuncInfo18 *) env);
        break;
    case 1:
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}

void func_battle_01F21EB0(BtEnv *env)
{
    int n;

    n = func_battle_01F21F28();
    if (n != -1) {
        func_battle_01F30108(env->xC0, env, n);
    }
}

void func_battle_01F21EF8(BtEvfuncInfo12 *self)
{
    if (!(self->x0 & 0xF)) {
        func_battle_01F21EB0(self->x8);
        return;
    }
    func_battle_01F20298((BtEnv *) self);
}

int func_battle_01F21F28(void)
{
    int n;

    n = func_battle_01F449A0();
    switch (n) {
    case 6:
        return 0xF;
    case 7:
        return 0x3F;
    case 8:
        return 0x46;
    case 9:
        return 0x47;
    case 10:
        return 0x48;
    case 11:
        return 0x45;
    case 12:
        return 0x41;
    case 13:
        return 0x40;
    case 15:
        return 0x49;
    default:
        return -1;
    }
}

void func_battle_01F21FB8(BtEvfuncInfo20 *self)
{
    BtEnv *env;
    int n;

    env = self->x8;
    n = self->x2C;
    func_battle_01F0CC58(env, env->x98);
    func_battle_01F206D8((int) env, n);
}

void func_battle_01F21FF8(BtEvfuncInfo21 *self)
{
    BtEnv *env;
    BtUnit *unit;

    env = self->x8;
    unit = self->x2C;
    func_battle_01F22050(env, unit, env->xC0);
    if (btFlagGet(unit->flag, 4)) {
        func_battle_01F58D28(1, 0x78);
    }
}

static inline void btObjScaleVec(HHObject *o, BtPos *p)
{
    *(BtPos *) o->scale = *p;
    o->flags |= 0x440000;
    o->flags = (o->flags & ~0x200000) | ((o->scale[0] != 1.0f || o->scale[1] != 1.0f || o->scale[2] != 1.0f) << 21);
}
void func_battle_01F22050(BtEnv *arg0, BtUnit *arg1, BtUnit *arg2)
{
    BtPos *pos = &arg1->x60;
    HHObject *o;
    int i, n, a, b, c;
    func_battle_01F0E910(arg0, 1, 0x3C);
    o = func_battle_01F52620(pos);
    btObjScaleVec(o, (BtPos *) D_battle_01F5D820);
    func_battle_01F52740(o);
    func_001213D8(o, 1);
    func_0010FBB0(0x105C);
    for (i = 0; i <= 60; i++) {
        hhTaskTrans();
        n = func_0014FAA0(0x80, 0, i, 60);
        c = n | (n << 8) | (n << 16) | (n << 24);
        func_battle_01F36D90(arg1, c);
        func_battle_01F36D90(arg2, c);
    }
    func_battle_01F0D4C0(arg0, pos, 6.4f);
    a = arg1->x20;
    b = arg2->x20;
    for (i = 0; i <= 60; i++) {
        hhTaskTrans();
        arg1->x20 = func_0014FAA0(a, 0, i, 60);
        arg2->x20 = func_0014FAA0(b, 0, i, 60);
        func_battle_01F10460(arg0);
    }
    hhObjectDestroy(o);
}

void func_battle_01F22248(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F21FB8((BtEvfuncInfo20 *) env);
        break;
    case 1:
        func_battle_01F21FF8((BtEvfuncInfo21 *) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}

struct Eh { char p[0x1C]; short x1C, x1E, x20, x22, x24, x26, x28; };
void func_battle_01F22288(void)
{
    void *w = (void *) D_battle_01F79100;
    BtEnv *e = (void *) ((int *) w)[2];
    struct Eh *s = (void *) ((int *) w)[11];
    int n = 0;
    int d;
    while (1) {
        hhTaskTrans();
        switch (*(int *) w & ~0xF) {
        case 0xC0:
            if (s->x28 >= 100) {
                goto end;
            }
            if (++n < 6) {
                break;
            }
            n = 0;
            s->x1C++;
            func_0010FBB0(0x1071);
            s->x28 = s->x1C;
            goto dflt;
        case 0xE0:
            if (s->x28 >= 400) {
                goto end;
            }
            d = 400 - s->x28;
            if (s->x1C < 100) {
                d = d / ((100 - s->x1C) * 6);
                if (d == 0) {
                    d = 1;
                }
            }
            s->x28 += d;
            if (++n < 6) {
                break;
            }
            if (s->x1C < 100) {
                s->x1C++;
                func_0010FBB0(0x1071);
            }
        default:
        dflt:
            s->x22 = s->x1C;
            n++;
            break;
        }
        func_battle_01F0EFD8(e);
        func_battle_01F10460(e);
    }
end:
    ((int *) w)[8] = 1;
    hhTaskSleep(0xFFFFU);
}

void func_battle_01F223F8(BtEvfuncInfo22 *self)
{
    HHTask *ptr;

    func_battle_01F0ED88(self->x8, self->x2C->x98);
    ptr = hhTaskMake(func_battle_01F22288, 0xA);
    self->x20 = 0;
    self->x1C = (int) ptr;
}

void func_battle_01F22440(BtEvfuncInfo23 *self)
{
    do {
        hhTaskTrans();
    } while (self->x20 == 0);
    hhTaskKill((HHTask *) self->x1C);
}

void func_battle_01F22478(int a)
{
    func_battle_01F223F8((BtEvfuncInfo15 *) a);
}

void func_battle_01F22490(BtEvfuncInfo23 *self)
{
    BtUnit *unit;

    unit = self->x2C;
    func_battle_01F22440(self);
    func_battle_01F3B7D8(unit, (int) unit->xAC, 0x30);
}

void func_battle_01F224C0(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F22478((int) env);
        break;
    case 1:
        func_battle_01F22490((BtEvfuncInfo23 *) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}

static inline void eachF(BtEnv *e, BtUnit *u)
{
    for (; u != NULL; u = u->x0) {
        if (u->x4 == 0xF) {
            func_battle_01F206D8((int) e, (int) u);
            func_battle_01F225A8(u, 0x1E);
        }
    }
}
void func_battle_01F22500(BtEnv *arg0)
{
    BtUnit *u;
    func_battle_01F0CC58(arg0, arg0->x98);
    u = arg0->x84;
    if (u != NULL) {
        do {
            if (u->x4 == 0xF) {
                func_battle_01F206D8((int) arg0, (int) u);
                func_battle_01F225A8(u, 0x1E);
            }
            u = u->x0;
        } while (u != NULL);
    }
    if (arg0->x9C != NULL) {
        func_battle_01F206D8((int) arg0, (int) arg0->x9C);
        func_battle_01F0CC58(arg0, arg0->x9C);
    }
}

void func_battle_01F225A8(BtUnit *unit, int b)
{
    int n;
    int n2;
    int i;

    func_battle_01F58870();
    func_battle_01F37940(unit, 0);
    for (i = 0; b >= i; i++) {
        hhTaskTrans();
        n = i;
        n2 = func_0014FAA0(0x40, 0x80, n, b);
        func_battle_01F477A0(unit->x80, (HHObject *) (n2 | ((n2 << 0x10) | (n2 << 8)) | 0x80000000));
    }
}

void func_battle_01F22650(BtEvfuncInfo24 *self)
{
    if (!(self->x0 & 0xF)) {
        func_battle_01F22500(self->x8);
        return;
    }
    func_battle_01F20298((BtEnv *) self);
}

void func_battle_01F22680(BtEvfuncInfo18 *self)
{
    BtEnv *env;

    env = self->x8;
    func_battle_01F58AD0(0x78);
    func_battle_01F0CAC0(env, 0);
    func_battle_01F58B18();
}

void func_battle_01F226B8(BtEvfuncInfo26 *self)
{
    BtUnit *unit;

    unit = self->x2C;
    func_battle_01F3B7D8(unit, (int) unit->xAC, 0x31);
}

void func_battle_01F226D8(BtEvfuncInfo27 *self)
{
    BtEnv *env2;
    BtUnit *unit;

    env2 = self->x8;
    unit = self->x2C;
    if (env2->xBC <= 0) {
        func_001051D0("btevfunc.c", 0x5B0, "env->aglcnt>0");
    }
    func_battle_01F3B668(unit, env2, 0x52, env2->xC0);
}

void func_battle_01F22738(BtEvfuncInfo28 *self)
{
    BtUnit *unit;

    unit = self->x2C;
    func_battle_01F3B7D8(unit, (int) unit->xAC, 0x32);
}

void func_battle_01F22758(BtEvfuncInfo25 *self)
{
    int n;

    n = self->x0 & 0xF;
    switch (n) {
    case 0:
        func_battle_01F22680(self);
        return;
    case 1:
        func_battle_01F226B8((BtEvfuncInfo26 *) self);
        return;
    case 2:
        func_battle_01F226D8((BtEvfuncInfo27 *) self);
        return;
    case 3:
        func_battle_01F22738((BtEvfuncInfo28 *) self);
        return;
    default:
        func_battle_01F20298((BtEnv *) self);
        return;
    }
}

void func_battle_01F227E0(BtEvfuncInfo20 *self)
{
    func_battle_01F21EB0(self->x8);
}

void func_battle_01F227F8(BtEvfuncInfo30 *self)
{
    int **p = (int **) self->x8->x9C;
    if (p == NULL) {
        func_001051D0("btevfunc.c", 0x5CF, "pceva!=NULL");
    }
    if (p[32] == NULL) {
        func_001051D0("btevfunc.c", 0x5D0, "pceva->uobj!=NULL");
    }
    if (p[32][9] == 0) {
        func_001051D0("btevfunc.c", 0x5D1, "pceva->uobj->fan2!=NULL");
    }
    func_battle_01F20FD8((BtEvfuncInfo7 *) self, p[32][9]);
}

void func_battle_01F228A0(int a)
{
    func_battle_01F21020((BtEvfuncInfo5 *) a);
}

void func_battle_01F228B8(BtEvfuncInfo29 *self)
{
    int n;

    n = self->x0 & 0xF;
    switch (n) {
    case 0:
        func_battle_01F227E0(self);
        return;
    case 1:
        func_battle_01F227F8((BtEvfuncInfo30 *) self);
        return;
    case 2:
        func_battle_01F228A0((int) self);
        return;
    default:
        func_battle_01F20298((BtEnv *) self);
        return;
    }
}

void func_battle_01F22928(int *p)
{
    func_battle_01F16000(*p & 0xF);
}

void func_battle_01F22948(BtEvfuncInfo31 *self)
{
    BtEnv *env;

    env = self->x8;
    func_battle_01F0CF70(env, 0);
    func_battle_01F206D8((int) env, (int) env->xB0);
    func_battle_01F0CF70(env, 1);
}

void func_battle_01F22988(BtEvfuncInfo32 *self)
{
    BtEnv *env;

    env = self->x8;
    func_battle_01F0CF70(env, 0);
    func_battle_01F206D8((int) env, (int) env->xC0);
    func_battle_01F0CF70(env, 1);
}

void func_battle_01F229C8(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F22948((BtEvfuncInfo31 *) env);
        break;
    case 1:
        func_battle_01F22988((BtEvfuncInfo32 *) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}

void func_battle_01F22A08(BtEvfuncInfo33 *self)
{
    BtEnv *env;
    BtUnit *unit;

    env = self->x8;
    unit = env->xC0;
    func_battle_01F378F8(unit);
    func_battle_01F0CF70(env, 0);
    func_battle_01F206D8((int) env, (int) unit);
    func_battle_01F0CF70(env, 1);
}

void func_battle_01F22A60(BtEvfuncInfo34 *self)
{
    BtPos pos;
    BtEnv *env;

    env = self->x8;
    pos = env->xB0->x60;
    pos.z = (float) (env->x60.x4 - 1) * 0.1f;
    func_battle_01F0CF70(env, 0);
    func_battle_01F206B8((int) env, (int) &pos);
    func_battle_01F0CF70(env, 1);
}

void func_battle_01F22AF0(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F22A08((BtEvfuncInfo33 *) env);
        break;
    case 1:
        func_battle_01F22A60((BtEvfuncInfo34 *) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}

void func_battle_01F22B30(void)
{
    BtEvfunc *f = (BtEvfunc *) D_battle_01F79100;
    int o = ((int *) ((int *) ((int *) f)[11])[32])[17];
    int i;
    int c;
    while (1) {
        for (i = 0; i < 30; i++) {
            hhTaskTrans();
            c = (int) (cosf(((int) (((i << 16) / 30 + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f) * 127.0f + 128.0f);
            func_battle_01F499B0(o, c | ((c << 16) | (c << 8)) | 0x80000000);
        }
    }
}

void func_battle_01F22C28(BtEvfunc *evf2)
{
    BtUnit *u = (BtUnit *) ((int *) evf2)[11];
    func_001433A8("func130(evf:%p)\n", evf2);
    func_battle_01F37318(u);
    ((int *) evf2)[7] = (int) hhTaskMake(func_battle_01F22B30, 10);
    GM_NO_SIBCALL(evf2);
}

void func_battle_01F22C80(BtEvfuncInfo35 *self)
{
    int v = *(int *) (*(char **) ((char *) self->x2C + 0x80) + 0x44);
    func_001433A8("func131(evf:%p)\n", self);
    hhTaskKill((HHTask *) self->x1C);
    func_battle_01F499B0(v, (HHObject *) 0x80808080);
}

void func_battle_01F22CD8(BtEnv *env)
{
    switch (*(int *) env & 0xF) {
    case 0:
        func_battle_01F22C28((BtEvfunc *) env);
        break;
    case 1:
        func_battle_01F22C80((BtEvfuncInfo35 *) env);
        break;
    default:
        func_battle_01F20298(env);
        break;
    }
}
