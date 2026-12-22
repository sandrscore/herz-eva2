#include "common.h"
#include "battle.h"

struct Rest { char pad[0x7948]; int n; };
void func_battle_01F454B8(void)
{
    BtBtlmapInfo a;
    BtBtlmapInfo b;
    int n, m, h;
    func_battle_01F45598(&a, func_0017F800(0));
    func_battle_01F45598(&b, func_0017F800(1));
    n = ((struct Rest *) &D_00384738)->n;
    ((struct Rest *) &D_00384738)->n = 0;
    h = n / 2;
    m = h;
    if (h >= b.x4) {
        m = b.x4;
    }
    b.x30 = m;
    a.x30 = n - m;
    func_battle_01F45778((BtBtlmapInfo2 *) &a);
    func_battle_01F457F8((BtBtlmapInfo2 *) &b);
}

void func_battle_01F45548(void)
{
    BtBtlmapInfo a, b;
    func_battle_01F45598(&a, func_0017F800(0));
    func_battle_01F45598(&b, func_0017F800(1));
    D_0038C07C = a.x4 + b.x4;
}

struct Mc { int all[2]; int x8[2]; int x10[2]; int x18[2]; int x20[2]; int x28[2]; int x30[2]; int w; int num; };
static inline unsigned char kindU(unsigned char *p)
{
    return *p & 0x70;
}
void func_battle_01F45598(BtBtlmapInfo *arg0, BtlMap *arg1)
{
    struct Mc *s = (struct Mc *) arg0;
    int *c;
    unsigned char *p;
    int i, w, h;
    func_001BD148(arg0, 0, 0x40);
    s->w = (int) arg1;
    p = (unsigned char *) arg1->x4;
    h = arg1->x2;
    s->num = arg1->x0 * h;
    for (i = 0; i < s->num; i++, p++) {
        switch (kindU(p)) {
        case 0:
        case 0x60:
            continue;
        default:
            func_001051D0("btbtlmap.c", 0x66, "0");
            continue;
        case 0x20:
            c = s->x8;
            break;
        case 0x40:
            c = s->x18;
            break;
        case 0x10:
            c = s->x28;
            break;
        case 0x30:
            c = s->x10;
            break;
        case 0x50:
            c = s->x20;
            break;
        }
        if (!func_00164CA0(0xA24) && (*p & 8)) {
            continue;
        }
        c[0]++;
        if (*p & 4) {
            c[1]++;
        }
    }
    for (i = 0; i < 2; i++) {
        s->all[i] = s->x8[i] + s->x18[i] + (s->x20[i] + s->x10[i]);
    }
}

void func_battle_01F45778(BtBtlmapInfo2 *self)
{
    int n;
    func_battle_01F45820(self);
    n = func_0010CC00(3) + 1;
    n -= self->x34;
    while (n > 0) {
        if (self->x30 <= 0) {
            break;
        }
        if (func_battle_01F45978(self, 0x20) == 0) {
            break;
        }
        self->x30--;
        n--;
    }
    func_battle_01F458E0(self);
}

void func_battle_01F457F8(BtBtlmapInfo2 *self)
{
    func_battle_01F45820(self);
    func_battle_01F458E0(self);
}

struct Bm { short w, h; char *p; };
void func_battle_01F45820(BtBtlmapInfo2 *arg0)
{
    struct Bm *m = (struct Bm *) arg0->x38;
    int x, z;
    int hit = 0;
    char *p;
    arg0->x34 = 0;
    for (z = m->h - 1; z >= 0; z--) {
        for (x = 0; x < m->w; x++) {
            p = &m->p[m->w * z + x];
            if ((*p & 0x70) == 0x20) {
                hit = 1;
                if (*p & 4) {
                    *p &= ~4;
                    arg0->x34++;
                }
            }
        }
        if (hit) {
            break;
        }
    }
    arg0->x30 -= arg0->x34;
}

void func_battle_01F458E0(BtBtlmapInfo2 *self)
{
    int i;
again:
    if (self->x30 > 0) {
        func_battle_01F400F0((BtMapInfo *) &D_battle_01F636D0, 4);
        for (i = 0; i < 4; i++) {
            if (func_battle_01F45978(self, ((int *) &D_battle_01F636D0)[i]) != 0) {
                self->x30--;
                goto again;
            }
        }
    }
}

struct Ma { int x0; char *p; };
int func_battle_01F45978(BtBtlmapInfo2 *arg0, int arg1)
{
    struct Ma *m = (struct Ma *) arg0->x38;
    int k = func_0010CC00(arg0->x3C);
    int i;
    char *p;
    i = 0;
    if (arg0->x3C > 0) {
        do {
        p = &m->p[k];
        k++;
        if (k >= arg0->x3C) {
            k = 0;
        }
        if ((*p & 0x70) == arg1 && (*p & 4)) {
            *p &= ~4;
            return 1;
        }
        } while (++i < arg0->x3C);
    }
    return 0;
}
