#include "common.h"
#include "battle.h"

void func_battle_01F32F38(int a, BtUnit *unit)
{
    BtInfoInfo6 *info;

    info = func_battle_01F40A50(0x28);
    func_battle_01F30330(unit, (int) info->x14);
    func_battle_01F38648(a, (int) unit, info->x4);
}
