#include "common.h"
#include "battle.h"

void func_battle_01F51D50(void)
{
    int i;
    BtEff *e = (BtEff *) D_battle_01FE56E0;
    D_battle_01FE59E0 = NULL;
    for (i = 0; i < 64; i++) {
        *(BtEff **) e = D_battle_01FE59E0;
        D_battle_01FE59E0 = e;
        e = (BtEff *) ((char *) e + 0xC);
    }
}

void func_battle_01F51D98(void)
{

}

static inline BtEff *btEffAlloc(void)
{
    BtEff *e = D_battle_01FE59E0;
    if (e != NULL) {
        D_battle_01FE59E0 = e->x0;
        e->x8 = 0;
        e->x5 = 0;
    }
    return e;
}
BtEff *func_battle_01F51DA0(int arg0, BtPos *arg1)
{
    BtEff *e = btEffAlloc();
    int k;
    if (e != NULL) {
        e->x4 = arg0;
        switch (arg0) {
        default:
            func_001051D0("bteff.c", 0x56, "0");
        case 0:
            e->x8 = func_battle_01F52950(arg1);
            func_00127648((HHObject *) e->x8);
            break;
        case 1:
            e->x8 = func_battle_01F521F8(arg1);
            func_battle_01F52358((HHObject *) e->x8);
            break;
        case 2:
            k = 0;
            goto mk;
        case 3:
            k = 1;
            goto mk;
        case 4:
            k = 2;
mk:
            e->x8 = func_battle_01F532F0(arg1, k);
            func_00127648((HHObject *) e->x8);
            break;
        }
        btFlagOn((char *) &e->x5, 0);
        func_battle_01F51FA8(e, 1);
    }
    return e;
}

void func_battle_01F51EB8(BtEff *eff)
{
    if (eff != NULL) {
        switch (eff->x4) {
        default:
            func_001051D0("bteff.c", 0x74, "0");
        case 1:
            hhObjectDestroy((HHObject *) eff->x8);
            break;
        case 0:
            hhObjectDestroy((HHObject *) eff->x8);
            break;
        case 2:
        case 3:
        case 4:
            hhObjectDestroy((HHObject *) eff->x8);
            break;
        }
        eff->x0 = D_battle_01FE59E0;
        D_battle_01FE59E0 = eff;
    }
}

void func_battle_01F51F58(BtEff *eff, int b)
{
    if (eff != NULL) {
        btFlagSet((char *) &eff->x5, 0, b);
        func_battle_01F51FF8(eff);
    }
}

void func_battle_01F51FA8(BtEff *eff, int b)
{
    if (eff != NULL) {
        btFlagSet((char *) &eff->x5, 1, b);
        func_battle_01F51FF8(eff);
    }
}

void func_battle_01F51FF8(BtEff *eff)
{
    int on = btFlagGet(&eff->x5, 0) && btFlagGet(&eff->x5, 1);
    switch (eff->x4) {
    default:
        func_001051D0("bteff.c", 0xA8, "0");
    case 1:
        func_001213D8((HHObject *) eff->x8, on);
        return;
    case 0:
        func_001213D8((HHObject *) eff->x8, on);
        return;
    case 2:
    case 3:
    case 4:
        do {
            func_001213D8((HHObject *) eff->x8, on);
        } while (0);
        break;
    }
}

void func_battle_01F520D0(BtEff *eff)
{
    BtEff *eff2;
    BtEff *eff3;

    eff3 = eff;
    if (eff3 != NULL) {
        do {
            eff2 = eff3->x0;
            func_battle_01F51EB8(eff3);
            eff3 = eff2;
        } while (eff3 != NULL);
    }
}

int func_battle_01F52108(BtEff *eff)
{
    switch (eff->x4) {
    default:
        func_001051D0("bteff.c", 0xD1, "0");
    case 1:
        return func_battle_01F52388((HHObject *) eff->x8);
    case 0:
        return func_battle_01F52A70((HHObject *) eff->x8);
    case 2:
    case 3:
    case 4:
        return func_battle_01F533F8((HHObject *) eff->x8);
    }
}
