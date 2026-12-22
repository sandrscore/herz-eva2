#include "common.h"
#include "battle.h"

void func_battle_01F5A258(int a, BtChrselInfo *self)
{
    struct It { void *x0; int x4, x8; unsigned char xC, xD, xE, xF, x10; unsigned short x12; } *it;
    struct Hd { char *name; int x4; int (*fn)(int); int xC; } *h = (struct Hd *) self->x0;
    char *m = (char *) func_001596F8(self->x4);
    int i, v;
    for (i = 0; i < self->x14; i++) {
        it = &((struct It *) self->x10)[i];
        if (it->xC != 0 && ((it->x4 | it->x8) & self->x18) && ((struct Hd *) self->x0)->fn(it->x10) * ((struct Hd *) self->x0)->xC > 0) {
            v = it->x12 * a / 100;
            if (v <= 0) {
                v = 1;
            }
            if (v > 0xFFFF) {
                v = 0xFFFF;
            }
            (*(struct It **) (m + 0x23C))[i].x12 = v;
        }
    }
    func_00152ED8(self->x4);
    func_00153D80(self->x4);
    func_0014C760(self->xC);
    func_0014C6B0(self->xC, "%s\n%s\n%-18s%6d\n", func_0015C110(self->x4), ((struct Hd *) self->x0)->name, "ＡＴ", func_00152BC8(self->x4));
    if (self->x8 != 0) {
        func_0014C6B0(self->xC, "%-8sへの友情　%6d\n%-8sへの性愛　%6d\n%-8sへの親愛　%6d\n", func_0015C110(self->x8), func_00152C08(self->x4, self->x8), func_0015C110(self->x8), func_00152C40(self->x4, self->x8), func_0015C110(self->x8), func_00152C78(self->x4, self->x8));
        GM_NO_SIBCALL(a);
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78D68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78D78);

void func_battle_01F5A468(void)
{
    struct Pd { char *name; int mask; int x8, xC; };
    struct Cs { struct Pd *d; int who; int tgt; int win; void *save; int size; int mask; } c;
    int cur = 0;
    int i, r, w, m, n;
    c.who = 0;
    w = func_0014C5D0(0xA, 0xA, 0x14, 1, -1);
    while (1) {
    c.tgt = 0;
    func_0014C760(w);
    func_0014C6B0(w, "誰のパラメータを変更しますか？");
    r = func_battle_01F5A6E0(0x28, 0x32, c.who);
    if (r < 0) {
        break;
    }
    c.who = r;
    func_0014C760(w);
    func_0014C6B0(w, "どのパラメータを変更しますか？");
    m = func_0014DAB0(0x28, 0x32, 0xA, 8, -1);
    for (i = 0; i < 2; i++) {
        func_0014DD50(m, "%s\n", ((struct Pd *) D_battle_01F64660)[i].name);
    }
    cur = func_0014DDF8(m, cur);
    func_0014DC50(m);
    if (cur < 0) {
        break;
    }
    c.d = &((struct Pd *) D_battle_01F64660)[cur];
    c.mask = c.d->mask;
    if (c.mask == 0) {
        func_0014C760(w);
        func_0014C6B0(w, "誰に対して行ないますか？");
        r = func_battle_01F5A6E0(0x28, 0x32, 0);
        if (r < 0) {
            break;
        }
        c.tgt = r;
        c.mask = 1 << r;
    }
    func_0014C760(w);
    func_0014C6B0(w, "記憶強度倍率を％で指定して下さい");
    n = func_00158178(c.who);
    c.save = func_0014A420(n);
    c.size = func_00158108(c.who);
    func_001BCF94(c.save, func_001596F8(c.who)->x23C, n);
    c.win = func_0014C5D0(0x64, 0x64, 0xC, 6, -1);
    m = func_0014F398(0x28, 0x32);
    func_0014F5E8(m, 0);
    func_0014F610(m, 0x186A0);
    func_0014F638(m, 0x64);
    func_0014F730(m, (void (*)(int, void *)) func_battle_01F5A258, &c);
    func_0014F758(m);
    func_0014F500(m);
    func_0014C610(c.win);
    func_0014A530(c.save);
    }
    func_0014C610(w);
}

int func_battle_01F5A6E0(int a, int b, int c)
{
    int r = func_0015B628((char **) D_battle_01F64680, a, b, (c == 0) ? 0 : (c - 1));
    if (r < 0) {
        return r;
    }
    return r + 1;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78EA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78EA8);

struct Ab { char p[0x12]; unsigned short v; };
struct Aw { int x0; int id; int x8, xC; struct Ab *buf; int n; };
struct Ac { char p[0x23C]; struct Ab *t; };
static inline int clampAt(int k)
{
    if (k <= 0) {
        k = 1;
    }
    if (k > 0xFFFF) {
        k = 0xFFFF;
    }
    return k;
}
static inline int clampAt2(int k)
{
    int v = k > 0 ? k : 1;
    return v > 0xFFFF ? 0xFFFF : v;
}
void func_battle_01F5A728(int arg0, int arg1)
{
    struct Aw w;
    struct Ac *c;
    int size, cur, step, i, v;
    int pct = 100;
    int cnt = 200;
    w.id = arg0;
    size = func_00158178(w.id);
    w.buf = (void *) func_0014A420(size);
    w.n = func_00158108(w.id);
    c = (void *) func_001596F8(w.id);
    func_001BCF94(w.buf, c->t, size);
    func_00152ED8(w.id);
    cur = func_00152BC8(w.id);
    if (cur != arg1) {
        step = cur < arg1 ? 1 : -1;
        while (step > 0 ? cur < arg1 : arg1 < cur) {
            pct += step;
            for (i = 0; i < w.n; i++) {
                struct Ab *s = &w.buf[i];
                c->t[i].v = clampAt(s->v * pct / 100);
            }
            func_00152ED8(w.id);
            cnt--;
            cur = func_00152BC8(w.id);
            if (cnt == 0) {
                func_001433A8("btCharaAtSet() too many loop!!\n");
                break;
            }
        }
    }
    func_0014A530(w.buf);
}
