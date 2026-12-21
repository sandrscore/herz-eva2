#define EVA2_NO_HEADER_STRINGS /* no rodata */
#include "common.h"
#include "fmmap.h"

/* Each submenu remembers the last item selected. */
struct GmMenuItem {
    const char *name;
    void (*run)(void);
};

extern HHObject *D_free_01FB6270, *D_free_01F7EE30, *D_free_01F7EE34, *D_free_01F7EE38;
extern int D_free_01FB6274, D_free_01F7EE3C, D_free_01F7EE40, D_free_01F7EE44;
extern GmMenuItem D_free_01F7F7D0[];
extern int D_free_01F7F880;
extern GmMenuItem D_free_01F7F888[];
extern int D_free_01F7F920;
extern GmMenuItem D_free_01F7F928[];
extern int D_free_01F7F958;
extern GmMenuItem D_free_01F7F960[];
extern int D_free_01F7FA80;
extern GmMenuItem D_free_01F7FA88[];
extern int D_free_01F7FAC8;
extern GmMenuItem D_free_01F7FAD0[];
extern int D_free_01F7FB30;
extern GmMenuItem D_free_01F7FB38[];
extern int D_free_01F7FBA8;
extern GmMenuItem D_free_01F7FBB0[];
extern int D_free_01F7FC98;
extern GmMenuItem D_free_01F7FCA0[];
extern int D_free_01F7FD20;
extern GmMenuItem D_free_01F7FD28[];
extern int D_free_01F7FD98;
extern GmMenuItem D_free_01F7FDA0[];
extern int D_free_01F7FE20;

void func_free_01F20170(void) {
}

void func_free_01F20178(void)
{
    D_free_01FB6270 = NULL;
    D_free_01F7EE30 = NULL;
    D_free_01F7EE34 = NULL;
    D_free_01FB6274 = 0;
    if (D_001D3914 == 5 || D_001D3914 == 7) {
        func_free_01F21A38();
        func_free_01F20170();
    }
    D_free_01F7EE40 = 3;
    D_free_01F7EE44 = 0;
    D_free_01F7EE3C = 1;
    func_free_01F2FC40();
    func_free_01F2F630();
}

void func_free_01F20200(void)
{
    func_free_01F2F6A8();
    func_free_01F2FC88();
    if (D_free_01FB6270) {
        hhObjectDestroy(D_free_01FB6270);
        D_free_01FB6270 = NULL;
    }
    if (D_free_01F7EE30) {
        func_001172A0(D_free_01F7EE30);
        D_free_01F7EE30 = NULL;
    }
    if (D_free_01F7EE34) {
        hhObjectDestroy(D_free_01F7EE34);
        D_free_01F7EE34 = NULL;
    }
    if (D_free_01F7EE38) {
        hhObjectDestroy(D_free_01F7EE38);
        D_free_01F7EE38 = NULL;
    }
}

#ifdef NON_MATCHING /* Initial result and menu exit branches differ. */
unsigned int func_free_01F202B0(void)
{
    int paused, old, sel;
    void (*run)(void);

    if (!D_free_01F7EE3C || !(D_001D3910 & 0x1000))
        return 1;
    paused = func_free_01F318B8();
    if (!paused)
        fcAIStateDebugPauseStart();
    else
        fcAIStateSuspend(func_00159D20());
    old = func_0012A508(0, 0x20);
    func_0012A4B8(0, 0x20, 0);
    hhTaskTrans();
    for (;;) {
        sel = func_0015B4F8(D_free_01F7F7D0, 22, 0x4000, 0x4000, D_free_01F7F880);
        if (sel < 0)
            break;
        D_free_01F7F880 = sel;
        run = D_free_01F7F7D0[sel].run;
        if (!run) {
            if (func_free_01F20F40())
                break;
        } else {
            run();
            sel = -1;
            if (run == func_free_01F24180) {
                old = 1;
                break;
            }
        }
    }
    hhTaskTrans();
    func_0012A4B8(0, 0x20, old);
    if (!paused)
        func_free_01F316F0();
    else
        fcAIStateResume(func_00159D20());
    return sel < 0;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/freedbg", func_free_01F202B0);
#endif

void func_free_01F20440(void)
{
    D_free_01F7F920 = func_free_01F206C0(D_free_01F7F888, 19, D_free_01F7F920);
}

void func_free_01F20480(void)
{
    D_free_01F7F958 = func_free_01F206C0(D_free_01F7F928, 6, D_free_01F7F958);
}

void func_free_01F204C0(void)
{
    D_free_01F7FA80 = func_free_01F206C0(D_free_01F7F960, 36, D_free_01F7FA80);
}

void func_free_01F20500(void)
{
    D_free_01F7FAC8 = func_free_01F206C0(D_free_01F7FA88, 8, D_free_01F7FAC8);
}

void func_free_01F20540(void)
{
    D_free_01F7FB30 = func_free_01F206C0(D_free_01F7FAD0, 12, D_free_01F7FB30);
}

void func_free_01F20580(void)
{
    D_free_01F7FBA8 = func_free_01F206C0(D_free_01F7FB38, 14, D_free_01F7FBA8);
}

void func_free_01F205C0(void)
{
    D_free_01F7FC98 = func_free_01F206C0(D_free_01F7FBB0, 29, D_free_01F7FC98);
}

void func_free_01F20600(void)
{
    D_free_01F7FD20 = func_free_01F206C0(D_free_01F7FCA0, 16, D_free_01F7FD20);
}

void func_free_01F20640(void)
{
    D_free_01F7FD98 = func_free_01F206C0(D_free_01F7FD28, 14, D_free_01F7FD98);
}

void func_free_01F20680(void)
{
    D_free_01F7FE20 = func_free_01F206C0(D_free_01F7FDA0, 16, D_free_01F7FE20);
}

int func_free_01F206C0(GmMenuItem *menu, int count, int cursor)
{
    int sel;

    for (;;) {
        sel = func_0015B4F8(menu, count, 0x4000, 0x4000, cursor);
        if (sel < 0)
            break;
        cursor = sel;
        if (!menu[sel].run) {
            if (func_free_01F20F40())
                break;
        } else {
            menu[sel].run();
        }
    }
    return cursor;
}

void func_free_01F20750(int *x, int *z)
{
    func_free_01F20770(x, z, 0, 0);
}
