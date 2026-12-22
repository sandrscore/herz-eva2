#include "common.h"
#include "battle.h"

void func_battle_01F11370(BtTabrisInfo *self, BtUnit *unit)
{
    self->x0 = unit;
    func_battle_01F35DD0(&self->x4, unit);
    self->x2C = 0.256f;
}

void func_battle_01F113B0(int a)
{
    func_battle_01F35E20(a + 4);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bttabris", func_battle_01F113C8);

void func_battle_01F115D8(int a, HHObject *obj)
{

    hhTextCls(obj);
    hhTextPrintf(obj, "shinji_at = %d\nkaworu_will = %d", func_00152BC8(1), func_battle_01F2BC10(D_battle_01F5AE98));
}

int func_battle_01F11640(BtEnv *env, BtWork *work)
{
    int r;
    func_battle_01F12AD8(env, work);
    func_battle_01F11788();
    switch ((unsigned int) D_battle_01F5AE78) {
    default:
        if (D_001D3914 == 1) {
            func_battle_01F41F58("戦闘は終了していません！バグ入ってます");
        }
        func_001051D0("bttabris.c", 0x4C, "0");
    case 3:
        if (D_001D3914 == 1) {
            func_battle_01F41F58("カヲルと和解しました");
        }
        r = 0;
        func_battle_01F29670();
        func_00164C18(0xA00, 1);
        break;
    case 4:
        if (D_001D3914 == 1) {
            func_battle_01F41F58("カヲルを殺害しました");
        }
        r = 1;
        func_battle_01F296A8();
        func_battle_01F57260(0xF);
        break;
    case 5:
        if (D_001D3914 == 1) {
            func_battle_01F41F58("戦闘に敗北しました");
        }
        r = 2;
        break;
    }
    func_battle_01F12FB8();
    func_001382D8();
    return r;
}
