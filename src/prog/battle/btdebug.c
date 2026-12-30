#include "common.h"
#include "battle.h"

void func_battle_01F41EB0(char *buf, int b, int c, char *buf2, ...)
{
    hh_va_list ap;
    if (buf != NULL) {
        hhDbgPrintBegin(buf);
    }
    __builtin_stdarg_start(ap, buf2);
    func_00113818(b, c, buf2, ap);
    if (buf != NULL) {
        func_00113620();
    }
}

void func_battle_01F41F58(char *buf, ...)
{
    char b[256];
    hh_va_list ap;
    int w;
    __builtin_stdarg_start(ap, buf);
    if (func_001C0FC8(b, buf, ap) >= 255) {
        func_001051D0("btdebug.c", 0x2F, "ret<Arraysize(message)-1");
    }
    w = func_0014C5D0(0x4000, 0x4000, ((int) func_001BE7EC(b) + 1) / 2 + 2, 1, 1);
    func_0014C760(w);
    func_0014C6B0(w, b);
    hhTaskTrans();
    if (func_battle_01F42DD8() == 0) {
        func_0014C7A0(w);
    }
    func_0014C610(w);
}

void func_battle_01F42058(int a)
{
    char buf[128];
    int *ptr;
    int n2;
    int n3;
    int n4;
    int i;
    unsigned short n5;

    func_001433A8("gmArchiveListPrint(handle:%d)\n", a);
    n5 = func_00115010(a);
    ptr = func_0014A420(n5 * 4);
    func_001150E8(a, ptr);
    for (i = 0; i < (int) n5; i++) {
        n4 = ptr[i];
        func_001151E0(n4, buf, 0x80);
        n3 = ptr[i];
        n2 = i;
        func_001433A8("Archive %2d Index %3d: %08x :%s\n", a, n2, n3, buf);
    }
    func_0014A530(ptr);
}

void func_battle_01F42130(BtDebugInfo *self)
{
    float (*m)[4] = (float (*)[4]) self;
    func_001433A8("---------fMATRIX(%p)\n", m);
    func_001433A8("x(%g,%g,%g,%g)\n", m[0][0], m[0][1], m[0][2], m[0][3]);
    func_001433A8("y(%g,%g,%g,%g)\n", m[1][0], m[1][1], m[1][2], m[1][3]);
    func_001433A8("z(%g,%g,%g,%g)\n", m[2][0], m[2][1], m[2][2], m[2][3]);
    func_001433A8("w(%g,%g,%g,%g)\n", m[3][0], m[3][1], m[3][2], m[3][3]);
}

void func_battle_01F422B0(BtPos *pos)
{
    func_001433A8("(x:%g,y:%g,z:%g,w:%g)\n", pos->x, pos->y, pos->z, pos->w);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73B90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73BA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73BB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73BC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73BD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73BE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdebug", D_battle_01F73BF0);

struct Eq { char *name; int v; };
struct EqT { struct Eq e[15]; };
void func_battle_01F42338(void)
{
    int m;
    int cur = 0;
    int i;
    struct Eq *e;
    m = func_0014DAB0(0x4000, 0x4000, 0xA, 8, -1);
loop:
    func_0014E3C0(m);
    for (i = 0; i < 0xF; i++) {
        func_0014DD50(m, "%s:%s", func_battle_01F42428(((struct Eq *) D_battle_01F62640)[i].v), ((struct Eq *) D_battle_01F62640)[i].name);
    }
    if ((cur = func_0014DDF8(m, cur)) >= 0) {
        D_001DC368 ^= ((struct EqT *) D_battle_01F62640)->e[cur].v;
        goto loop;
    }
    func_0014DC50(m);
}

char *func_battle_01F42428(int a)
{
    return func_battle_01F42448(D_001DC368 & a);
}

void *func_battle_01F42448(int a)
{
    if (a != 0) {
        return "○";
    }
    return "×";
}

void *func_battle_01F42468(BtMiscInfo *self)
{
    func_001BE248((char *) D_battle_01FA0C40, "(%d,%d)", self->x0, self->x2);
    return D_battle_01FA0C40;
}

int func_battle_01F424A8(BtWork *work)
{
    if (!(D_001DC368 & 0x10)) {
        return 0;
    }
    func_battle_01F41F58("btDebugEntry( )");
    func_battle_01F44EF8(work);
    func_battle_01F44F58(work, func_00159D20());
    func_battle_01F44F58(work, 1);
    func_battle_01F44F58(work, 2);
    func_battle_01F44F58(work, 3);
    return 1;
}

int func_battle_01F42530(BtWork *work)
{
    BtWork *w;
    int n;
    if (!(D_001DC368 & 0x10)) {
        return 0;
    }
    if (D_001D3914 != 1) {
        return 0;
    }
    ((void (*)(char *)) func_battle_01F41F58)("btDebugEquip( )");
    work->x20[0] = 0xC;
    work->x20[1] = 0xD;
    work->x20[2] = 0xB;
    w = D_battle_01F632C0;
    n = func_battle_01F452E0(w, func_00159D20());
    if (n >= 0) {
        w->x20[n] = 0xC;
    }
    return 1;
}

BtUnit *func_battle_01F425D8(int a, int b, BtEnv *env)
{
    BtUnit **l = (BtUnit **) &env->xB0;
    int i;
    int def = 0;
    int m = func_0014DAB0(a, b, 3, (int) env->xAC, -1);
    for (i = 0; i < (int) env->xAC; i++) {
        func_0014DD50(m, "%s", func_battle_01F566B0(((BtUnit **) &env->xB0)[i]->x4));
        if (btFlagGet(((BtUnit **) &env->xB0)[i]->flag, 4)) {
            def = i;
        }
    }
    def = func_0014DDF8(m, def);
    func_0014DC50(m);
    if (def >= 0) {
        return ((BtUnit **) &env->xB0)[def];
    }
    return NULL;
}

int func_battle_01F426C8(int *p, int *p2, int c, int d)
{
    int def = 0;
    int i;
    int m = func_0014DAB0(c, d, 0xA, 5, -1);
    for (i = 0; p[i] != 0; i++) {
        if (p[i] == *p2) {
            def = i;
        }
        func_0014DD50(m, "%s", func_battle_01F566B0(p[i]));
    }
    def = func_0014DDF8(m, def);
    func_0014DC50(m);
    if (def >= 0) {
        *p2 = p[def];
    }
    return def >= 0;
}

int func_battle_01F427C8(int *p, int *p2, int c, int d)
{
    int def = 0;
    int i;
    int m = func_0014DAB0(c, d, 5, 5, -1);
    for (i = 0; p[i] != 0; i++) {
        if (p[i] == *p2) {
            def = i;
        }
        func_0014DD50(m, "%s", func_battle_01F560E0(p[i]));
    }
    def = func_0014DDF8(m, def);
    func_0014DC50(m);
    if (def >= 0) {
        *p2 = p[def];
    }
    return def >= 0;
}

void func_battle_01F428C8(void)
{
    HHObject *obj;
    float val;
    float val2;
    float val3;

    obj = func_00139138()->x0;
    hhObjectEulerSet(obj, D_battle_01F626D0, 0x8000, 0);
    func_00112CB8((HHCamera *) obj, D_battle_01F626D4);
    val = (((((int) (D_battle_01F626D4 + ((unsigned int) D_battle_01F626D4 >> 0x1F)) >> 1) + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
    val2 = func_001B51E8(val);
    val3 = val2 / cosf(val);
    D_battle_01F626C0->x0.y = D_battle_01F626DC / val3;
    obj->flags |= 0x440000;
    *(BtPos *) ((char *) obj + 0x80) = D_battle_01F626C0->x0;
    hhLightColorRGBSet(func_00139138()->x10, 1.0f, 1.0f, 1.0f);
    func_00139138()->x4 = 0;
    func_00139138()->x8 = 0;
    func_00139138()->xC = 0;
}

int func_battle_01F42A20(void)
{
    if (D_001DC368 & 0x1000) {
#ifndef EVA2_DESKTOP    /* players can skip it, too, and the message waits for a button */
        func_battle_01F41F58("SKIP ANGEL APPEAR DEMO.");
#endif
        return 1;
    }
    return 0;
}

int func_battle_01F42A60(int a)
{
    if (D_001DC368 & 1) {
#ifndef EVA2_DESKTOP
        func_battle_01F41F58("SKIP BRIEFING...");
#endif
        return 1;
    }
    return 0;
}

int func_battle_01F42AA0(int a)
{
    if (D_001DC368 & 0x4000) {
#ifndef EVA2_DESKTOP
        func_battle_01F41F58("SKIP SALLY DEMO...");
#endif
        return 1;
    }
    return 0;
}

void func_battle_01F42AE0(void)
{
    int n;
    int n2;
    int n3;
    int i;

    n = func_0014DAB0(0x4000, 0x4000, 0xA, 8, -1);
    for (i = 0; i < 0xB; i += 1) {
        func_0014DD50(n, func_battle_01F567B8(i));
    }
    n2 = func_0014DDF8(n, func_00167EE0());
    if (n2 >= 0) {
        func_00167F00(n2);
    }
    func_0014DC50(n);
}

void func_battle_01F42B78(int a, int b)
{
    int *d;
    if (b != 0) {
        func_00166BA0(a, 1);
    } else {
        func_00166BA0(a, 0);
    }
    switch (a) {
    case 13:
        func_00164C18(0xA09, b);
    case 1:
    case 2:
    case 3:
        break;
    case 15:
        func_00164C18(0xA0A, b);
        break;
    default:
        return;
    }
    a = func_0015CD38(a);
    d = (int *) func_0015CE38(a);
    if (b != 0) {
        func_0015D218(a);
    } else {
        *d = 0;
    }
}

void func_battle_01F42C58(int a, int b)
{
    func_001433A8("btCharaAtSet(%s,%d)\n", func_battle_01F560E0(a), b);
    func_battle_01F5A728(a, b);
}

void func_battle_01F42CA8(int a, int b)
{
    func_00166BA0(a, 1);
    func_00166E10(a, b);
}

void func_battle_01F42CE8(void)
{
    func_001382D8();
    hhTaskSleep(8U);
    func_0014ABA0();
    func_0014AF30((MemStat *) D_battle_01FA0C60);
    hhTaskSleep(8U);
}

void func_battle_01F42D28(void)
{
    int n2;

    func_001382D8();
    hhTaskSleep(8U);
    func_0014ABA0();
    func_0014AF30((MemStat *) D_battle_01FA0C78);
    hhTaskSleep(8U);
    func_001382D8();
    n2 = func_0014C5D0(0x4000, 0x4000, 0x14, 3, 1);
    func_0014C6B0(n2, "Init: Count %4d Usedsize %8d\nExit: Count %4d Usedsize %8d\nSequencial Free Area      %8d\n", D_battle_01FA0C60->x14, D_battle_01FA0C60->x0, D_battle_01FA0C78->x14, D_battle_01FA0C78->x0, D_battle_01FA0C78->xC);
    func_0014C7A0(n2);
    func_0014C610(n2);
}

int func_battle_01F42DD8(void)
{
    if (D_001D3914 != 1) {
        return 0;
    }
    return func_battle_01F3E7A0(0x40);
}

void func_battle_01F42E18(void)
{
    int n;
    int i;

    for (i = 0; i < 4; i += 1) {
        func_00181C58(i);
    }
}

int func_battle_01F42E58(int a)
{
    if ((unsigned int) (a - 1) >= 0x11U) {
        func_battle_01F41F58("使徒番号(%d)が異常です", a);
        return 1;
    }
    return 0;
}

void func_battle_01F42E98(int a, int b)
{
    int *p = (int *) func_0015CE38(func_0015CD38(a));
    int k;
    if (b == 0) {
        func_00166BA0(a, 0);
        *p = 0;
        return;
    }
    if (a == 13) {
        func_00164C18(0xA09, 1);
    }
    if (a == 15) {
        func_00164C18(0xA0A, 1);
    }
    if (b == 4) {
        func_00166BA0(a, 4);
        return;
    }
    if (b == 7) {
        func_00166BA0(a, 3);
        func_00166BE8(a, 3);
    } else if (b == 8) {
        func_00166BA0(a, 3);
        func_00166BE8(a, 2);
    } else {
        func_00166BA0(a, 1);
        if (b == 5) {
            *p = 2;
            return;
        }
    }
    *p = 1;
    if (b == 6) {
        func_00164C18(0xA07, 1);
        return;
    }
    if (b == 2) {
        func_00166E10(a, 1);
        func_00166BA0(a, 2);
        func_00166BE8(a, 1);
        return;
    }
    func_00166E10(a, 0);
    k = func_00152BC8(a);
    if (b == 3) {
        if (k >= 30) {
            func_battle_01F5A728(a, 0x1D);
            return;
        }
    } else if (k < 30) {
        func_battle_01F5A728(a, 0x1F);
    }
}

void func_battle_01F430A0(int a)
{
    func_00166BA0(a, 1);
}

void func_battle_01F430B8(int a)
{
    func_00166BA0(a, 3);
    func_00166BE8(func_00159D20(), 3);
}

int func_battle_01F430E8(int a, int *p)
{
    int i;
    for (i = 0; p[i] != 0; i++) {
        if (p[i] == a) {
            i++;
            if (p[i] == 0) {
                i = 0;
            }
            return p[i];
        }
    }
    return p[0];
}

int func_battle_01F43150(int a)
{
    return func_battle_01F430E8(a, D_battle_01F626E8);
}

int func_battle_01F43170(int a)
{
    return func_battle_01F430E8(a, D_battle_01F62700);
}

void func_battle_01F43190(void)
{
    int n2;
    int n3;
    int n4;
    char *ptr;
    void *ptr2;

    n4 = 1;
    do {
        ptr2 = func_battle_01F560E0(n4);
        n2 = func_00166B80(n4);
        ptr = func_00169850(n2, func_00166BC8(n4));
        n3 = func_00166DF0(n4);
        n4 += 1;
        func_001433A8("%s:Stat(%s),Wound(%d)\n", ptr2, ptr, n3);
    } while (n4 < 0x11);
}
