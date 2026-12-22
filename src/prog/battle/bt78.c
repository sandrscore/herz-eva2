#include "common.h"
#include "battle.h"

typedef struct { long l[22]; } Uc;
int func_battle_01F381F0(BtUnit *arg0, BtUnit *arg1, int arg2)
{
    Uc a = *(Uc *) arg0;
    Uc b = *(Uc *) arg1;
    func_battle_01F382B8((void *) &a, (void *) &b, arg2);
    return ((BtUnit *) &b)->x20 == 0;
}

int func_battle_01F382B8(BtUnit *unit, BtUnit *unit2, int c)
{
    int r = 0, n, s, h;
    btFlagOn(unit2->flag, 45);
    unit->x26 = unit->x24;
    unit2->x26 = unit2->x24;
    s = unit->x28;
    if (btFlagGet(unit->flag, 3)) {
        s = s / 2 + 25;
    }
    n = c * s / 100;
    btFlagOff(unit2->flag, 41);
    btFlagOff(unit2->flag, 42);
    if (unit2->x2A != 0) {
        if (n != 0) {
            btFlagOn(unit2->flag, 42);
        }
        if (n < unit2->x2A) {
            unit2->x2A -= n;
            goto end;
        }
        n -= unit2->x2A;
        unit2->x2A = 0;
        btFlagOn(unit2->flag, 41);
    }
    if (n <= unit2->x24) {
        unit2->x26 -= n;
    } else {
        r = n - unit2->x24;
        unit2->x26 = 0;
        h = unit2->x38 >> 16;
        if (r <= h) {
            unit2->x38 -= r << 16;
        } else {
            n = r - h;
            unit2->x38 = 0;
            if (unit2->x20 != 0) {
                if (btFlagGet(unit2->flag, 30) && n >= unit2->x20) {
                    r -= n;
                    n = unit2->x20 / 2;
                    if (n == 0) {
                        goto end;
                    }
                    r += n;
                }
                if (!btFlagGet(unit2->flag, 18)) {
                    btFlagOn(unit2->flag, 18);
                } else {
                    btFlagOn(unit2->flag, 19);
                }
                btFlagOn(unit2->flag, 46);
                if (n < unit2->x20) {
                    unit2->x20 -= n;
                } else {
                    unit2->x20 = 0;
                }
            }
        }
    }
end:
    return r;
}

int func_battle_01F38468(BtUnit *unit, BtEvaInfo *self, int c, int d)
{
    int n = 0;
    int m;
    c = c * unit->x28 / 100;
    if (self->x2A != 0) {
        if (self->x2A >= c) {
            n = c;
            goto end;
        }
        c -= self->x2A;
        n = self->x2A;
    }
    if (d != 0) {
        m = self->x22 - unit->x22;
        if (m < 0) {
            m = 0;
        }
    } else {
        m = self->x24;
    }
    if (m < c) {
        c -= self->x24;
        n += c;
    }
end:
    return n;
}

void func_battle_01F384E8(BtUnit *unit, int b)
{
    int i, n;
    for (i = 0; i <= b; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = b;
        }
        n = func_0014FAA0(0x80, 0, i, b);
        func_battle_01F36D90(unit, n | (n << 8) | (n << 16) | (n << 24));
        func_battle_01F36CF0(unit, n != 0);
    }
}

void func_battle_01F38598(BtUnit *unit, int b)
{
    int i, n;
    for (i = 0; i <= b; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = b;
        }
        n = func_0014FAA0(0, 0x80, i, b);
        func_battle_01F36D90(unit, (((n | (n << 8)) | (n << 16)) | (n << 24)));
        func_battle_01F36CF0(unit, n != 0);
    }
}
