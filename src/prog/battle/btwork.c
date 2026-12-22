#include "common.h"
#include "battle.h"

void func_battle_01F44EC8(BtWork *work)
{
    func_battle_01F43360(&work->x104);
    func_battle_01F43360(&work->xE0);
    func_battle_01F45548();
}

struct Sq { short x, z; };
struct Wk { int x0; short x4; void *u[3]; int t[3]; int pad[3]; struct Sq sq[3]; };
void func_battle_01F44EF8(BtWork *arg0)
{
    int i;
    arg0->x4 = 0;
    for (i = 0; i < 3; i++) {
        ((struct Wk *) arg0)->t[i] = 0;
        ((struct Wk *) arg0)->u[i] = NULL;
        ((struct Wk *) arg0)->sq[i].x = -1;
        ((struct Wk *) arg0)->sq[i].z = -1;
    }
}

int func_battle_01F44F58(BtWork *work, int b)
{
    if (btFlagGet(&work->x0, 1) && b == func_00159D20()) {
        return 0;
    }
    return func_battle_01F44FC8((BtAuto1Info *) work, b);
}

#define W ((BtWork *) arg0)
struct Wv { short pad[2]; short n; short p6; int a[3]; void *b[3]; };
int func_battle_01F44FC8(BtAuto1Info *arg0, int arg1)
{
int i, k;
if (W->x4 >= 3) {
return 0;
}
k = func_0015CD38(arg1);
for (i = 0; i < W->x4; i++) {
if (W->x8[i] == k) {
return 0;
}
}
W->x8[W->x4] = k;
((struct Wv *) arg0)->b[W->x4] = (void *) arg1;
W->x4++;
return 1;

}

void func_battle_01F450A0(BtWork *work2)
{
    struct Wk { int x0; short x4, x6; int x8[3]; int x14[3]; int x20[3]; int x2C[3]; short x38[4]; int x40[9]; BtCell x64[9]; int x88; BtCell x8C[4]; } *w = (struct Wk *) work2;
    int i;
    func_001433A8("------------work(%p)\n", w);
    func_001433A8("entry_num:%d\n", w->x4);
    func_001433A8("enemy_num:%d\n", w->x6);
    for (i = 0; i < w->x4; i++) {
        func_001433A8("EVA%d:%s %s %s at%s pow:%d\n", i, func_battle_01F566B0(w->x8[i]), func_battle_01F560E0(w->x14[i]), func_battle_01F41710(w->x20[i]), func_battle_01F42468((BtMiscInfo *) &w->x2C[i]), w->x38[i]);
    }
    for (i = 0; i < w->x6; i++) {
        func_001433A8("AGL%d:%s at%s\n", i, func_battle_01F566B0(w->x40[i]), func_battle_01F42468((BtMiscInfo *) &w->x64[i]));
    }
    func_001433A8("unf_num:%d\n", w->x88);
    for (i = 0; i < w->x88; i++) {
        func_001433A8("UNF%d:at%s\n", i, func_battle_01F42468((BtMiscInfo *) &w->x8C[i]));
    }
}

int func_battle_01F45298(BtWork *work, int b)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (work->x8[i] == b) {
            return i;
        }
    }
    return -1;
}

int func_battle_01F452E0(BtWork *work, int b)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (work->x14[i] == b) {
            return i;
        }
    }
    return -1;
}

void func_battle_01F45328(BtWork *work, int b)
{
    work->x128 += b;
}

int func_battle_01F45338(BtWork *work)
{
    if (!btFlagGet(&work->x2, 1)) {
        if (work->x128 < 100) {
            return 0;
        }
        if (work->x128 < 300) {
            return 1;
        }
    }
    return 2;
}

void func_battle_01F45370(BtWork *work, int b, int c)
{
    btFlagOn(&work->x2, 1);
    func_battle_01F57260(b);
    func_0015CF78(func_0015CD38(b));
    if (c == 0) {
        func_battle_01F29E38(b);
    } else {
        func_battle_01F29C40(b);
    }
}

struct Dw { char pad[0xB0]; int dmg[3]; int day[3]; };
void func_battle_01F453E8(BtWork *arg0, int arg1, int arg2, int arg3)
{
    int idx;
    func_001433A8("btWorkEvaDamageSet(work:%p,uid:%s,dmg:%d,day:%d)\n", arg0, func_battle_01F566B0(arg1), arg2, arg3);
    idx = func_battle_01F45298(arg0, arg1);
    if (idx < 0) {
        func_001051D0("btwork.c", 0x12E, "idx>=0");
    }
    ((struct Dw *) arg0)->dmg[idx] = arg2;
    ((struct Dw *) arg0)->day[idx] = arg3;
    func_0015C8C0((int) (arg2 * 0.25f));
}
