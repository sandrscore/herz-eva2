#include "common.h"
#include "battle.h"

struct Ma { int x0, x4; int a; int b; };
struct Oa { int x0, x4, x8; int a; int b; int k; };
/* The original keeps 0x21 in the second parameter's register; the parameter may have been an int.
   See notes/MATCH_AUDIT.md. */
int func_battle_01F29358(BtDemoskInfo2 *arg0, BtEnv *arg1)
{
    BtEnv *env = arg1;
    struct Ma *w = (struct Ma *) env->x208;
    if (func_battle_01F44B80() != 0) {
        arg1 = (BtEnv *) 0x21;
        ((struct Oa *) arg0)->k = (int) arg1;
        ((struct Oa *) arg0)->a = w->a;
        ((struct Oa *) arg0)->b = w->b;
        if (btFlagGet(env->flag, 24) && arg0->x0 != 7) {
            return 1;
        }
    }
    return 0;
}

int func_battle_01F293D0(BtWork *work, int b)
{
    BtCity *city;
    int n2;

    city = work->xDC;
    n2 = 2;
    if (city != &work->x104) {
        n2 = b < ((int) (city->xE * 2) / 3);
    }
    return n2;
}

__asm__(".align 3");

int func_battle_01F29408(void)
{
    unsigned int n;

    n = D_battle_01F60C24 + 1;
    D_battle_01F60C24 = (int) n;
    if (n >= 3U) {
        D_battle_01F60C24 = 0;
    }
    return (&D_battle_01F60C18)[D_battle_01F60C24];
}

int func_battle_01F29448(int a)
{
    int n3;
    unsigned int n2;

    n3 = a;
    n2 = D_battle_01F60C30 + 1;
    D_battle_01F60C30 = (int) n2;
    if (n2 >= 2U) {
        D_battle_01F60C30 = 0;
    }
    if (D_battle_01F60C30 != 0) {
        n3 = (&D_battle_01F60C28)[D_battle_01F60C30];
    }
    return n3;
}

void func_battle_01F29488(BtWork *work)
{
    int n;
    int i;

    for (i = 0; i < 5; i++) {
        n = D_battle_01F60C38[i];
        if (func_battle_01F59020(n) != 0) {
            if (func_battle_01F452E0(work, n) >= 0) {
                if (func_00166DF0(n) != 0) {
                    func_battle_01F2A7F0(0x38, n, 0, 0);
                }
            } else if ((func_battle_01F449A0() == 9) && (func_00166DF0(n) == 0)) {
                func_battle_01F2A7F0(0x35, n, 0, 0);
            }
        }
    }
}

static inline BtMemDat *btMemGet(int mno)
{
    if (!(mno > 0 && mno < 0x4B)) {
        func_001051D0("btmemory.c", 0x7B, "mno>0 && mno<Arraysize(memdata)+1");
    }
    return &(*(BtMemDat (*)[0x4A]) D_battle_01F60528)[mno - 1];
}
void func_battle_01F29570(BtWork *arg0)
{
    int a = 6;
    int b = 0xD;
    int i;
    switch (func_battle_01F449A0()) {
    case 0xB:
        break;
    case 0x1B:
        b = 0x18;
        a = 3;
        break;
    default:
        switch (func_battle_01F45338(arg0)) {
        default:
            func_001051D0("btmemory.c", 0xFB, "0");
        case 0:
            b = 1;
            a = 4;
            break;
        case 1:
            b = 5;
            a = 4;
            break;
        case 2:
            b = 9;
            a = 4;
            break;
        }
        break;
    }
    for (i = 1; i < 0x11; i++) {
        if (func_00167FA0(i) != 0) {
            func_battle_01F2A920(b, a, i, 0, 0);
        }
    }
}

void func_battle_01F29670(void)
{
    func_battle_01F2A7F0(0x13, 1, 0xF, 0);
    func_battle_01F2A7F0(0x14, 0xF, 1, 0);
}

void func_battle_01F296A8(void)
{
    func_battle_01F2A7F0(0x15, 1, 0xF, 0);
}

void func_battle_01F296D0(void)
{
    func_battle_01F2A7F0(0x16, 1, 0, 0);
    func_battle_01F2A7F0(0x17, 4, 0, 0);
}

static inline int unitOut(BtUnit *u)
{
    if (btFlagGet(u->flag, 9)) {
        return 1;
    }
    if (btFlagGet(u->flag, 8)) {
        return 1;
    }
    return !btFlagGet(u->flag, 7);
}
int func_battle_01F29708(BtUnit *arg0, BtUnit *arg1, int arg2)
{
    int p, n, k;
    if (btFlagGet(arg0->flag, 3)) {
        if (!unitOut(arg0)) {
            k = 0x1B;
            if (arg1->x4 == 0xB) {
                k = 0x32;
            }
            p = (int) arg0->xC;
            n = func_battle_01F2A718(arg1->x4);
            func_battle_01F2A7F0(k, p, n, arg2);
            p = (int) arg0->x10;
            if (p != 0) {
                func_battle_01F2A7F0(k, p, n, arg2);
            }
        }
    } else if (btFlagGet(arg1->flag, 3)) {
        if (!unitOut(arg1)) {
            p = (int) arg1->xC;
            n = func_battle_01F2A718(arg0->x4);
            func_battle_01F2A7F0(0x1C, p, n, arg2);
            p = (int) arg1->x10;
            if (p != 0) {
                func_battle_01F2A7F0(0x1C, p, n, arg2);
            }
        }
    }
}

void func_battle_01F29858(BtUnit *unit, BtUnit *unit2)
{
    int a, k, id;
    if (btFlagGet(unit->flag, 3)) {
        a = unit->xC;
        id = 0x1D;
        if (unit2->x4 == 0xB) {
            id = 0x33;
        }
        k = func_battle_01F2A718(unit2->x4);
        func_battle_01F2A7F0(id, a, k, 0);
        if (unit->x8 != 0) {
            func_battle_01F2A7F0(id, unit->x10, k, 0);
        }
    } else if (btFlagGet(unit2->flag, 3)) {
        a = unit2->xC;
        if (!btFlagGet(unit2->flag, 7)) {
            return;
        }
        k = func_battle_01F2A718(unit->x4);
        func_battle_01F2A7F0(0x1E, a, k, 0);
        if (unit2->x8 != 0) {
            func_battle_01F2A7F0(0x1E, unit2->x10, k, 0);
        }
    }
    GM_NO_SIBCALL(unit);
}

void func_battle_01F29958(void)
{
    int n;
    int n2;
    int n3;

    n3 = 1;
    do {
        n2 = func_00167FA0(n3);
        n = n3;
        n3 += 1;
        if (n2 != 0) {
            func_battle_01F2A920(0x20, 4, n, 0, 0);
        }
    } while (n3 < 0x11);
}

void func_battle_01F299B0(void)
{
    int n;
    int n2;
    int n3;

    n3 = 1;
    do {
        n2 = func_00167FA0(n3);
        n = n3;
        n3 += 1;
        if (n2 != 0) {
            func_battle_01F2A920(0x24, 4, n, 0, 0);
        }
    } while (n3 < 0x11);
}

void func_battle_01F29A08(void)
{
    func_battle_01F2A7F0(0x28, 5, 0, 0);
    func_battle_01F2A7F0(0x28, 6, 0, 0);
}

void func_battle_01F29A40(void)
{
    func_battle_01F2A7F0(0x29, 5, 0, 0);
    func_battle_01F2A7F0(0x29, 6, 0, 0);
}

void func_battle_01F29A78(BtUnit *unit)
{
    int n;

    func_battle_01F2A7F0(0x2A, unit->xC, 0, 0);
    n = unit->x10;
    if (n != 0) {
        func_battle_01F2A7F0(0x2A, n, 0, 0);
    }
}

void func_battle_01F29AD8(BtUnit *unit)
{
    int n;

    func_battle_01F2A7F0(0x2B, unit->xC, 0, 0);
    n = unit->x10;
    if (n != 0) {
        func_battle_01F2A7F0(0x2B, n, 0, 0);
    }
}

void func_battle_01F29B38(BtUnit *unit)
{
    int n;
    int n2;
    int i;

    n = unit->xC;
    for (i = 0; i < 5; i++) {
        n2 = D_battle_01F60C50[i];
        if ((func_battle_01F570B8(n2, D_battle_01F632C0) != 0) && (n2 != n)) {
            func_battle_01F2A7F0(0x2C, n2, n, 0);
        }
    }
}

void func_battle_01F29BD0(BtUnit *unit, BtMemoryInfo *self)
{
    int n;

    n = self->xC;
    func_battle_01F2A7F0(0x2D, n, func_battle_01F2A718(unit->x4), 0);
}

void func_battle_01F29C08(void)
{
    func_battle_01F2A7F0(0x2E, 1, 5, 0);
    func_battle_01F2A7F0(0x2F, 5, 1, 0);
}

void func_battle_01F29C40(int a)
{
    int n;
    int i;

    for (i = 1; i < 0x11; i += 1) {
        if ((func_battle_01F570B8(i, D_battle_01F632C0) != 0) && (i != a)) {
            func_battle_01F2A7F0(0x30, i, a, 0);
        }
    }
}

void func_battle_01F29CB8(BtUnit *unit, BtUnit *unit2)
{
    int n;

    n = unit->xC;
    func_battle_01F2A7F0(0x34, n, func_battle_01F2A718(unit2->x4), 0);
}

void func_battle_01F29CF0(void)
{
    func_battle_01F2A7F0(0x36, 5, 0, 0);
    func_battle_01F2A7F0(0x37, 4, 0, 0);
}

void func_battle_01F29D28(void)
{
    int n;
    int n2;
    int n3;

    n3 = 1;
    do {
        n2 = func_00167FA0(n3);
        n = n3;
        n3 += 1;
        if (n2 != 0) {
            func_battle_01F2A920(0x31, 1, n, 0, 0);
        }
    } while (n3 < 0x11);
}

void func_battle_01F29D80(int a)
{
    func_battle_01F2A7F0(0x1F, 4, a, 0);
    func_battle_01F2A7F0(0x4A, a, 4, 0);
}

void func_battle_01F29DC8(int a)
{
    func_battle_01F2A7F0(0x39, 4, a, 0);
    func_battle_01F2A7F0(0x3A, a, 4, 0);
}

void func_battle_01F29E10(int a)
{
    func_battle_01F2A7F0(0x3B, a, 0, 0);
}

void func_battle_01F29E38(int a)
{
    int n;

    n = 1;
    do {
        if ((func_00167FA0(n) != 0) && (n != a)) {
            func_battle_01F2A920(0x3C, 4, n, a, 0);
        }
        n += 1;
    } while (n < 0x11);
}

void func_battle_01F29EA0(BtWork *work)
{
    func_battle_01F2A7F0(0x49, ((int *) &work->x14)[func_0010CC00(work->x4)], 0x27, 0);
}

void func_battle_01F29EE0(int a, int b)
{
    int k = func_battle_01F2A718(func_battle_01F449A0());
    if (k == 0x27) {
        func_battle_01F2A058(0x45, a, 0x27, b / 8);
        func_battle_01F2A058(0x46, a, 0x27, b / 16);
        func_battle_01F2A058(0x47, a, 0x27, b / 32);
        func_battle_01F2A058(0x48, a, 0x27, b / 64);
    } else {
        func_battle_01F2A058(0x41, a, k, b / 8);
        func_battle_01F2A058(0x42, a, k, b / 16);
        func_battle_01F2A058(0x43, a, k, b / 32);
        func_battle_01F2A058(0x44, a, k, b / 64);
    }
}

void func_battle_01F2A058(int a, int b, int c, int d)
{
    for (; d != 0; d--) {
        func_battle_01F2A7F0(a, b, c, 0);
    }
}

int func_battle_01F2A0C0(BtMemoryInfo2 *self, int b, int c)
{
    switch (self->x4) {
    case 0x40:
        return b;
    case 0x41:
        return func_battle_01F2A718(func_battle_01F449A0());
    case 0x42:
        return c;
    }
    return self->x4;
}

int func_battle_01F2A130(BtMemoryInfo3 *self, int b, int c)
{
    switch (self->x8) {
    case 0x40:
        return b;
    case 0x41:
        return func_battle_01F2A718(func_battle_01F449A0());
    case 0x42:
        return c;
    }
    return self->x8;
}

int func_battle_01F2A1A0(int arg0, int arg1)
{
    int f;
    f = btMemGet(arg0)->x0;
    switch (f) {
    case 0x20000:
        return func_001680F8(arg1) != 0 && func_battle_01F570B8(arg1, D_battle_01F632C0) != 0;
    case 0x40000:
        return func_001680F8(arg1) != 0 && func_battle_01F570B8(arg1, D_battle_01F632C0) == 0;
    case 0x60000:
        return func_00168090(arg1);
    case 0x80000:
        return ((f >> arg1) & 1) && func_001680F8(arg1) != 0;
    }
    return f & (1 << arg1);
}

static inline int flg(BtMemoryInfo4 *m)
{
    return m->x10;
}
int func_battle_01F2A2E8(BtMemoryInfo4 *arg0, int arg1, int arg2, int arg3, int arg4)
{
    int buf[20];
    int r, who;
    int k;
    switch (flg(arg0) & 0xF0) {
    case 0x00:
        r = 0;
        break;
    default:
        func_001051D0("btmemory.c", 0x354, "0");
    case 0x10:
        r = func_00152BC8(arg1);
        break;
    case 0x20:
        r = 101 - func_00152BC8(arg1);
        break;
    case 0x40:
        r = 101 - func_001672B0(arg1);
        break;
    case 0x30:
    case 0x50:
        r = arg4;
        break;
    case 0x60:
        who = arg2;
        goto love;
    case 0x70:
        who = arg3;
    love:
        r = 0;
        if (flg(arg0) & 1) {
            r = func_00152C08(arg1, who);
        }
        if (flg(arg0) & 2) {
            r += func_00152C40(arg1, who);
        }
        if (flg(arg0) & 4) {
            r += func_00152C78(arg1, who);
        }
        if (r < 0) {
            r = 0;
        }
        break;
    case 0x80:
        func_00152D08(arg1, buf);
        r = 0;
        if (flg(arg0) & 1) {
            r = buf[11];
        }
        if (flg(arg0) & 2) {
            r += buf[8];
        }
        break;
    }
    func_001433A8("intent:%d*%g+%d\n", r, arg0->x14, arg0->x12);
    return r * arg0->x14 + arg0->x12;
}

static inline BtUnit *btCharaUnit(int id)
{
    switch (D_battle_01F63440->x0) {
    default:
        return NULL;
    case 6:
        return D_battle_01F5AE88;
    case 1:
    case 2:
        return func_battle_01F0DEF8(D_battle_01F63440, id);
    }
}
void func_battle_01F2A508(int arg0, int arg1, int arg2, unsigned short arg3, unsigned char arg4, int arg5)
{
    BtUnit *u;
    if (func_battle_01F44BA8() != 0) {
        return;
    }
    func_001433A8("btCharaMemory(cid:%s,who:%s,whom:%s,doWhat:%s,impress:%s,intent:%d)\n", func_battle_01F560E0(arg0), func_0015B9A8(arg1), func_0015B9A8(arg2), func_0015C088(arg3), func_0015C0D8(arg4), arg5);
    func_001579C8(arg0, -1, 0, arg1, arg2, arg3, arg4, arg5);
    u = btCharaUnit(arg0);
    if (u != NULL) {
        func_battle_01F3C770(u);
    }
    func_001433A8("-------btCharaMemory---\n");
    func_001433A8("cid    :%s\n", func_0015B9A8(arg0));
    func_001433A8("who    :%s\n", func_0015B9A8(arg1));
    func_001433A8("whom   :%s\n", func_0015B9A8(arg2));
    func_001433A8("doWhat :%s\n", func_0015C088(arg3));
    func_001433A8("impress:%s\n", func_0015C0D8(arg4));
    func_001433A8("intent :%d\n", arg5);
}

int func_battle_01F2A718(int a)
{
    switch (a) {
    default:
        func_001051D0("btmemory.c", 0x3D5, "0");
    case 6:
        return 0x1B;
    case 7:
        return 0x1C;
    case 8:
        return 0x1D;
    case 23:
        return 0x1E;
    case 9:
        return 0x1F;
    case 24:
        return 0x20;
    case 10:
        return 0x21;
    case 25:
        return 0x22;
    case 26:
        return 0x23;
    case 27:
        return 0x24;
    case 11:
        return 0x25;
    case 12:
        return 0x26;
    case 28:
        return 0x27;
    case 13:
        return 0x28;
    case 14:
    case 29:
        return 0x29;
    case 15:
        return 0x2A;
    case 16:
    case 30:
        return 0x2B;
    }
}

void func_battle_01F2A7F0(int arg0, int arg1, int arg2, int arg3)
{
    BtMemDat *s;
    int a, b, c, k;
    s = btMemGet(arg0);
    a = func_battle_01F2A0C0((void *) s, arg1, arg2);
    b = func_battle_01F2A130((void *) s, arg1, arg2);
    k = s->xC;
    if (k < 0x459) if (k >= 0x455) {
        if (b == 0x2A) {
            b = func_battle_01F29408();
        } else {
            b = func_battle_01F29448(b);
        }
    }
    c = func_battle_01F2A2E8((void *) s, arg1, a, b, arg3);
    func_battle_01F2A508(arg1, a, b, s->xC, s->xE, c);
}

void func_battle_01F2A920(int a, int b, int c, int d2, int e)
{
    int n2;
    int n3;
    char *ptr;

    n3 = a;
    n2 = b;
    ptr = func_0015B9A8(c);
    func_001433A8("btMemSelectApply(mno:%d,cnt:%d,cid:%s,who:%s,val:%d)\n", n3, n2, ptr, func_0015B9A8(d2), e);
    while (1) {
        if (n2 <= 0) {
            break;
        }
        if (func_battle_01F2A1A0(n3, c) != 0) {
            func_battle_01F2A7F0(n3, c, d2, e);
            break;
        }
        n3 += 1;
        n2 -= 1;
    }
}

enum E1 { E1A, E1B };
struct Me { int x0; int x4; int x8; BtPid xC; int x10; char flag[8]; char pad1C[0xB0 - 0x1C]; };
struct MeT { struct Me e[3]; };
struct MeV { int x4; int x8; int xC; int x10; char flag[8]; char pad[0xB0 - 0x18]; };
struct MeN { struct { int x0; int x4; int x8; BtPid xC; } a; char pad[0xA0]; };
struct MeNT { struct MeN e[3]; };
#define U ((struct MeT *) D_battle_01F79CE0)->e
#define N ((struct MeNT *) D_battle_01F79CE0)->e
#define K D_battle_01F632C0
void func_battle_01F2A9E8(void)
{
    int i;
    btFlagOn(D_battle_01F79EF0->flag, 1);
    D_battle_01F79EF0->x4 = func_battle_01F449A0();
    for (i = 0; i < 3; i++) {
        btFlagOff(D_battle_01F79CE0[i].flag, 1);
        btFlagOn(D_battle_01F79CE0[i].flag, 7);
    }
    D_battle_01F79CE0[0].xC = 3;
D_battle_01F79CE0[0].x4 = 1;
D_battle_01F79CE0[1].x4 = 2;
D_battle_01F79CE0[1].xC = 1;
K->x8[1] = 1;
D_battle_01F79CE0[2].x4 = 3;
K->x8[2] = 3;
D_battle_01F79CE0[2].xC = 2;
K->x8[0] = 2;
K->x4 = 3;

}

void func_battle_01F2AA98(void)
{
    if (D_battle_01F60C64 != 0) {
        D_battle_01F60C64 = 0;
        func_battle_01F0D788(D_battle_01F63440, D_battle_01F79CE0);
        func_battle_01F0D788(D_battle_01F63440, D_battle_01F79CE0 + 1);
        func_battle_01F0D788(D_battle_01F63440, D_battle_01F79CE0 + 2);
        func_battle_01F0D788(D_battle_01F63440, D_battle_01F79EF0);
    }
}

void func_battle_01F2AB28(void)
{
    BtWork work[1];
    func_battle_01F44EF8(work);
    func_battle_01F44F58(work, 1);
    func_battle_01F44F58(work, 2);
    func_battle_01F44F58(work, 3);
    func_battle_01F29EA0(work);
}

void func_battle_01F2AB70(void)
{
    func_battle_01F29708(&D_battle_01F79CE0[0], D_battle_01F79EF0, 0xA);
    func_battle_01F29708(D_battle_01F79EF0, &D_battle_01F79CE0[0], 0x14);
    func_battle_01F29708(&D_battle_01F79CE0[1], D_battle_01F79EF0, 0xA);
    func_battle_01F29708(D_battle_01F79EF0, &D_battle_01F79CE0[1], 0x14);
    func_battle_01F29708(&D_battle_01F79CE0[2], D_battle_01F79EF0, 0xA);
    func_battle_01F29708(D_battle_01F79EF0, &D_battle_01F79CE0[2], 0x14);
}

void func_battle_01F2AC10(void)
{
    func_battle_01F29858(&D_battle_01F79CE0[0], D_battle_01F79EF0);
    func_battle_01F29858(D_battle_01F79EF0, &D_battle_01F79CE0[0]);
    func_battle_01F29858(&D_battle_01F79CE0[1], D_battle_01F79EF0);
    func_battle_01F29858(D_battle_01F79EF0, &D_battle_01F79CE0[1]);
    func_battle_01F29858(&D_battle_01F79CE0[2], D_battle_01F79EF0);
    func_battle_01F29858(D_battle_01F79EF0, &D_battle_01F79CE0[2]);
}

void func_battle_01F2AC98(void)
{
    func_battle_01F29A78(D_battle_01F79CE0);
    func_battle_01F29A78(D_battle_01F79CE0 + 1);
    func_battle_01F29A78(D_battle_01F79CE0 + 2);
}

void func_battle_01F2ACD0(void)
{
    func_battle_01F29AD8(D_battle_01F79CE0);
    func_battle_01F29AD8(D_battle_01F79CE0 + 1);
    func_battle_01F29AD8(D_battle_01F79CE0 + 2);
}

void func_battle_01F2AD08(void)
{
    func_battle_01F2AA98();
    func_battle_01F29B38(D_battle_01F79CE0);
    func_battle_01F29B38(D_battle_01F79CE0 + 1);
    func_battle_01F29B38(D_battle_01F79CE0 + 2);
}

void func_battle_01F2AD48(void)
{
    D_battle_01F79EF0->x4 = 0xB;
    func_battle_01F29BD0(D_battle_01F79EF0, D_battle_01F79D90);
}

void func_battle_01F2AD78(void)
{
    func_battle_01F29C40(D_battle_01F79CEC);
}

void func_battle_01F2AD98(void)
{
    func_battle_01F29CB8(D_battle_01F79CE0, D_battle_01F79EF0);
    func_battle_01F29CB8(D_battle_01F79CE0 + 1, D_battle_01F79EF0);
    func_battle_01F29CB8(D_battle_01F79CE0 + 2, D_battle_01F79EF0);
}

void func_battle_01F2ADF0(int a)
{
    func_battle_01F2A7F0(0x38, a, 0, 0);
}

void func_battle_01F2AE18(void)
{
    func_battle_01F2ADF0(3);
    func_battle_01F2ADF0(1);
    func_battle_01F2ADF0(2);
    func_battle_01F2ADF0(0xD);
    func_battle_01F2ADF0(0xF);
}

void func_battle_01F2AE50(void)
{
    func_battle_01F29D80(3);
    func_battle_01F29D80(1);
    func_battle_01F29D80(2);
    func_battle_01F29D80(0xD);
    func_battle_01F29D80(0xF);
}

void func_battle_01F2AE88(void)
{
    func_battle_01F29E10(3);
    func_battle_01F29E10(1);
    func_battle_01F29E10(2);
    func_battle_01F29E10(0xD);
    func_battle_01F29E10(0xF);
}

void func_battle_01F2AEC0(void)
{
    func_battle_01F29E38(3);
    func_battle_01F29E38(1);
    func_battle_01F29E38(2);
    func_battle_01F29E38(0xD);
    func_battle_01F29E38(0xF);
}

void func_battle_01F2AEF8(void)
{
    func_battle_01F29570(D_battle_01F632C0);
}

void func_battle_01F2AF18(BtWork *work)
{
    int n;

    n = 1;
    do {
        if ((func_battle_01F59020(n) != 0) && (func_battle_01F452E0(work, n) < 0) && (func_00166DF0(n) == 0)) {
            func_battle_01F2A7F0(0x35, n, 0, 0);
        }
        n += 1;
    } while (n < 0x11);
}

void func_battle_01F2AF98(void)
{
    func_battle_01F2AF18(D_battle_01F632C0);
}

void func_battle_01F2AFB8(void)
{
    int i = 0;
loop:
    i = func_0015B4F8((GmMenuItem *) D_battle_01F60C68, 0x19, 0x4000, 0x4000, i);
    if (i >= 0) {
        func_battle_01F2A9E8();
        D_battle_01F60C68[i].x4();
        goto loop;
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6ECF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6ED08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6ED28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6ED40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6ED58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6ED70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6ED90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EDA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EDC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EDD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EDE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EDF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EE08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EE18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EE30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EE50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EE68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EE80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EE90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EEA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EEB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EED0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EEE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EEF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmemory", D_battle_01F6EF08);
