#include "common.h"
#include "battle.h"

void func_battle_01F54028(void)
{
    D_battle_01FE5AC4 = 0;
    D_battle_01FE5AC8 = 0;
    D_battle_01FE5ACC = 0;
}

void func_battle_01F54048(void)
{
    func_battle_01F540B8();
    func_battle_01F54140();
    func_battle_01F541C8();
}

void func_battle_01F54070(int a)
{
    int n;

    func_battle_01F540B8();
    n = func_battle_01F573A0(a, (int) "rslt_bg.hpt", 0);
    D_battle_01FE5AC4 = n;
    func_001213D8((HHObject *) n, 1);
}

void func_battle_01F540B8(void)
{
    if (D_battle_01FE5AC4 != 0) {
        hhObjectDestroy((HHObject *) D_battle_01FE5AC4);
        D_battle_01FE5AC4 = 0;
    }
}

void func_battle_01F540F8(int a)
{
    int n;

    func_battle_01F54140();
    n = func_battle_01F573A0(a, (int) "im066000.hpt", 0);
    D_battle_01FE5AC8 = n;
    func_001213D8((HHObject *) n, 1);
}

void func_battle_01F54140(void)
{
    if (D_battle_01FE5AC8 != 0) {
        hhObjectDestroy((HHObject *) D_battle_01FE5AC8);
        D_battle_01FE5AC8 = 0;
    }
}

void func_battle_01F54180(int a)
{
    int n;

    func_battle_01F54140();
    n = func_battle_01F573A0(a, (int) "fm033a.hpt", 0);
    D_battle_01FE5ACC = n;
    func_001213D8((HHObject *) n, 1);
}

void func_battle_01F541C8(void)
{
    if (D_battle_01FE5ACC != 0) {
        hhObjectDestroy((HHObject *) D_battle_01FE5ACC);
        D_battle_01FE5ACC = 0;
    }
}
