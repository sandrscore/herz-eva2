/* Game side: menus from choose.c. */
#include "menu.h"
#include "tasks.h"
#include "desktop_pointer.h"
#include <stddef.h>

/* choose.c declares the pad mode as int, while pad.c uses short. */
extern short func_001063E8(void);
extern void func_001063F8(short mode);
extern void func_00106330(int mode);
static int get_mode(void) { return func_001063E8(); }
static void set_mode(int mode) { func_001063F8((short)mode); }

/* The monitor draws directly from the choice records. No HiG window,
 * cursor, text or sound resources are allocated for this selector. */
static int func_00147C90(void) { return 1; }
static void func_0014C268(int win, int mask, int on) {}
static void func_0014F040(int cur, int x, int y) {}
static void func_0014F180(int cur) {}
static void func_0014F1D8(int cur) {}
static void func_0014F310(int cur, int v) {}
static void func_0014D1B8(int text) {}
static void func_0014D618(int text, int k) {}
static void func_0014D3C8(int text, int v) {}
static void func_0014D238(int text, const char *fmt, ...) {}
static void func_00148FD0(int se) {}
/* No pointer either, and the chosen line is always shown. */
static int no_pointer(int kind, int press, int x, int y, int w, int h) { return 0; }
static int always_lit(int over) { return 1; }
#define desktop_hot no_pointer
#define desktop_lit always_lit
#define func_001063E8 get_mode
#define func_001063F8 set_mode
#define __builtin_stdarg_start __builtin_va_start
#include "../../src/choose.c"
#undef strlen
#undef my

Chooses D_002CB660;
static int active;
static const int modes[] = {0, 1, 8, 9};

static void prepare_menu(int rows, const char *items)
{
    Choose *menu = &D_002CB660.ent[0];
    D_002CB660.slot[0] = menu;
    menu->rows = rows;
    menu->flags = 7; /* wrap, confirm and cancel */
    func_0014D790(0);
    func_0014D7F8(0, items);
    active = 1;
}

void desktop_menu_reset(void)
{
    D_002CB660.slot[0] = NULL;
    active = 0;
}

static int run_menu(int start)
{
    int result = func_0014DDF8(0, start);
    desktop_menu_reset();
    return result;
}

int desktop_choose_slot(int start)
{
    if (active)
        return -1;
    prepare_menu(11, "01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11");
    return run_menu(start);
}

static void select_mode(void)
{
    int start = 0;
    for (int i = 0; i < 4; i++)
        if (modes[i] == get_mode())
            start = i;
    int result = run_menu(start);
    if (result >= 0)
        func_00106330(modes[result]);
}

void desktop_menu_open(void)
{
    if (active)
        return;
    prepare_menu(4, "Analog only\nLeft stick\nRight stick\nBoth sticks");
    hhTaskMake(select_mode, 1);
}

int desktop_menu_row(void)
{
    return active ? D_002CB660.ent[0].cur : -1;
}

const char *desktop_menu_label(int row)
{
    return D_002CB660.ent[0].item[row].str;
}
