#include "common.h"
#include "battle.h"

void func_battle_01F35DD0(BtLaughInfo *self, BtUnit *unit)
{
    int *p = (int *) ((char *) unit->xAC + 0x60);
    self->x0 = unit;
    self->x14 = 0.1f;
    self->x1C = 0.1f;
    self->x18 = p[0] * 0.1f - 0.1f;
    self->x20 = p[1] * 0.1f - 0.1f;
    self->x4 = 0;
}

void func_battle_01F35E20(int a)
{

}

void func_battle_01F35E28(BtLaughInfo2 *self, int b, int c)
{
    b = (b < 0) ? 0 : b;
    b = (b < 0x33) ? b : 0x32;
    self->x4 = b;
    self->x8 = c;
    self->xC = 0;
    self->x10 = 0.2f;
}

void func_battle_01F35E60(BtUnitWork *uw, int b)
{
    *(int *) &uw->x4 = 1;
    uw->x8 = b + func_0010CC00(0x2000) - 0x1000;
    uw->xC = 0;
    *(float *) &uw->x10 = 0.1f;
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
int func_battle_01F35EC0(BtLaughInfo *arg0)
{
    BtUnit *u = (BtUnit *) arg0->x0;
    BtEnv *env = u->xAC;
    BtPos p;
    int v[12];
    int d;
    if (arg0->x4 == 0) {
        return 0;
    }
    if (arg0->xC == 0) {
        d = (func_0010CC00(0x38E4) + 0x71C) / 2;
        func_battle_01F36F28(u, func_0010CC00(2) != 0 ? u->x70 + d : u->x70 - d);
    }
    if (func_battle_01F360E8(u) == 0) {
        p = u->x60;
        p.x += arg0->x10 * btCos(arg0->x8);
        if (p.x < arg0->x14) {
            p.x = arg0->x14;
        }
        if (p.x > arg0->x18) {
            p.x = arg0->x18;
        }
        p.z += arg0->x10 * btSin(arg0->x8);
        if (p.z < arg0->x1C) {
            p.z = arg0->x1C;
        }
        if (p.z > arg0->x20) {
            p.z = arg0->x20;
        }
        if (func_battle_01F36148(v, env, &p) == 0 && func_battle_01F38190(u, &p) == 0) {
            func_battle_01F36360(v, env);
            arg0->x4 -= 10;
            if (arg0->x4 > 0) {
                arg0->x10 *= 0.5f;
                arg0->xC++;
                goto end;
            }
        }
    }
    arg0->x4 = 0;
end:
    return 1;
}

int func_battle_01F360E8(BtUnit *unit)
{
    if (unit->x9C == NULL) {
        return 0;
    }
    if (func_battle_01F3BF18(unit) == 0) {
        return 0;
    }
    return func_battle_01F51060((BtPos *) unit->x9C) <= 0.2f;
}

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) BtVec;
struct Cell { short x, z; };
struct Cells { int n; struct Cell c[4]; char f[4]; BtUnit *u[4]; };
int func_battle_01F36148(struct Cells *arg0, BtEnv *arg1, BtPos *arg2)
{
    BtVec d[4] = {
        { 0.1f, 0.0f, 0.1f, 0.0f },
        { -0.1f, 0.0f, 0.1f, 0.0f },
        { 0.1f, 0.0f, -0.1f, 0.0f },
        { -0.1f, 0.0f, -0.1f, 0.0f },
    };
    struct Cell c;
    BtUnit *u;
    int i, f;
    arg0->n = 0;
    for (i = 0; i < 4; i++) {
        int o = i * 16;
        float *px = (float *) d;
        float *pz = (float *) d + 2;
        c.x = ((int) ((arg2->x + *(float *) ((char *) px + o)) / 0.1f) & ~1) + 1;
        c.z = ((int) ((arg2->z + *(float *) ((char *) pz + o)) / 0.1f) & ~1) + 1;
        f = func_battle_01F3FC50(&arg1->x60, c.x, c.z);
        if ((f & 0x70) == 0x60) {
            return 1;
        }
        if ((f & ~2) == 1) {
            return 1;
        }
        u = func_battle_01F3A580(arg1->x118, func_battle_01F40640((BtMiscInfo *) &c));
        if (u != NULL && u->x4 == 0x15 && func_battle_01F3DF90(u)) {
            return 1;
        }
        arg0->c[arg0->n] = c;
        arg0->f[arg0->n] = f;
        arg0->u[arg0->n++] = u;
    }
    return 0;
}

static inline char cellFlag(char *f) { return *f; }
static inline int cellKind(unsigned char f) { return f & 0x70; }
static inline int cellBit(unsigned char *f, int n) { return (f[n >> 3] >> (n & 7)) & 1; }
void func_battle_01F36360(int *arg0, BtEnv *arg1)
{
    int i;
    struct Cell *c;
    BtEff *u;

    c = ((struct Cells *) arg0)->c;
    for (i = 0; i < ((struct Cells *) arg0)->n; i++, c++) {
        switch (cellKind(cellFlag(&((struct Cells *) arg0)->f[i]))) {
        case 0x10:
        case 0x20:
        case 0x30:
        case 0x40:
            if (cellBit((unsigned char *) &((struct Cells *) arg0)->f[i], 0)) {
                func_battle_01F0D128(arg1, c->x, c->z);
                if (func_0010CC00(4) == 0) {
                    u = (BtEff *) func_battle_01F51DA0(0, func_battle_01F40640((BtMiscInfo *) c));
                    if (u != NULL) {
                        func_battle_01F0EE28(arg1, u);
                    }
                }
            }
            break;
        }
    }
}
