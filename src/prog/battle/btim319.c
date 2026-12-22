#include "common.h"
#include "battle.h"

int func_battle_01F18F50(BtWork *work)
{
    int n2;

    func_battle_01F54180(0x64);
    func_battle_01F58A90(0x1E);
    n2 = func_battle_01F18FA0(work, func_battle_01F590B0());
    func_battle_01F541C8();
    return n2;
}

int func_battle_01F18FA0(BtWork *work, int b2)
{
    int b[16];
    int r = 0;
    b[0] = b2;
    if (func_battle_01F190A0((void *) b, work) != 0) {
        return 0;
    }
    if (func_00159D20() == 4) {
        func_battle_01F20178();
    }
    func_battle_01F19510((BtBtim *) b);
    if (b[10] == 0x141) {
        func_battle_01F19680((BtBtim *) b);
        func_battle_01F19788((BtBtim *) b);
    } else {
        func_battle_01F19600((BtBtim *) b);
        func_battle_01F196D8((BtBtim *) b);
        if (b[10] == 0x145) {
            func_battle_01F198C8((BtBtim *) b);
            func_battle_01F19788((BtBtim *) b);
        } else {
            func_battle_01F197E0((BtBtim *) b);
            if (b[10] == 0x241) {
                func_battle_01F199A0((BtBtim *) b);
            } else {
                r = 1;
                func_battle_01F19948((BtBtim *) b);
            }
        }
    }
    func_battle_01F58AD0(0x1E);
    func_battle_01F194C0((int) b);
    return r;
}

struct Im319 { int me, tell, to; int n; int id[3]; int win[3]; int x28; };
int func_battle_01F190A0(BtIm319Info *arg0, BtWork *arg1)
{
    struct Im319 *m = (struct Im319 *) arg0;
    struct Wp { int x0; short x4, x6; } *p;
    int i, id;
    m->tell = 0;
    m->x28 = 0x13F;
    for (i = 0; i < 3; i++) {
        m->win[i] = -1;
    }
    m->n = 0;
    for (i = 0; i < arg1->x4; i++) {
        id = arg1->x14[i];
        if (func_00166C40(id) == 0) {
            if (id == func_00159D20()) {
                m->tell = id;
            }
            {
                int *n = &m->n;
                int k = *n;
                *n = k + 1;
                m->id[k] = id;
            }
        }
    }
    if (m->n == 0) {
        return 1;
    }
    if (m->tell == 0) {
        m->tell = m->id[func_0010CC00(m->n)];
    }
    if (m->n == 1) {
        m->to = m->me;
    } else {
        do {
            m->to = m->id[func_0010CC00(m->n)];
        } while (m->to == m->tell);
    }
    if (func_00159D20() != 4) {
        p = (struct Wp *) D_battle_01F5B1F0;
        m->win[0] = func_battle_01F55F98(m->me, 5, p->x0);
        func_battle_01F56000(m->win[0], p->x6, p->x4, -1);
        func_battle_01F56090(m->win[0], 0);
    } else {
        switch (m->n) {
        default:
            func_001051D0("btim319.c", 0xFC, "0");
        case 1:
            p = (struct Wp *) D_battle_01F5B1F0;
            break;
        case 2:
            p = (struct Wp *) D_battle_01F5B1FC;
            break;
        case 3:
            p = (struct Wp *) D_battle_01F5B208;
            break;
        }
        for (i = 0; i < m->n; i++) {
            m->win[i] = func_battle_01F55F98(m->id[i], 0xB, p->x0);
            func_battle_01F56000(m->win[i], ((short *) p)[3 + i], p->x4, -1);
            func_battle_01F56090(m->win[i], 0);
        }
    }
    func_battle_01F19358(arg0, 0x10);
    func_battle_01F58568((BtImtextInfo *) (arg0 + 1));
    return 0;
}

struct Im3 { int a[4]; int id[3]; };
static inline void im3Fade(struct Im3 *p, int i, int n)
{
    int j, id;
    for (j = 0; j < 3; j++) {
        id = p->id[j];
        if (id != -1) {
            func_battle_01F56090(id, 1);
            func_00163508(id, i, n);
        }
    }
}
void func_battle_01F19358(BtIm319Info *arg0, int arg1)
{
    int i;
    func_battle_01F19428(arg0, 0);
    for (i = 0; i <= arg1; i++) {
        hhTaskTrans();
        im3Fade((struct Im3 *) ((char *) arg0 + 0xC), i, arg1);
    }
    func_battle_01F19428(arg0, 1);
}

void func_battle_01F19428(BtIm319Info *self, int b)
{
    int *ptr;
    int n;
    int n2;

    ptr = &self->x1C;
    n2 = 2;
    do {
        n = *ptr;
        ptr += 1;
        if (n != -1) {
            if (b != 0) {
                func_00162E38(n);
                func_00162E98(n);
            } else {
                func_00162E68(n);
                func_00162EC8(n);
            }
        }
        n2 -= 1;
    } while (n2 >= 0);
}

void func_battle_01F194C0(int a)
{
    int *ptr;
    int n;
    int n2;

    n2 = 2;
    ptr = a + 0x1C;
    func_battle_01F585A8(a + 0x2C);
    do {
        n = *ptr;
        ptr += 1;
        n2 -= 1;
        func_battle_01F55FE8(n);
    } while (n2 >= 0);
}

static inline int key(unsigned char b, unsigned char a, int n)
{
    return (a << 16) + (b << 8) + n;
}
static inline int isMe(int id)
{
    return id == func_00159D20();
}
void func_battle_01F19510(BtBtim *arg0)
{
    int n;
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x0, key(arg0->x0, arg0->x4, 1));
    if (isMe(arg0->x4)) {
        if (func_battle_01F57100(arg0->x0) != 0) {
            arg0->x28 = func_battle_01F199F8(D_battle_01F5B228);
        } else {
            arg0->x28 = func_battle_01F199F8(D_battle_01F5B218);
        }
    } else {
        if (func_battle_01F57100(arg0->x0) == 0) {
            n = func_00152690(0xA, 5) + 0x1F4;
            if (n < func_00152E50(arg0->x4, arg0->x0)) {
                arg0->x28 = 0x141;
            } else {
                arg0->x28 = 0x140;
            }
        } else {
            arg0->x28 = 0x141;
        }
    }
}

void func_battle_01F19600(BtBtim *arg0)
{
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x4, key(arg0->x4, arg0->x0, 1));
    if (isMe(arg0->x8)) {
        arg0->x28 = func_battle_01F199F8(D_battle_01F5B238);
    } else {
        arg0->x28 = 0x142;
    }
}

void func_battle_01F19680(BtBtim *arg0)
{
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x4, key(arg0->x4, arg0->x0, 1));
    arg0->x28 = 0x143;
}

void func_battle_01F196D8(BtBtim *arg0)
{
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x8, key(arg0->x8, arg0->x4, 1));
    if (isMe(arg0->x4)) {
        arg0->x28 = func_battle_01F199F8(D_battle_01F5B248);
    } else {
        int n = func_00152690(0xA, 5) + 0x190;
        if (func_00152E50(arg0->x4, arg0->x0) >= n) {
            arg0->x28 = 0x145;
        } else {
            arg0->x28 = 0x144;
        }
    }
}

void func_battle_01F19788(BtBtim *arg0)
{
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x0, key(arg0->x0, arg0->x4, 1));
    arg0->x28 = -1;
}

void func_battle_01F197E0(BtBtim *arg0)
{
    int n;
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    if (arg0->x8 != arg0->x0) {
        func_battle_01F19D80(arg0, arg0->x4, key(arg0->x4, arg0->x8, 1));
    }
    func_battle_01F19D80(arg0, arg0->x4, key(arg0->x4, arg0->x0, 2));
    func_battle_01F29DC8(arg0->x4);
    if (isMe(arg0->x0)) {
        arg0->x28 = func_battle_01F199F8(D_battle_01F5B258);
    } else {
        n = func_00152690(0xA, 5) + 0x190;
        if (func_00152E50(arg0->x0, arg0->x4) >= n) {
            arg0->x28 = 0x146;
        } else {
            arg0->x28 = 0x241;
        }
    }
}

void func_battle_01F198C8(BtBtim *arg0)
{
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x4, key(arg0->x4, arg0->x8, 1));
    if (isMe(arg0->x0)) {
        arg0->x28 = func_battle_01F199F8(D_battle_01F5B268);
    } else {
        arg0->x28 = 0x143;
    }
}

void func_battle_01F19948(BtBtim *arg0)
{
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x0, key(arg0->x0, arg0->x4, 1));
    arg0->x28 = -1;
}

void func_battle_01F199A0(BtBtim *arg0)
{
    func_battle_01F585D0((BtImtextInfo2 *) (arg0 + 1), arg0->x28);
    func_battle_01F19D80(arg0, arg0->x0, key(arg0->x0, arg0->x4, 1));
    arg0->x28 = -1;
}

int func_battle_01F199F8(int *p)
{
    char buf[128];
    int *ptr;
    int n4;
    int n2;
    int n3;

    ptr = p;
    n3 = 0;
    func_00161070();
    do {
        n2 = *ptr;
        if (n2 != 0) {
            func_battle_01F19A78(n2, buf);
            func_battle_01F59510(n3, *ptr, buf);
        }
        n3 += 1;
        ptr += 1;
    } while (n3 < 4);
    n4 = func_00161348();
    func_001614C8();
    return n4;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68940);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68950);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68960);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68978);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68990);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F689A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F689C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F689E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F689F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68A80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68AA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68AB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68AD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68AE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68B00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68B18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68B28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68B48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68B60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68B78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68B88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68BA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68BB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68BC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68BD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68BE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68BF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68C98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68CA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68CB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68CC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68CD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68CE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68CF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68D90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68DA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68DB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68DC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68DD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68DE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68DF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68E90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68EA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68EB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68EC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68ED0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68EE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68EF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68F90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68FA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68FB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68FC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68FD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F68FE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69000);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69010);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69020);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69030);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69040);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69050);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69060);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69070);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69080);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69090);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F690A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F690B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F690C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F690D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F690E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F690F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69108);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69118);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69128);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69138);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69148);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69150);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69160);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69170);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69180);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69190);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F691A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F691B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F691C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F691D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F691E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69200);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69210);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69220);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69230);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69240);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69250);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69260);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69270);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69280);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69290);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F692A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F692B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F692C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F692D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F692E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F692F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69300);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69310);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69320);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69330);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69338);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69340);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69350);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69360);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69370);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69380);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69398);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F693A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F693C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F693D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F693E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F693E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69400);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69410);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69420);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69430);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69440);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69458);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69468);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69470);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69488);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69498);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F694A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F694C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F694D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F694E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F694F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69508);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69518);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69530);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69540);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69558);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69568);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69578);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69588);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69598);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F695A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F695C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F695D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F695E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F695F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69608);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69618);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69630);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69640);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69650);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69660);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69670);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69680);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69690);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F696A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F696B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F696C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F696D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F696E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69700);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69710);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69720);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69730);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69748);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69758);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69768);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69778);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69788);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69798);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F697A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F697B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F697C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F697D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F697E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F697F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69808);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69818);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69828);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69838);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69848);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69858);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69868);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69880);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69890);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F698A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F698B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F698C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F698D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F698E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F698F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69900);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69910);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69920);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69938);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69950);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69960);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69970);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69980);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69990);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F699A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F699B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F699C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F699D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F699E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F699F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69A90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69AA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69AB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69AC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69AC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69AD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69AE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69AF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69B98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69BA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69BB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69BC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69BD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69BE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69C98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69CA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69CB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69CC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69CD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69CE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69CF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69D98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69DA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69DB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69DC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69DD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69DF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69E90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69EA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69EB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69EC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69ED0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69EE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69EF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69F88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69FA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69FB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69FD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69FE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F69FF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A000);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A010);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A028);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A040);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A058);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A070);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A088);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A0A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A0B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A0D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A0E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A0F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A100);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A118);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A130);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A148);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A160);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A178);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A190);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A1A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A1B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A1C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A1D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A1E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A1F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A200);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A208);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A218);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A228);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A230);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A240);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A250);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A260);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A278);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A290);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A2A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A2B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A2C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A2C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A2D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A2E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A2F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A300);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A308);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A320);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A330);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A340);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A358);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A368);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A378);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A388);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A3A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A3B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A3B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A3C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A3E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A3F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A400);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A410);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A420);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A430);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A440);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A450);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A460);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A470);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A480);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A490);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A4A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A4B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A4C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A4D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A4D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A4E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A4F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A500);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A510);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A518);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A528);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A538);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A550);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A568);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A580);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A598);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A5B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A5C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A5C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A5D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A5E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A5F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A608);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A618);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A628);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A638);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A648);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A658);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A668);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A680);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A690);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A6A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A6C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A6D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A6E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A6F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A700);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A710);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A728);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A738);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A748);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A760);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A770);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A788);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A790);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A7A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A7B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A7C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A7D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A7E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A7F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A808);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A818);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A828);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A838);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A848);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A858);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A868);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A878);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A888);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A898);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A8B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A8C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A8E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A8F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A8F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A908);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A918);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A920);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A930);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A938);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A950);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A960);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A970);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A980);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A990);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A9A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A9B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A9C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A9C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A9D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A9E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6A9F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AA90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AAA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AAB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AAC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AAD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AAE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AAF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AB90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ABA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ABB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ABC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ABD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ABE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ABF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AC90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ACA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ACB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ACC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ACD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ACE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ACE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ACF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AD90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ADA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ADB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ADC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ADD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ADE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6ADF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AE98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AEA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AEB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AEC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AED0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AEE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AEF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AEF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AF88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AFA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AFB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AFC0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AFD0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AFD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AFE8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6AFF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B008);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B018);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B028);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B030);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B040);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B050);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B060);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B070);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B080);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B090);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B0A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B0B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B0C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B0D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B0E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B0F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B100);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B110);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B120);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B130);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B140);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B150);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B160);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B170);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B180);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B190);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B1A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B1B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B1C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B1D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B1E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B1F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B208);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B220);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B230);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B240);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B250);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B260);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B278);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B290);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B2A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B2B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B2C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B2D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B2E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B2F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B300);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B318);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B328);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B338);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B348);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B358);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B360);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B370);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B380);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B390);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B3A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B3B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B3C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B3D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B3E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B3F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B400);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B410);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B420);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B430);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B438);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B448);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B458);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B468);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B478);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B488);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B498);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B4A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B4B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B4C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B4D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B4E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B4F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B510);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B520);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B530);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B540);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B550);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B560);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B570);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B578);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B588);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B598);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B5A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B5C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B5D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B5E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B5F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B600);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B610);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B620);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B630);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B640);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B650);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B660);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B670);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B680);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B698);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B6A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B6B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B6C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B6D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B6E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B6F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B700);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B710);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B728);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B730);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B740);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B750);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B758);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B760);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B770);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B780);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B798);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B7B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B7C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B7D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B7E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B7F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B800);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B810);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B820);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B828);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B838);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B848);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B850);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B860);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B870);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B880);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B888);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B898);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B8A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B8B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B8C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B8D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B8E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B8F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B908);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B918);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B920);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B928);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B938);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B948);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B950);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B960);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B970);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B980);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B990);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B998);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B9A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B9B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B9C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B9D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B9E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6B9F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BA98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BAA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btim319", D_battle_01F6BAB0);

void func_battle_01F19A78(int a, char *buf)
{
    void *ptr;

    if ((unsigned int) (a - 1) >= 0x3BBU) {
        func_001051D0("btim319.c", 0x28C, "imid>0 && imid<Arraysize(imstrlist)");
    }
    ptr = &D_battle_01F5B278[a * 2];
    GM_NO_SIBCALL(a);
    func_001BE248(buf, "%s\n%s", *(int *) ((char *) ptr + 0x0), *(int *) ((char *) ptr + 0x4));
}

void func_battle_01F19AF0(void)
{
    BtWork wk;
    int save;
    int cur = 0, num = 3, p = 0, t = 0;
    int i, w;
    save = func_00159D20();
top:
    w = func_battle_01F56FA0(0xA, 4);
loop:
    func_0014E3C0(w);
    func_0014DD50(w, "●テスト実行");
    func_0014DD50(w, "○プレーヤ:%s", func_battle_01F560E0(((int *) D_battle_01F5D058)[p]));
    func_0014DD50(w, "○出撃人数:%d", num);
    func_0014DD50(w, "○伝達は誰:%s", func_battle_01F560E0(((int *) D_battle_01F5D068)[t]));
    func_battle_01F57000(w, 0x4000, 0x4000, 0x66);
    cur = func_0014DDF8(w, cur);
    switch (cur) {
    case 1:
        if (++p >= 4) {
            p = 0;
        }
        goto loop;
    case 2:
        if (++num >= 4) {
            num = 1;
        }
        goto loop;
    case 3:
        if (++t >= 3) {
            t = 0;
        }
        goto loop;
    case 0:
        func_battle_01F44EF8(&wk);
        func_00159D30(((int *) D_battle_01F5D058)[p], "btIm319Test");
        if (func_001680F8(func_00159D20()) != 0) {
            func_battle_01F44F58(&wk, func_00159D20());
        }
        for (i = 1; i < 4 && wk.x4 < num; i++) {
            func_battle_01F44F58(&wk, ((int *) D_battle_01F5D058)[i]);
        }
        func_battle_01F56FE8(w);
        func_battle_01F18FA0(&wk, ((int *) D_battle_01F5D068)[t]);
        goto top;
    }
    func_battle_01F56FE8(w);
    func_00159D30(save, "btIm319Test");
}

void func_battle_01F19D80(BtBtim *self, int b, int c)
{
    int w = func_battle_01F58510(b);
    BtImtextInfo3 *t = func_battle_01F586A8((BtImtextInfo2 *) (self + 1), c);
    int f = func_battle_01F19E60(self, b);
    if (f != -1) {
        func_00161830(w);
        func_00161C08(t->x0);
        ((void (*)(int, void *, void *)) func_00162548)(f, func_00162F38, func_00162F68);
        func_00162210(w, 0, 0, 0, (char *) &t->x8, t->x0);
        func_00161928();
    } else {
        func_battle_01F58380(w, (BtImInfo *) t);
    }
}

int func_battle_01F19E60(BtBtim *self, int b)
{
    int i;
    if (func_00159D20() != 4) {
        if (b == 4) {
            return self->x1C[0];
        }
    } else {
        for (i = 0; i < self->xC; i++) {
            if (b == self->x10[i]) {
                return self->x1C[i];
            }
        }
    }
    return -1;
}
