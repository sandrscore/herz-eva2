#include "common.h"
#include "battle.h"

void func_battle_01F24EF8(void)
{
    if (D_battle_01F79CC0 == 0) {
        do {
            hhTaskTrans();
        } while (D_battle_01F79CC0 == 0);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F24F38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E228);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E240);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F24FE8);

void func_battle_01F25150(void)
{
    if (D_battle_01F603DC != -1) {
        func_0016FDD0();
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25188);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25408);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E258);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E260);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F255E8);

void func_battle_01F25838(void)
{
    if (D_battle_01F79740 == 7) {
        if (D_battle_01F603D4 == 0x1D0) {
            func_battle_01F258A8(1);
        }
        if (D_battle_01F603D4 == 0x1EF) {
            func_battle_01F258A8(0);
        }
        D_battle_01F603D4++;
    }
}

void func_battle_01F258A8(int a)
{
    HHObject *obj;

    obj = D_battle_01F79708;
    do {
        if (obj->objtype == 0x4C4D) {
            func_00135C80(obj, a);
        } else {
            obj->flags = (obj->flags & ~0x1000) | ((a & 1) << 0xC);
        }
        obj = func_00122A38(obj);
    } while (obj != D_battle_01F79708);
}

void func_battle_01F25950(HHObject *obj, int *p)
{
    int n;

    n = *p - 1;
    *p = n;
    if (n <= 0) {
        func_0012A5B0(0, 0, 0);
        func_0012A5B0(0, 1, 0);
        hhObjectDestroy(obj);
        D_battle_01F7973C = NULL;
    }
}

void func_battle_01F259B8(void)
{
    if (D_battle_01F79CC8 == 0) {
        do {
            hhTaskTrans();
        } while (D_battle_01F79CC8 == 0);
    }
    if (D_battle_01F603DC != -1) {
        hhTaskKill((HHTask *) D_battle_01F603DC);
        D_battle_01F603DC = -1;
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25A28);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25B90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F25F10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E2F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E300);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E308);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E310);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E318);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E330);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F26248);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemo", D_battle_01F6E338);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F265D0);

static inline void btNoteSet(HHObject *o, void (*f)(HHObject *, void *, int, int))
{
    if (o->note_func != NULL) {
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    }
    o->note_func = f;
    o->notemask |= 8;
}
void func_battle_01F26958(HHObject *arg0)
{
    HHObject *o;
    HHObject *p;
    for (o = func_00122A38(arg0); o != arg0; o = func_00122A38(o)) {
        if (o->objtype == 0x4C4D) {
            p = *(HHObject **) o->work;
        } else {
            p = o;
        }
        btNoteSet(p, (void (*)(HHObject *, void *, int, int)) func_battle_01F25B90);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F26A10);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F26C30);

int func_battle_01F28358(void)
{
    return D_battle_01F79714;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F28368);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F285F8);

void func_battle_01F287F0(int a, int b)
{
    char *ptr;

    if (D_battle_01F603D0 != 0) {
        func_00114F88(D_battle_01F603D0);
    }
    if (a == 2) {
        switch (b) {
        case 0:
            ptr = "btldemo/dayg.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 1:
            ptr = "btldemo/eveningg.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 2:
            ptr = "btldemo/nightg.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        }
    } else {
        switch (b) {
        case 0:
            ptr = "btldemo/dayn.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 1:
            ptr = "btldemo/eveningn.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        case 2:
            ptr = "btldemo/nightn.har";
            D_battle_01F603D0 = hhFileArchiveLoad(ptr);
            return;
        }
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemo", func_battle_01F28910);

void func_battle_01F28A40(void)
{
    int i;
    func_battle_01F25150();
    func_battle_01F25A28();
    D_battle_01F79714 = 0;
    func_001433A8("Demo Abort\n");
    GM_NO_SIBCALL(i);
}

void func_battle_01F28A78(int a)
{
    func_battle_01F26C30((BtDemotInfo *) a);
    D_battle_01F603D8 = 1;
}
