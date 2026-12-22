#include "common.h"
#include "battle.h"

void func_battle_01F32F90(BtDefobjInfo *self, int b)
{
    BtCable *cable;

    if (func_battle_01F40318(&self->x60, b + 0x60) < 0.2f) {
        cable = self->xA4;
        if (cable == NULL) {
            cable = func_battle_01F52DA8(self, b);
            self->xA4 = cable;
        }
        func_battle_01F530C0((BtDefobjInfo2 *) cable, b);
        return;
    }
    func_battle_01F33020((Bt69Info *) self, b);
}

void func_battle_01F33020(Bt69Info *self, int b)
{
    BtDefobjInfo3 *info;

    info = self->xA4;
    if ((info != NULL) && (func_battle_01F53110(info, b) != 0)) {
        func_battle_01F52E20((BtCable *) self->xA4);
        self->xA4 = NULL;
    }
}
