#include "common.h"
#include "battle.h"

void func_battle_01F1D458(void)
{
    int a = func_battle_01F449A0();
    int k;
    switch (func_battle_01F44990()) {
    case 1:
        k = 4;
        break;
    default:
        k = 0;
        break;
    case 2:
        k = 5;
        break;
    }
    func_battle_01F1D4A8(a, k);
}

void func_battle_01F1D4A8(int a, int b)
{
    Event ev;
    switch (a) {
    default:
        func_001051D0("btevent1.c", 0x1F0, "0");
    case 6:
    case 7:
    case 10:
    case 12:
        a = 0;
        break;
    case 8:
    case 9:
    case 11:
    case 13:
    case 15:
    case 29:
        break;
    }
    ev.x18 = a;
    ev.x10 = b;
    func_battle_01F1DCD8(&ev, 0x16);
}

void func_battle_01F1D520(BtUnit *unit)
{
    Event ev;
    int n;

    n = unit->x4;
    ev.x18 = n;
    ev.x20 = n;
    func_battle_01F1DCD8(&ev, 0x1E);
}

void func_battle_01F1D550(void)
{
    int n;

    n = func_battle_01F44958() + 2;
    func_battle_01F1D588(n, func_battle_01F449A0());
}

void func_battle_01F1D588(int a, int b)
{
    Event ev;

    ev.x2C = a;
    ev.x18 = b;
    func_battle_01F1DCD8(&ev, 0x1F);
}

void func_battle_01F1D5B0(BtEnv *env)
{
    func_battle_01F1D5C8(env->x220);
}

void func_battle_01F1D5C8(int a)
{
    Event ev;

    ev.x30 = a;
    func_battle_01F1DCD8(&ev, 0x20);
}

void func_battle_01F1D5F0(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x27);
}

void func_battle_01F1D610(BtEvent1Info *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1DCD8(&ev, 0x29);
}

void func_battle_01F1D638(BtUnit *unit, int b)
{
    Event ev;

    ev.x18 = unit->x4;
    if (unit->x8 != 0) {
        ev.x18 = 0x22;
    }
    ev.x64 = b;
    func_battle_01F1DCD8(&ev, 0x2A);
    func_001382D8();
}

void func_battle_01F1D688(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x3A);
}

void func_battle_01F1D6A8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x3B);
}

void func_battle_01F1D6C8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x3C);
}

void func_battle_01F1D6E8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x3D);
}

void func_battle_01F1D708(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x3E);
}

void func_battle_01F1D728(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x3F);
}

void func_battle_01F1D748(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x40);
}

void func_battle_01F1D768(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x41);
}

void func_battle_01F1D788(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x42);
}

void func_battle_01F1D7A8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x43);
}

void func_battle_01F1D7C8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x44);
}

void func_battle_01F1D7E8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x45);
}

void func_battle_01F1D808(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x46);
}

void func_battle_01F1D828(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x47);
}

void func_battle_01F1D848(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x48);
}

void func_battle_01F1D868(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x49);
}

int func_battle_01F1D888(void)
{
    char buf[128];
    return func_battle_01F1DCD8(buf, 0x4A);
}

int func_battle_01F1D8A8(void)
{
    char buf[128];
    return func_battle_01F1DCD8(buf, 0x4B);
}

int func_battle_01F1D8C8(void)
{
    char buf[128];
    return func_battle_01F1DCD8(buf, 0x4C);
}

void func_battle_01F1D8E8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x4D);
}

void func_battle_01F1D908(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x4E);
}

void func_battle_01F1D928(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x4F);
}

void func_battle_01F1D948(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x50);
}

void func_battle_01F1D968(BtEvent1Info2 *self)
{
    Event ev;
    func_battle_01F1DDC0(&ev, self->xC0 + 4);
    func_battle_01F1DCD8((Event *) &ev, 0x51);
}

void func_battle_01F1D998(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x52);
}

void func_battle_01F1D9B8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x53);
}

void func_battle_01F1D9D8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x54);
}

void func_battle_01F1D9F8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x55);
}

void func_battle_01F1DA18(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x56);
}

void func_battle_01F1DA38(BtUnit *unit)
{
    Event ev;
    int n;

    n = unit->x4;
    ev.x18 = n;
    if ((n == 2) && (func_00164CA0(0xA25) != 0)) {
        ev.x18 = 0x24;
    }
    ev.x14 = unit->xC;
    func_battle_01F1DCD8(&ev, 0x57);
}

void func_battle_01F1DA98(int a)
{
    Event ev;

    ev.x18 = a;
    func_battle_01F1DCD8(&ev, 0x58);
}

void func_battle_01F1DAC0(void)
{
    Event ev;
    ev.x48 = (int) func_battle_01F1DD88;
    func_battle_01F1DCD8(&ev, 0x5E);
}

int func_battle_01F1DAF0(void)
{
    char buf[128];
    return func_battle_01F1DCD8(buf, 0x5B) == 8;
}

int func_battle_01F1DB18(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    *(enum BtPid *) &ev.x14 = unit->xC;
    return func_battle_01F1DCD8(&ev, 0x5C) == 0xA;
}

void func_battle_01F1DB58(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x60);
}

void func_battle_01F1DB78(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x61);
}

void func_battle_01F1DB98(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x62);
}

void func_battle_01F1DBB8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x63);
}

void func_battle_01F1DBD8(void)
{
    Event ev;
    char out[32];
    ev.x34 = 0;
    ev.x38 = 1;
    ev.x2C = 0xA;
    ev.x64 = 3;
    ev.x0 = 1;
    ev.x4 = 0x3E7;
    *(int **) &ev.xC = D_battle_01F79050;
    *(void **) &ev.x4C = func_battle_01F1DDB8;
    ev.x58 = 0;
    func_0016FE28(&ev, out, 1);
}

void func_battle_01F1DC40(int a)
{
    Event ev;

    ev.x14 = a;
    func_battle_01F1DCD8(&ev, 1);
}

void func_battle_01F1DC68(int a)
{
    Event ev;

    ev.x14 = a;
    func_battle_01F1DCD8(&ev, 0x2B);
}

void func_battle_01F1DC90(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x2C);
}

void func_battle_01F1DCB0(int a)
{
    Event ev;

    ev.x14 = a;
    func_battle_01F1DCD8(&ev, 2);
}

int func_battle_01F1DCD8(Event *ev, int b)
{
    int out[8];
    BtEnv *e = (BtEnv *) D_battle_01F7909C;
    if (e != NULL) {
        func_battle_01F0FBD0(e);
        ev->x4C = (int) func_battle_01F202B8;
        ev->x50 = &e->x22C;
        func_battle_01F35A30(ev, e->x208);
    } else {
        ev->x4C = (int) func_battle_01F1DDB8;
    }
    ev->xC = (int) D_battle_01F79050;
    ev->x0 = 1;
    ev->x4 = b;
    func_battle_01F58F68(ev, out);
    return out[0];
}

int func_battle_01F1DD88(int a)
{
    return (int) ((unsigned int) ~func_battle_01F45298(D_battle_01F632C0, a) >> 0x1F);
}

void func_battle_01F1DDB8(void)
{

}

void func_battle_01F1DDC0(BtEvent1Info3 *self, BtEvent2Info *info)
{
    int n;
    int n2;
    int n3;

    n = (int) (info->x0 / 3.2f);
    self->x34 = n;
    if (n >= 8) {
        self->x34 = 7;
    }
    if (self->x34 < 0) {
        self->x34 = 0;
    }
    n3 = 0xF - (int) (info->x8 / 2.7999998f);
    self->x38 = n3;
    if (n3 <= 0) {
        self->x38 = 1;
    }
    n2 = self->x38 < 0x10;
    if (n2 == 0) {
        self->x38 = 0xF;
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C050);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C060);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C078);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C088);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C0A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C0B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C0D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C0E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C100);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C118);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C130);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C140);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C150);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C168);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C188);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C1A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C1C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C1E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C208);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C220);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C240);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C258);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C270);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C280);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C2A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C2B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C2D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C2F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C318);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C338);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C358);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C378);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C398);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C3B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C3D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C3E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C400);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C418);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C428);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C440);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C450);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C468);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C470);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C488);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C4A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C4B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C4C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C4E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C4F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C510);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C528);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C538);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C550);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C568);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C580);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C598);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C5B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C5D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C5E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C5F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C608);

struct Et { char *name; void (*f)(); int kind; };
struct EtT { struct Et e[61]; };
void func_battle_01F1DE58(void)
{
    BtUnit a, b;
    int n0, n1, n2, n3, n4, n5;
    int k;
    int cur = 0, tm = 0;
    int i, w;
    func_battle_01F1CF68(NULL);
    a.x4 = 2;
    func_00164C18(0xA25, 1);
    while (1) {
        void (*f)();
        w = func_0014DAB0(0x4000, 0x4000, 0x10, 8, -1);
        for (i = 0; i < 61; i++) {
            func_0014DD50(w, ((struct Et *) D_battle_01F5D180)[i].name);
        }
        cur = func_0014DDF8(w, cur);
        func_0014DC50(w);
        if (cur < 0) {
            break;
        }
        {
            k = ((struct EtT *) D_battle_01F5D180)->e[cur].kind;
            f = ((struct EtT *) D_battle_01F5D180)->e[cur].f;
            ;        switch (k) {
            default:
                func_001051D0("btevent1.c", 0x55D, "0");
            case 1:
                for (i = 0; i < 5; i++) {
                    func_battle_01F42E98(D_battle_01F5D460[i], 1);
                }
            case 0:
                f();
                break;
            case 2:
                if (func_battle_01F1E278(&b.x4) != 0) {
                    b.xC = func_0015CCC0(b.x4);
                    f(&b);
                }
                break;
            case 3:
                if (func_battle_01F1E130(&n0) != 0) {
                    f(n0);
                }
                break;
            case 4:
                if (func_battle_01F1E1C8(&n0) != 0) {
                    f(n0);
                }
                break;
            case 5:
                if (func_battle_01F1E250(&n1) != 0) {
                    f(n1);
                }
                break;
            case 7:
                break;
            case 8:
                if (func_battle_01F1E228(&n2) != 0) {
                    f(n2);
                }
                break;
            case 9:
                if (func_battle_01F1E228(&n2) != 0 && func_battle_01F1E228(&n3) != 0) {
                    f(n2, n3);
                }
                break;
            case 11:
                if (++tm >= 0x13) {
                    tm = 0;
                }
                f(tm);
                break;
            case 10:
                if (func_battle_01F1E2C8(&n4) != 0 && func_battle_01F1E2A0(&n5) != 0) {
                    f(n4, n5);
                }
                break;
            case 6:
                if (func_battle_01F1E2A0(&n5) != 0) {
                    if (n5 == 0xB && func_battle_01F1E1C8(&n0) != 0) {
                        f(n5, n0);
                    } else {
                        f(n5, 0);
                    }
                }
                break;
            }
        }
    }
}

int func_battle_01F1E130(int *p)
{
    switch (func_0015B610((char **) D_battle_01F5D478, 0x4000, 0x4000)) {
    case 0:
        *p = 1;
        break;
    case 1:
        *p = 2;
        break;
    case 2:
        *p = 3;
        break;
    default:
        return 0;
    }
    return 1;
}

int func_battle_01F1E1C8(int *p)
{
    switch (func_0015B610((char **) D_battle_01F5D488, 0x4000, 0x4000)) {
    case 0:
        *p = 4;
        break;
    case 1:
        *p = 5;
        break;
    default:
        return 0;
    }
    return 1;
}

int func_battle_01F1E228(int a)
{
    return func_battle_01F427C8(D_battle_01F5D498, (int *) a, 0x4000, 0x4000);
}

int func_battle_01F1E250(int a)
{
    return func_battle_01F427C8(D_battle_01F5D4B0, (int *) a, 0x4000, 0x4000);
}

int func_battle_01F1E278(int a)
{
    return func_battle_01F426C8(D_battle_01F5D4F0, (int *) a, 0x4000, 0x4000);
}

int func_battle_01F1E2A0(int a)
{
    return func_battle_01F426C8(D_battle_01F5D508, (int *) a, 0x4000, 0x4000);
}

int func_battle_01F1E2C8(int *p)
{
    int n;

    n = func_0015B610((char **) D_battle_01F5D530, 0x4000, 0x4000);
    if (n >= 0) {
        *p = n + 3;
    }
    return (int) ((unsigned int) ~n >> 0x1F);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C650);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C668);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C680);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C698);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C6F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C700);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C708);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C710);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C718);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C720);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C728);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent1", D_battle_01F6C730);
