#include "common.h"
#include "battle.h"

int func_battle_01F56F18(int a, int b, int c)
{
    int on = c != 0;
    int sel = func_0014DAB0(a, b, 3, 2, -1);
    func_0014E258(sel, 4, 0);
    func_0014DCB0(sel, "は　い");
    func_0014DCB0(sel, "いいえ");
    on = func_0014DDF8(sel, on);
    func_0014DC50(sel);
    return on != 0;
}
