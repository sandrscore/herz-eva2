#include "common.h"
#include "battle.h"

void func_battle_01F589F0(void)
{
    func_00110600(0xE);
    func_00110780();
}

void func_battle_01F58A10(void)
{
    func_00110600(0x17);
    func_00110780();
}

void func_battle_01F58A30(void)
{
    func_00110600(0x18);
    func_00110780();
}

void func_battle_01F58A50(void)
{
    func_001382D8();
    D_battle_01FE5D54 = 0;
}

void func_battle_01F58A78(void)
{
    func_001382D8();
}

void func_battle_01F58A90(int a)
{
    if (D_battle_01FE5D54 != 0) {
        D_battle_01FE5D54 = 0;
        func_battle_01F58B60(2, a);
    }
}

void func_battle_01F58AD0(int a)
{
    if (D_battle_01FE5D54 != 1) {
        D_battle_01FE5D54 = 1;
        func_battle_01F58BF8(2, a);
    }
}

void func_battle_01F58B18(void)
{
    D_battle_01FE5D54 = 0;
    func_00138838(2);
}

void func_battle_01F58B38(void)
{
    D_battle_01FE5D54 = 1;
    func_00138528(2, 0xFF);
}

void func_battle_01F58B60(int a, int b)
{
    int n;
    int n2;
    int n3;
    int n4;

    n2 = b - 1;
    n4 = 0;
    n3 = (n2 < 0) ? 0 : n2;
    while (1) {
        if (n3 >= n4) {
            n = n4;
            n4 += 1;
            func_00138528(a, func_0014FAA0(0xFF, 0, n, n3));
            hhTaskTrans();
            if (func_battle_01F42DD8() != 0) {
                func_00138528(a, 0);
                hhTaskTrans();
                break;
            }
            continue;
        }
        break;
    }
}

void func_battle_01F58BF8(int a, int b)
{
    int n;
    int n2;
    int n3;
    int n4;

    n2 = b - 1;
    n4 = 0;
    n3 = (n2 < 0) ? 0 : n2;
    while (1) {
        if (n3 >= n4) {
            n = n4;
            n4 += 1;
            func_00138528(a, func_0014FAA0(0, 0xFF, n, n3));
            hhTaskTrans();
            if (func_battle_01F42DD8() != 0) {
                func_00138528(a, 0xFF);
                hhTaskTrans();
                break;
            }
            continue;
        }
        break;
    }
}

void func_battle_01F58C90(int a, int b)
{
    int n;
    int n2;
    int n3;
    int n4;

    n2 = b - 1;
    n4 = 0;
    n3 = (n2 < 0) ? 0 : n2;
    while (1) {
        if (n3 >= n4) {
            n = n4;
            n4 += 1;
            func_00138318(a, func_0014FAA0(0xFF, 0, n, n3));
            hhTaskTrans();
            if (func_battle_01F42DD8() != 0) {
                func_00138318(a, 0);
                hhTaskTrans();
                break;
            }
            continue;
        }
        break;
    }
}

void func_battle_01F58D28(int a, int b)
{
    int n;
    int n2;
    int n3;
    int n4;

    n2 = b - 1;
    n4 = 0;
    n3 = (n2 < 0) ? 0 : n2;
    while (1) {
        if (n3 >= n4) {
            n = n4;
            n4 += 1;
            func_00138318(a, func_0014FAA0(0, 0xFF, n, n3));
            hhTaskTrans();
            if (func_battle_01F42DD8() != 0) {
                func_00138318(a, 0xFF);
                hhTaskTrans();
                break;
            }
            continue;
        }
        break;
    }
}

int func_battle_01F58DC0(int a, int b)
{
    int n;
    int n3;

    func_0015CE70(a, b);
    n = func_0015CCC0(a);
    n3 = func_battle_01F58E38(b);
    if ((n3 != 0) && (func_00182DB8(n) == 0)) {
        func_00182D48(n, n3);
    }
    return n3;
}

int func_battle_01F58E38(int a)
{
    int n;
    int n3;

    n3 = 0;
    if (a >= 0x10) {
        if (a < 0x20) {
            n = 1;
            n3 = func_00152690(n, 6);
        } else if (a < 0x40) {
            n = 2;
            n3 = func_00152690(n, 6);
        } else if (a < 0x64) {
            n = 6;
            n3 = func_00152690(n, 6);
        } else {
            n3 = func_0010CC00(0xE) + 0x25;
        }
    }
    return n3;
}

int func_battle_01F58EC0(int a, int b)
{
    int n;
    int n2;

    n2 = func_0015D150(a);
    n = n2 - b;
    return func_0015D0F0(a, (int) (((n < 0) ? 0 : n) * 0x64) / n2);
}

int func_battle_01F58F28(int a, int b)
{
    if (func_001681F8(a) != 0) {
        return 4;
    }
    return func_00166EA8(b);
}

void func_battle_01F58F68(Event *ev, void *p)
{
    switch (func_battle_01F28F60()) {
    case 0:
        ev->x58 = 0;
        break;
    case 2:
        ev->x58 = 1;
        break;
    case 1:
        if (ev->x0 == 1 && ev->x4 == 0x5E) {
            ev->x58 = 2;
        } else {
            ev->x58 = 0;
        }
        break;
    }
    ev->x2C = func_battle_01F44958() + 2;
    func_0016FDE8(ev, p);
    func_00180038((EvEnd *) ev, (EvResult *) p);
}

int func_battle_01F59020(int a)
{
    switch (a) {
    case 13:
        if (func_battle_01F449A0() == 0xB) {
            break;
        }
    case 1:
    case 2:
    case 3:
    case 15:
        return func_0015D390(a);
    }
    return 0;
}

int func_battle_01F590B0(void)
{
    return func_battle_01F59110(D_battle_01F644C8);
}

void func_battle_01F590D0(void)
{
    func_battle_01F59110(D_battle_01F644D8);
}

void func_battle_01F590F0(void)
{
    func_battle_01F59110(D_battle_01F644E0);
}

int func_battle_01F59110(int *p)
{
    int *ptr;
    int n2;

    ptr = p;
    while (1) {
        n2 = *ptr;
        ptr += 1;
        if (n2 != 0x12) {
            if (n2 != 0x11) {
                if (func_00167FF0(n2) != 0) {
                    break;
                }
                continue;
            }
            break;
        }
        break;
    }
    return n2;
}

int func_battle_01F59180(int a)
{
    int n2;

    n2 = 0;
    if (a == 2) {
        n2 = func_00164CA0(0xA07) != 0;
    }
    return n2;
}

int func_battle_01F591B0(int a)
{
    int n2;

    if (func_battle_01F44B80() != 0) {
        return 0;
    }
    n2 = 0;
    if (a == 2) {
        n2 = func_00164CA0(0xA02) != 0;
    }
    return n2;
}

void func_battle_01F59200(int a)
{
    int i;
    for (i = 0; i < a; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            break;
        }
    }
}

void func_battle_01F59258(HHObject *obj, int b)
{
    int i;
    func_001213D8(obj, 0);
    for (i = 0; i <= b; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = b;
        }
        func_battle_01F592F0(obj, func_0014FAA0(0, 0xFF, i, b));
        func_001213D8(obj, 1);
    }
}

void func_battle_01F592F0(HHObject *obj, int b)
{
    if (b < 0) {
        b = 0;
    }
    if (b > 0xFF) {
        b = 0xFF;
    }
    b = (b + 1) / 2;
    func_battle_01F593A0(obj, b | (b << 8) | (b << 16) | (b << 24));
    func_001213D8(obj, b != 0);
}

void func_battle_01F59368(HHObject *obj, HHObject *obj2)
{
    func_001214E0(obj, obj2);
    hhObjectGroupMasterSet(obj, obj2);
}

void func_battle_01F593A0(HHObject *obj, int b)
{
    HHObject *o;
    if ((obj->flags >> 11) & 1) {
        o = obj;
        while ((o = func_00122A38(o)) != obj) {
            func_battle_01F59418(o, b);
        }
    }
    func_battle_01F59418(obj, b);
}

int func_battle_01F59418(HHObject *obj, unsigned int b)
{
    switch (obj->objtype) {
    case 0x5250:
        func_00134038(*(int *) obj->work, b);
        return;
    case 0x5854:
        func_00134038(*(int *) (*(HHObject **) ((char *) obj->work + 0x24))->work, b);
    }
}

void func_battle_01F59478(HHObject *obj, int b)
{
    HHObject *o;
    if ((obj->flags >> 11) & 1) {
        o = obj;
        while ((o = func_00122A38(o)) != obj) {
            func_001229B8(o, 8, (~b & 1) * 8);
        }
    }
    func_001229B8(obj, 8, (~b & 1) * 8);
}

int func_battle_01F59510(int a, int b, char *buf)
{
    int r;
    if (func_00161628((unsigned int) a) != 0) {
        r = func_00161198(a, b, buf);
    } else {
        r = func_00161198(-1, b, buf);
    }
    return r;
}

int func_battle_01F59578(int a)
{
    int n;

    n = func_battle_01F41378(a);
    return func_battle_01F59510(n, a, func_battle_01F40B80(a));
}

int func_battle_01F595C0(int a)
{
    return (int) (((float) a * 360.0f * 0.00001525879f) + 0.5f);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78908);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78920);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78928);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78930);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78940);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78950);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78960);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78970);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78988);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F789A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F789B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F789C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F789D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F789E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F789F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78A00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78A10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78A20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78A30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78A48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78A68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btkira", D_battle_01F78A80);

void func_battle_01F59600(void)
{
    BtKiraInfo2 k;
    char buf[128];
    int cur = 0;
    int w, n;
    D_001DC368 = 0;
    func_battle_01F59C88(&k);
top:
    w = func_0014DAB0(0x4000, 0x4000, 0x14, 0xB, -1);
loop:
    func_0014E3C0(w);
    func_0014DD50(w, "●プレイ開始");
    func_0014DD50(w, "○使徒:%s", func_battle_01F59B00(*(int *) &k));
    n = func_battle_01F59BE0(&k);
    func_0014DD50(w, "○話数:%d…%s", n, func_battle_01F5A0A8((BtKiraInfo3 *) &k, buf));
    func_0014DD50(w, "○出撃:%s", func_battle_01F59FD8((int) &k, buf));
    func_0014DD50(w, "○第３新東京市の施設稼動率:%d％", k.x30);
    func_0014DD50(w, "○ジオフロントの施設稼動率:%d％", k.x34);
    func_0014DD50(w, "○デバッグスイッチ");
    func_0014DD50(w, "○ゲームフラグ設定");
    func_0014DD50(w, "○庵野監督モード:%s", func_battle_01F567B8(k.x38));
    func_0014DD50(w, "○プレーヤ選択:%s", func_battle_01F560E0(k.x3C));
    func_0014DD50(w, "○背景タイプ:%s", func_battle_01F56AE8(k.x40));
    cur = func_0014DDF8(w, cur);
    func_0014E4A0(w);
    switch (cur) {
    case 0:
        func_0014DC50(w);
        func_battle_01F57228();
        func_battle_01F571F8();
        func_battle_01F59D10((BtKiraInfo4 *) &k, D_battle_01F632C0);
        goto top;
    case 1:
        func_battle_01F598C0((int *) &k);
        break;
    case 2:
        if (func_battle_01F59B70(*(int *) &k) >= 0) {
            func_0010FBB0(0x3E);
        } else {
            func_battle_01F59C40((int *) &k + 1);
        }
        break;
    case 3:
        func_battle_01F59950(&k);
        break;
    case 4:
        func_battle_01F59C68(&k.x30);
        break;
    case 5:
        func_battle_01F59C68(&k.x34);
        break;
    case 6:
        func_battle_01F42338();
        break;
    case 7:
        func_battle_01F3E3D0();
        break;
    case 8:
        func_battle_01F5A190((BtKiraInfo5 *) &k);
        break;
    case 9:
        func_battle_01F5A1B0((BtKiraInfo6 *) &k);
        break;
    case 10:
        func_battle_01F5A1D8((BtKiraInfo7 *) &k);
        break;
    }
    func_0014E438(w);
    goto loop;
}

void func_battle_01F598C0(int *p)
{
    int n;
    int n2;
    int n3;
    int i;

    n = func_0014DAB0(0x4000, 0x4000, 0x10, 8, -1);
    for (i = 0; i < 0x16; i++) {
        n3 = i;
        func_0014DD50(n, func_battle_01F59B00(n3));
    }
    n2 = func_0014DDF8(n, *p);
    if (n2 >= 0) {
        *p = n2;
    }
    func_0014DC50(n);
}

void func_battle_01F59950(BtKiraInfo2 *self)
{
    struct Ki { int x0, x4; int on[5]; int val[5]; } *s = (struct Ki *) self;
    int cur = 0, i, n;
    int m = func_0014DAB0(0x4000, 0x30, 0xA, 6, -1);
loop:
        func_0014E3C0(m);
        for (i = 0; i < 5; i++) {
            func_0014DD50(m, "%s%s(%d)", func_battle_01F42448(s->on[i]), func_battle_01F560E0(D_battle_01F64648[i]), s->val[i]);
        }
        func_0014DD50(m, "　ＡＴ変更");
        cur = func_0014DDF8(m, cur);
        if (cur == 5) {
            func_0014E4A0(m);
            func_battle_01F5A468();
            func_0014E438(m);
            func_battle_01F5A1F8(self);
            goto loop;
        }
        if (cur >= 0) {
            s->on[cur] = !s->on[cur];
            goto loop;
        }
        n = 0;
        for (i = 0; i < 5; i++) {
            if (s->on[i]) {
                n++;
            }
        }
        if (!(n >= 1 && n <= 3)) {
        func_0010FBB0(0x3E);
        goto loop;
    }
    func_0014DC50(m);
}

struct Btl { int x[4]; };
int func_battle_01F59B00(int arg0)
{
    if (arg0 < 0) {
        func_001051D0("btkira.c", 0x110, "btlid>=0");
    }
    if (arg0 >= 0x16) {
        func_001051D0("btkira.c", 0x111, "btlid<Arraysize(btlpar)");
    }
    return ((struct Btl *) D_battle_01F644E8)[arg0].x[0];
}

int func_battle_01F59B70(int arg0)
{
    if (arg0 < 0) {
        func_001051D0("btkira.c", 0x11C, "btlid>=0");
    }
    if (arg0 >= 0x16) {
        func_001051D0("btkira.c", 0x11D, "btlid<Arraysize(btlpar)");
    }
    return ((struct Btl *) D_battle_01F644E8)[arg0].x[3];
}

int func_battle_01F59BE0(BtKiraInfo2 *self)
{
    int n2;

    n2 = func_battle_01F59B70(self->x0);
    if (n2 == -1) {
        n2 = self->x4;
    }
    return n2;
}

int func_battle_01F59C20(BtKiraInfo3 *self)
{
    return (&D_battle_01F644F0)[self->x0 * 4];
}

void func_battle_01F59C40(int *p)
{
    int n;

    n = *p + 1;
    *p = n;
    if (n >= 0x11) {
        *p = 1;
    }
}

void func_battle_01F59C68(int *p)
{
    int n;

    n = *p + 0xA;
    *p = n;
    if (n >= 0x65) {
        *p = 0;
    }
}

void func_battle_01F59C88(BtKiraInfo2 *self)
{
    int i;
    self->x0 = 0;
    self->x4 = 1;
    self->x30 = 0x64;
    self->x34 = 0x64;
    for (i = 0; i < 5; i++) {
        self->x8[i] = i < 3;
        self->x1C[i] = 0x32;
    }
    self->x38 = func_00167EE0();
    self->x3C = func_00159D20();
    self->x40 = func_battle_01F28F60();
    func_battle_01F5A1F8(self);
}

void func_battle_01F59D10(BtKiraInfo4 *self, BtWork *work)
{
    struct Ks { int x0; int x4; int x8[5]; int x1C[5]; int x30, x34, x38; char *x3C; int x40; } *s = (struct Ks *) self;
    struct Kt { int x0, x4, x8, xC; } *t;
    int i;
    int *d = (int *) D_battle_01FE5D9C;
    func_00159D30(s->x3C, "btlset_apply");
    t = &((struct Kt *) D_battle_01F644E8)[s->x0];
    d[0] = t->x4;
    d[1] = t->x8;
    if (t->xC > 0) {
        d[2] = t->xC;
    } else {
        d[2] = s->x4;
    }
    func_battle_01F44868(D_battle_01FE5D58);
    for (i = 0; i < 5; i++) {
        func_battle_01F59F68(((int *) D_battle_01F64648)[i], s->x8[i], s->x1C[i]);
    }
    func_0017F9E8(0, s->x30);
    func_0017F9E8(1, s->x34);
    func_00167F00(s->x38);
    func_battle_01F290A0(s->x40);
    func_001382D8();
    func_battle_01F44D08(work);
    func_battle_01F59E68(self, work);
    func_battle_01F4CF38(work->xDC->x8->x0);
    func_battle_01F00828(work);
    func_battle_01F44EC8(work);
}

struct KrOn { int x0, x4; int on[5]; };
void func_battle_01F59E68(BtKiraInfo4 *arg0, BtWork *arg1)
{
    int i;
    func_battle_01F44EF8(arg1);
    for (i = 0; i < 5; i++) {
        if (((int *) D_battle_01F64648)[i] == func_00159D20()) {
            if (((struct KrOn *) arg0)->on[i] != 0) {
                func_battle_01F44F58(arg1, ((int *) D_battle_01F64648)[i]);
            }
            break;
        }
    }
    for (i = 0; i < 5; i++) {
        if (((struct KrOn *) arg0)->on[i] != 0) {
            func_battle_01F44F58(arg1, ((int *) D_battle_01F64648)[i]);
        }
    }
    arg1->x0 |= 4;
}

void func_battle_01F59F68(int a, int b, int c)
{
    int n;

    if (b != 0) {
        n = func_0015CD38(a);
        func_0015D190(n, func_0015D150(n));
        func_battle_01F42B78(a, 1);
        return;
    }
    func_battle_01F42B78(a, b);
}

struct Kr { int x0, x4; int n[5]; int m[5]; };
char *func_battle_01F59FD8(int arg0, char *arg1)
{
    struct Kr *k = (struct Kr *) arg0;
    char *p = arg1;
    int i;
    int n = 0;
    int id;
    arg1[0] = 0;
    for (i = 0; i < 5; i++) {
        if (k->n[i] == 0) {
            continue;
        }
        id = ((int *) D_battle_01F64648)[i];
        n++;
        p += func_001BE248(p, "%s(%d)", func_battle_01F560E0(id), k->m[i]);
        if (n >= 3) {
            break;
        }
    }
    return arg1;
}

__asm__(".align 3");

void *func_battle_01F5A0A8(BtKiraInfo3 *self, char *buf)
{
    int n;
    int n2;
    int n3;
    int n4;
    int n5;

    n2 = (&D_battle_01F644EC)[self->x0 * 4];
    n3 = func_battle_01F59BE0(self);
    n5 = func_battle_01F59C20(self);
    n4 = func_battle_01F417B8(n2, n3, n5);
    n = (int) ((func_battle_01F418F8(n2, n3, n5) + 0.005f) * 100.0f);
    func_001BE248(buf, "耐久%d,ｼﾝｸﾛ%d,速度%dM/秒", n4, n, func_battle_01F41A38(n2, n3, n5));
    return buf;
}

void func_battle_01F5A190(BtKiraInfo5 *self)
{
    int n;

    n = self->x38 + 1;
    self->x38 = n;
    if (n >= 0xC) {
        self->x38 = 0;
    }
}

void func_battle_01F5A1B0(BtKiraInfo6 *self)
{
    int n;

    n = self->x3C + 1;
    self->x3C = n;
    if (n >= 0x10) {
        self->x3C = 1;
    }
}

void func_battle_01F5A1D8(BtKiraInfo7 *self)
{
    int n;

    n = self->x40 + 1;
    self->x40 = n;
    if (n >= 3) {
        self->x40 = 0;
    }
}

void func_battle_01F5A1F8(BtKiraInfo2 *self)
{
    int n;
    int i;

    for (i = 0; i < 5; i += 1) {
        n = D_battle_01F64648[i];
        self->x1C[i] = func_00152BC8(n);
    }
}
