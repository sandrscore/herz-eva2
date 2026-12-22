#include "common.h"
#include "battle.h"

float func_battle_01F37B48(BtUnit *unit)
{
    float n2;
    short n;

    n = unit->x1E;
    n2 = 0.0f;
    if (n != 0) {
        n2 = (float) unit->x20 / (float) n;
    }
    return n2;
}

int func_battle_01F37B80(BtUnit *unit)
{
    return func_battle_01F40958((int) &unit->x60);
}

int func_battle_01F37B98(BtUnit *unit, BtEnv *env, int c, float f)
{
    float val;

    val = f;
    if ((unsigned int) (((unit->x70 - c) & 0xFFFF) - 0x7556) < 0x1554U) {
        val *= 2.0f;
    } else {
        func_battle_01F37288(unit, c);
    }
    return func_battle_01F37C80(unit, env, c, val);
}

int func_battle_01F37C20(BtUnit *unit, BtEnv *env, int c, float f)
{
    func_battle_01F37288(unit, c);
    return func_battle_01F37C80(unit, env, c, f);
}

struct Mv { float dx, dz, ax, az; BtPos p; };
static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btRad(int a)
{
    return (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}
static inline int angDiff(int a, int b)
{
    int d = (a - b) & 0xFFFF;
    if (d > 0x7FFF) {
        d -= 0x10000;
    }
    return d;
}
static inline float absF(float x)
{
    if (x >= 0.0f) {
        return x;
    }
    return -x;
}
static inline int absI(int a)
{
    return a >= 0 ? a : -a;
}
static inline int angAbs(int a, int b)
{
    int d = angDiff(a, b);
    return d >= 0 ? d : -d;
}
static inline void absTo(float *d, float x)
{
    float y = x;
    if (!(x >= 0.0f)) {
        y = -x;
    }
    *d = y;
}
int func_battle_01F37C80(BtUnit *arg0, BtEnv *arg1, int arg2, float f3)
{
    struct Mv m;
    float r, c, ax, az;
    f3 *= btCos(__builtin_abs(angDiff(arg2, arg0->x70)) / 2);
    r = btRad(arg2);
    c = cosf(r);
    m.dx = arg0->x48 * f3 * c;
    c = sinf(r);
    m.dz = arg0->x48 * f3 * c;
    if (arg0->x9C != NULL && func_battle_01F50F58((void *) arg0->x9C, arg0->x60.x + m.dx, arg0->x60.z + m.dz)) {
        return 1;
    }
    m.p = arg0->x60;
    ax = absF(m.dx);
    m.ax = ax;
    az = absF(m.dz);
    m.az = az;
    if (m.ax >= m.az) {
        func_battle_01F37E90(&arg1->x60, (void *) &m, (signed char) arg0->x2E);
    } else {
        func_battle_01F37FD0(&arg1->x60, (void *) &m, (signed char) arg0->x2E);
    }
    if (arg0->x60.x != m.p.x || arg0->x60.z != m.p.z) {
        func_battle_01F36ED8(arg0, &m.p);
        return 0;
    }
    return 2;
}

void func_battle_01F37E90(BtCmap *cmap, Bt76Info *self, int c)
{
    float x, z;
    x = self->x10 + self->x0;
    if (func_battle_01F3F9F8(cmap, x, self->x18, c) != 0) {
        self->x10 = x;
    } else if (self->xC == 0.0f || self->x8 / self->xC >= 1.73f) {
        z = (int) ((self->x18 + 0.05f) / 0.1f) * 0.1f;
        if (func_battle_01F3F9F8(cmap, x, z, c) != 0) {
            self->x10 = x;
            self->x18 = z;
            return;
        }
    }
    z = self->x18 + self->x4;
    if (func_battle_01F3F9F8(cmap, self->x10, z, c) != 0) {
        self->x18 = z;
    }
}

void func_battle_01F37FD0(BtCmap *cmap, Bt76Info2 *self, int c)
{
    float x, z;
    z = self->x18 + self->x4;
    if (func_battle_01F3F9F8(cmap, self->x10, z, c) != 0) {
        self->x18 = z;
    } else if (self->x8 == 0.0f || self->xC / self->x8 >= 1.73f) {
        x = (int) ((self->x10 + 0.05f) / 0.1f) * 0.1f;
        if (func_battle_01F3F9F8(cmap, x, z, c) != 0) {
            self->x18 = z;
            goto set;
        }
    }
    x = self->x10 + self->x0;
    if (func_battle_01F3F9F8(cmap, x, self->x18, c) != 0) {
    set:
        self->x10 = x;
    }
}

void func_battle_01F38118(BtUnit *unit, int b, int c, float g0)
{
    float val;
    int n;
    char n2;

    val = unit->x48;
    n2 = unit->x2E;
    n = unit->x70;
    unit->x48 = 0.064999994f;
    unit->x70 = c;
    unit->x2E = 0;
    func_battle_01F37C20(unit, (BtEnv *) b, c, g0);
    func_battle_01F36F28(unit, n);
    unit->x2E = n2;
    unit->x48 = val;
}
