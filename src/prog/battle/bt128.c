#include "common.h"
#include "battle.h"

void func_battle_01F55B50(void)
{
    int i;
    float r;
    D_battle_01FE5BB8 = NULL;
    for (i = 0; i < 5; i++) {
        func_battle_01F55BE8(&D_battle_01FE5B40[i]);
    }
    r = func_battle_01F40A50(0x28)->xC;
    D_battle_01FE5BBC = r;
}

void func_battle_01F55BB8(void)
{

}

BtRing *func_battle_01F55BC0(void)
{
    BtRing *n;

    n = D_battle_01FE5BB8;
    if (n != NULL) {
        D_battle_01FE5BB8 = n->x0;
        n->x10 = 0;
    }
    return n;
}

void func_battle_01F55BE8(BtRing *ring)
{
    ring->x0 = D_battle_01FE5BB8;
    D_battle_01FE5BB8 = ring;
}

BtRing *func_battle_01F55C00(BtUnit *unit, int b)
{
    BtRing *n;

    n = func_battle_01F55BC0();
    if (n != NULL) {
        func_battle_01F55DA0(n, unit, b);
    }
    return n;
}

void func_battle_01F55C58(BtRing *ring)
{
    func_battle_01F55E20(ring);
    func_battle_01F55BE8(ring);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt128", func_battle_01F55C80);

void func_battle_01F55DA0(BtRing *ring, BtUnit *unit, int c)
{
    int n;
    int n2;

    ring->x4 = unit;
    ring->x8 = c;
    n = hhObjectCreate();
    ring->xC = n;
    hhObjectEulerSet((HHObject *) n, 0x4000, 0, 0);
    n2 = func_battle_01F4C050(0x6D, 0x1554, 0x40808080, D_battle_01FE5BBC);
    ring->x10 = n2;
    func_battle_01F4C448((void *) n2, (HHObject *) ring->xC);
    func_battle_01F4C810((BtMapInfo9 *) ring->x10, 0);
    ring->x14 = 0;
}

void func_battle_01F55E20(BtRing *ring)
{
    hhObjectDestroy((HHObject *) ring->xC);
    ring->xC = 0;
    func_battle_01F4C0D0(ring->x10);
    ring->x10 = 0;
}
