#include "common.h"
#include "im.h"

/* Overlay entry: the free-roaming part of the game. */

struct MemStat {
    int used, free, total, maxfree, large;
    int count;
};

struct GmBattleEvent {
    int (*fn0)(int);
    void (*fn1)(void);
    int (*fn2)(void);
};

extern int func_free_01F3EB68(int);
extern void func_free_01F2F7A8(void);
extern unsigned char D_0038C0B8[2];

GmBattleEvent D_free_01F7DAC0 = {func_free_01F3EB68, func_free_01F2F7A8, func_free_01F31678};

int func_free_01F00000(FreeWork *work)
{
    MemStat before, after;
    int next, ready;

    func_0011A0D0(2);
    hhTaskSleep(4);
    func_0014AF30(&before);
    hhTaskSleep(4);
    func_00165720();
    switch (func_0015C5A0()) {
    case 3:
    case 5:
        func_0017F5C0();
        break;
    }
    next = 3;
    func_0015D880(&D_free_01F7DAC0);
    func_free_01F1E5C0(work);
    ready = func_free_01F1FA18();
    func_free_01F1E160(&D_001D3914);
    if (ready) {
        func_00169BE0("overlay_main", 4, 60);
        if (!func_free_01F1E5B0()) {
            func_0015AAD0(0);
            func_free_01F31100();
        }
        next = func_free_01F1E438();
        func_free_01F1FF88();
    }
    func_00169D78();
    func_001382D8();
    func_0012A4B8(0, 0x20, 0);
    D_0038C0B8[1] = 0;
    func_free_01F1E5F0();
    func_0015C968();
    func_0015D8A8();
    if (next == 2)
        func_0017F5C0();
    if (func_free_01F1E6D0(work))
        func_001433A8("戦闘引数が不正です。\n");
    if (next == 3)
        func_001433A8("次の使徒は %d(%s) です。\n", work->uid, func_0015D7F8(work->uid));
    if (next != 2)
        func_001BD148(work->arg, 0, sizeof(work->arg));
    hhTaskSleep(4);
    func_0014AF30(&after);
    hhTaskSleep(4);
    return next;
}
