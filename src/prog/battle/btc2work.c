#include "common.h"
#include "battle.h"

BtCmapInfo *func_battle_01F46180(int a, int b)
{
    if ((unsigned int) ((a * b * 4) + 0x8C) > 0x1A9D8U) {
        func_001051D0("btc2work.c", 0x36, "sizeofBTC2WORK(wid,hei)<=btC2WORK_SIZE");
    }
    D_battle_01FBED40->x0 = a;
    D_battle_01FBED40->x2 = b;
    return D_battle_01FBED40;
}

void func_battle_01F461F8(int a)
{

}

struct Cw { short x0, x2; int x4; short x8, xA, xC, xE; float m[4][4]; float v[4]; float a[4]; float b[4]; char buf[4]; };
static inline float angOf(float x, float z)
{
    return atan2f(z, x);
}
static inline float angOf4(int x0, int z0, int x1, int z1)
{
    return atan2f(z1 - z0, x1 - x0);
}
void func_battle_01F46200(int arg0, int arg1)
{
    struct Cw *c = (struct Cw *) arg0;
    int x0, z0, x1, z1;
    float r;
    c->x8 &= ~1;
    c->xA &= ~1;
    c->xC &= ~1;
    c->xE &= ~1;
    {
        float dx = c->xC - c->x8;
        r = atan2f(c->xE - c->xA, dx);
    }
    sceVu0UnitMatrix(c->m);
    sceVu0RotMatrixY(c->m, c->m, r);
    c->v[1] = 0;
    c->v[0] = c->xC - c->x8;
    c->v[2] = c->xE - c->xA;
    c->v[3] = 1.0f;
    c->a[0] = -10.0f;
    c->a[2] = -10.0f;
    sceVu0ApplyMatrix(c->v, c->m, c->v);
    c->b[0] = c->v[0] + 10.0f;
    c->b[2] = c->v[2] + 10.0f;
    func_001BD148(c->buf, 0x7F, c->x0 * c->x2 * 2);
    func_battle_01F46810(arg0, c->x8, c->xA, 0);
    func_battle_01F46390((void *) arg0, (void *) arg1);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46390);

static inline short c2CellGet(BtC2workInfo *w, int x, int z)
{
    if (x < 0 || x >= w->x0 || z < 0 || z >= w->x2) {
        return -1;
    }
    return ((short *) ((char *) w + 0x80))[z * w->x0 + x];
}
int func_battle_01F46578(BtC2workInfo *arg0, BtC2workInfo2 *arg1)
{
    int r, dx, dz, sx, sz, e;
    arg1->x0 = arg0->xC;
    arg1->x2 = arg0->xE;
    r = c2CellGet(arg0, arg1->x0 >> 1, arg1->x2 >> 1);
    if (r < 16) {
        goto end;
    }
    dx = arg0->x8 - arg0->xC;
    sx = 2;
    if (dx < 0) {
        sx = -2;
        dx = -dx;
    }
    dz = arg0->xA - arg0->xE;
    sz = 2;
    if (dz < 0) {
        sz = -2;
        dz = -dz;
    }
    if (dx >= dz) {
        e = dx / 2;
        while (arg1->x0 != arg0->x8) {
            arg1->x0 += sx;
            e += dz;
            if (e >= dx) {
                e -= dx;
                arg1->x2 += sz;
            }
            r = c2CellGet(arg0, arg1->x0 >> 1, arg1->x2 >> 1);
            if (r < 16) {
                goto end;
            }
        }
    } else {
        e = dz / 2;
        while (arg1->x2 != arg0->xA) {
            arg1->x2 += sz;
            e += dx;
            if (e >= dz) {
                e -= dz;
                arg1->x0 += sx;
            }
            r = c2CellGet(arg0, arg1->x0 >> 1, arg1->x2 >> 1);
            if (r < 16) {
                goto end;
            }
        }
    }
    arg1->x0 = arg0->x8;
    arg1->x2 = arg0->xA;
    r = 0;
end:
    return r;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46810);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46C10);
