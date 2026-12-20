#include "common.h"
#include "fmmap.h"

extern struct {
    int depth, map, menu;
} D_free_01FE9D90;

void func_free_01F74610(void)
{
    func_001BD148(&D_free_01FE9D90, 0, sizeof(D_free_01FE9D90));
}

void func_free_01F74638(void)
{
    func_001BD148(&D_free_01FE9D90, 0, sizeof(D_free_01FE9D90));
}

void func_free_01F74660(void)
{
    func_free_01F72E80();
    func_free_01F73B60();
    func_free_01F74298();
    func_free_01F746C8();
    func_free_01F749A0();
}

void func_free_01F74698(void)
{
    func_free_01F74720();
    func_free_01F743C0();
    func_free_01F73C48();
    func_free_01F72EC0();
}

void func_free_01F746C8(void)
{
    if (!D_free_01FE9D90.depth) {
        func_free_01F73CD0();
        func_free_01F74428();
        func_free_01F72ED8(func_00159D20());
    }
    D_free_01FE9D90.depth++;
}

void func_free_01F74720(void)
{
    if (D_free_01FE9D90.depth == 1) {
        func_free_01F73D28();
        func_free_01F74488();
        func_free_01F72EF0(func_00159D20());
    }
    D_free_01FE9D90.depth--;
}

void func_free_01F74780(void)
{
    func_free_01F755D0(1);
    func_free_01F74AE8(1);
}

void func_free_01F747A0(void)
{
    func_free_01F755D0(0);
    func_free_01F74AE8(0);
}

void func_free_01F747C0(void)
{
    func_free_01F755D0(D_free_01FE9D90.menu);
    func_free_01F74AE8(D_free_01FE9D90.map);
}

void func_free_01F747F0(void)
{
    D_free_01FE9D90.menu = func_free_01F755E0();
    D_free_01FE9D90.map = func_free_01F74AF8();
    func_free_01F755D0(0);
    func_free_01F74AE8(0);
}

void func_free_01F74830(void)
{
    int i;
    if (!D_free_01FE9D90.depth) {
        func_free_01F746C8();
        for (i = 1; i <= 32; i++) {
            func_free_01F73E08(32 - i, 32);
            func_free_01F74570(32 - i, 32);
            func_free_01F73058(32 - i, 32);
            hhTaskTrans();
        }
        hhTaskTrans();
    }
}

void func_free_01F748D0(void)
{
    int i;
    func_free_01F755D0(0);
    func_free_01F74AE8(0);
    if (D_free_01FE9D90.depth == 1) {
        for (i = 1; i <= 32; i++) {
            func_free_01F73E08(i, 32);
            func_free_01F74570(i, 32);
            func_free_01F73058(i, 32);
            hhTaskTrans();
        }
        hhTaskTrans();
        func_free_01F74720();
    }
}

void func_free_01F74968(void)
{
    func_free_01F73E08(0, 1);
    func_free_01F74570(0, 1);
    func_free_01F73058(0, 1);
    func_free_01F746C8();
}

void func_free_01F749A0(void)
{
    func_free_01F755D0(0);
    func_free_01F74AE8(0);
    func_free_01F73E08(1, 1);
    func_free_01F74570(1, 1);
    func_free_01F73058(1, 1);
    func_free_01F74720();
}
