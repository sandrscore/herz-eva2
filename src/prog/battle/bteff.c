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

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteff", D_battle_01F76028);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteff", D_battle_01F76030);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51DA0);

void func_battle_01F51EB8(BtEff *eff)
{
    if (eff != NULL) {
        switch (eff->x4) {
        default:
            func_001051D0(D_battle_01F76028, 0x74, D_battle_01F76030);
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

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51FF8);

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
        func_001051D0(D_battle_01F76028, 0xD1, D_battle_01F76030);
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
