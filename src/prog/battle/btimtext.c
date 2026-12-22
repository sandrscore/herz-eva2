#include "common.h"
#include "battle.h"

void func_battle_01F58568(BtImtextInfo *self)
{
    int n;

    n = func_00146A10("game/imtext.bin");
    self->x4 = 0;
    self->x0 = n;
    self->x8 = -1;
}

void func_battle_01F585A8(BtImtextInfo2 *self)
{
    func_battle_01F58650(self);
    func_001468F0(self->x0);
}

void func_battle_01F585D0(BtImtextInfo2 *self, int b)
{
    BtMapInfo *info;

    func_001433A8("btImTextLoad( imt:%p,im:%d)\n", self, b);
    func_battle_01F58650(self);
    info = func_0014A420(func_00146988(self->x0, b));
    self->x4 = info;
    func_00146B30(self->x0, b, info);
    self->x8 = func_00147218((KeyHdr *) self->x4);
}

void func_battle_01F58650(BtImtextInfo2 *self)
{
    BtMapInfo *info;
    int n;

    info = self->x4;
    if (info != NULL) {
        func_0014A530(info);
        self->x4 = NULL;
    }
    n = self->x8;
    if (n >= 0) {
        func_00147338(n);
        self->x8 = -1;
    }
}

struct ImTx { int x0; int x4; char x8[24]; };
BtImtextInfo3 *func_battle_01F586A8(BtImtextInfo2 *arg0, int arg1)
{
    struct ImTx *t = (struct ImTx *) func_00147398(arg0->x8, arg1);
    char *a;
    if (t == NULL) {
        t = (struct ImTx *) D_battle_01F64450;
        if (t->x8[0] == 0) {
            __builtin_strcpy(t->x8, "テキストがありません");
        }
        a = func_0015B9A8((arg1 >> 8) & 0xFF);
        func_001433A8("btImTextGet(no:%d,active:%s,passive:%s)\n", arg1 & 0xFF, a, func_0015B9A8((arg1 >> 16) & 0xFF));
    }
    return (BtImtextInfo3 *) t;
}
