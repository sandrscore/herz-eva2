#include "common.h"
#include "desktop_place.h"
#include "fmmap.h"
#include "f2info.h"
#include "desktop_pointer.h"

extern struct {
    int cid, archive, window;
    union {
        struct {
            int sheet, icon, marks[4], sash, background, cursor;
        };
        int sprites[9];
    };
} D_free_01FE9F00;

extern unsigned char D_free_01F8EA08[];

int func_free_01F76F80(int index)
{
    return index + 1;
}

#ifdef EVA2_DESKTOP
extern void func_0016C640(int n, void (*func)(int, void *), void *arg);
static int max_shown;                   /* the highest level shown */
static void desktop_info_list(int sno, void *arg);
#endif

void func_free_01F76F88(int index)
{
    int level = func_00167140(D_free_01FE9F00.cid, index);
    int i;

#ifdef EVA2_DESKTOP
    max_shown = level;
#endif
    func_0016C590(D_free_01FE9F00.window);
    func_0014B410(D_free_01FE9F00.icon);
    for (i = 0; i < 4; i++) {
        if (i <= level) {
            func_0014B410(D_free_01FE9F00.marks[i]);
            func_0014B6C8(D_free_01FE9F00.marks[i], 64);
        } else {
            func_0014B458(D_free_01FE9F00.marks[i]);
        }
    }
}

void func_free_01F77028(void)
{
    func_0016C5E8(D_free_01FE9F00.window);
    func_0014B458(D_free_01FE9F00.icon);
    func_0014B458(D_free_01FE9F00.marks[0]);
    func_0014B458(D_free_01FE9F00.marks[1]);
    func_0014B458(D_free_01FE9F00.marks[2]);
    func_0014B458(D_free_01FE9F00.marks[3]);
    func_0014B458(D_free_01FE9F00.cursor);
}

void func_free_01F77080(int index, void *arg)
{
    func_free_01F76F88(func_free_01F76F80(index));
}

void func_free_01F770A0(void)
{
    int i;

    D_free_01FE9F00.archive = func_001509E0("free/status.har");
    D_free_01FE9F00.sash = func_0014B898("sash17", 0, 0, 128);
    PLACE(BAR);
    D_free_01FE9F00.background = func_0014B898("nervback", 0x4000, 0x4000, 52);
    PLACE(MIDDLE);
    func_0016A3D8(D_free_01FE9F00.sash, 1, 2, D_free_01FE9F00.background, 48);
    func_0016A9D8();
    D_free_01FE9F00.sheet = func_0014B898("stinfo01", 0, 0, 128);
    D_free_01FE9F00.icon = func_0014BB88(D_free_01FE9F00.sheet, 2, 0, 0, 48);
    func_0014B410(D_free_01FE9F00.icon);
    D_free_01FE9F00.marks[0] = func_0014BB88(D_free_01FE9F00.sheet, 5, 300, 88, 48);
    D_free_01FE9F00.marks[1] = func_0014BB88(D_free_01FE9F00.sheet, 6, 300, 118, 48);
    D_free_01FE9F00.marks[2] = func_0014BB88(D_free_01FE9F00.sheet, 7, 300, 148, 48);
    D_free_01FE9F00.marks[3] = func_0014BB88(D_free_01FE9F00.sheet, 8, 300, 178, 48);
    D_free_01FE9F00.cursor = func_0014B898("stframe", 300, 88, 49);
    func_0014BDF0(D_free_01FE9F00.cursor, D_free_01F8EA08);
    D_free_01FE9F00.window = func_0016C340(36, 88, 10, 12, D_free_01FE9F00.icon, 48);
    for (i = 1; i <= 24; i++)
        func_0016C490(D_free_01FE9F00.window, func_00169A08(i));
    func_0016C4D0(D_free_01FE9F00.window, func_free_01F77080, NULL);
#ifdef EVA2_DESKTOP
    func_0016C640(D_free_01FE9F00.window, desktop_info_list, NULL);
#endif
    func_0016C780(D_free_01FE9F00.window);
}

void func_free_01F77288(void)
{
    int i;
    func_0016C440(D_free_01FE9F00.window);
    func_0016AA48();
    func_0016A4C8();
    for (i = 0; i < 9; i++)
        func_0014B988(D_free_01FE9F00.sprites[i]);
    func_00150A50(D_free_01FE9F00.archive);
}

void func_free_01F77300(int frame, int duration)
{
    int alpha = func_0014FAA0(0, 128, frame, duration);
    func_0016C7C0(D_free_01FE9F00.window, alpha);
    func_0014B6C8(D_free_01FE9F00.icon, alpha);
    alpha /= 2;
    func_0014B6C8(D_free_01FE9F00.marks[0], alpha);
    func_0014B6C8(D_free_01FE9F00.marks[1], alpha);
    func_0014B6C8(D_free_01FE9F00.marks[2], alpha);
    func_0014B6C8(D_free_01FE9F00.marks[3], alpha);
}

void func_free_01F77398(int index)
{
    int frame, duration = 8;
    func_free_01F76F88(index);
    func_0016C870(D_free_01FE9F00.window);
    for (frame = 1; frame <= duration; frame++) {
        func_free_01F77300(frame, duration);
        hhTaskTrans();
    }
    hhTaskTrans();
    func_0016C830(D_free_01FE9F00.window);
}

void func_free_01F77418(void)
{
    int frame, duration = 8;
    func_0016C870(D_free_01FE9F00.window);
    func_0014B458(D_free_01FE9F00.cursor);
    for (frame = 1; frame <= duration; frame++) {
        func_free_01F77300(duration - frame, duration);
        hhTaskTrans();
    }
    hhTaskTrans();
    func_free_01F77028();
}

void func_free_01F77490(int selected)
{
    int i;
    for (i = 0; i < 4; i++) {
        int sprite = D_free_01FE9F00.marks[i];
        if (i == selected) {
            func_0014B5A0(sprite, 286, 0x8000);
            func_0014B6C8(D_free_01FE9F00.marks[i], 128);
        } else {
            func_0014B5A0(sprite, 300, 0x8000);
            func_0014B6C8(D_free_01FE9F00.marks[i], 64);
        }
    }
    if (selected >= 0) {
        func_0014B5A0(D_free_01FE9F00.cursor, 280, selected * 30 + 82);
        func_0014B410(D_free_01FE9F00.cursor);
    } else {
        func_0014B458(D_free_01FE9F00.cursor);
    }
}

#ifdef EVA2_DESKTOP
extern void func_0014E508(int sno);     /* choose.c: the current line is chosen */

static int clicked = -1;                /* a level, while the list was still in use */

/* The level under the pointer, or -1. `press` as in desktop_hot. */
static int desktop_level(int level, int press, int *click)
{
    int i, no, hot, over = -1;

    for (i = 0; i <= max_shown; i++) {
        no = D_free_01FE9F00.marks[i];
        hot = desktop_hot(HOT_BUTTON, press, level == i ? 286 : 300, 88 + 30 * i, func_0014B9D8(no), func_0014BA18(no));
        if (hot)
            over = i;
        if (hot == 2)
            *click = i;
    }
    return over;
}

static void desktop_info_list(int sno, void *arg)
{
    clicked = -1;
    desktop_level(-1, 0, &clicked);
    if (clicked >= 0)
        func_0014E508(sno);
}
#endif

int func_free_01F77580(int index, int level)
{
    int prev = level;
    int max = func_00167140(D_free_01FE9F00.cid, index);
#ifdef EVA2_DESKTOP
    int over, none;

    if (clicked >= 0 && clicked <= max) {
        level = clicked;
        clicked = -1;
        func_free_01F77490(level);
        func_0010FBB0(61);
        return level;
    }
#endif

    while (1) {
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        desktop_hot(HOT_LIST, 0x40, 30, 84, 230, 296);
        over = desktop_level(level, 0x20, &none);
        if (over >= 0 && over != level) {
            level = over;
            func_0010FBB0(63);
        }
#endif
        if (D_00215814 & 0x1000) {
            level = level > 0 ? level - 1 : max;
            func_0010FBB0(63);
        }
        if (D_00215814 & 0x4000) {
            level = level < max ? level + 1 : 0;
            func_0010FBB0(63);
        }
        if (D_00215804 & 0x2C) {
            func_0010FBB0(61);
            break;
        }
        if (D_00215804 & 0x43) {
            func_0010FBB0(79);
            level = -1;
            break;
        }
        if (prev != level) {
            prev = level;
            func_free_01F77490(level);
        }
    }
    return level;
}

void func_free_01F77690(int win)
{
    int frame;
    for (frame = 1; frame <= 8; frame++) {
        func_0014CC58(win, frame * 16);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F776E8(int win)
{
    int frame, fade = 96;
    for (frame = 3; frame >= 0; frame--, fade -= 32) {
        func_0014CC58(win, fade);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F77748(int win, const char *text)
{
    char *buf = func_00150308();
    char *out = buf;
    while (*text) {
        if (text[0] == '$' && text[1] == 'n') {
            *out = 0;
            func_0014C670(win, buf);
            func_free_01F77690(win);
            func_0014C7A0(win);
            func_0014C760(win);
            func_free_01F776E8(win);
            text += text[2] == 10 ? 3 : 2;
            out = buf;
        } else {
            *out++ = *text++;
        }
    }
    *out = 0;
    if (*buf) {
        func_0014C670(win, buf);
        func_free_01F77690(win);
        func_0014C7A0(win);
        func_free_01F776E8(win);
    }
    func_00150350(buf);
}

void func_free_01F77868(int index, int level)
{
    int file = func_00147298("free/f2info.bin");
    char *entry = func_00147398(file, index + (level << 8));
    int win = func_0014C5D0(0x4000, 0x4000, 21, 12, -1);

    func_0014C268(win, 2, 0);
    func_free_01F77748(win, entry + 8);
    func_0014C610(win);
    func_00147338(file);
}

void func_free_01F77908(void)
{
    int choice;
    func_free_01F77398(1);
    while ((choice = func_0016C510(D_free_01FE9F00.window, -1)) >= 0) {
        int index = func_free_01F76F80(choice);

        func_free_01F77490(0);
        choice = func_free_01F77580(index, 0);
        if (choice >= 0) {
            func_free_01F77418();
            func_free_01F77490(-1);
            func_free_01F77868(index, choice);
            func_free_01F77398(index);
        }
        func_free_01F77490(-1);
    }
    func_free_01F77418();
}

void func_free_01F779C0(void)
{
    D_free_01FE9F00.cid = func_00159D20();
    func_001063F8(9);
    func_free_01F770A0();
    func_free_01F77908();
    func_free_01F77288();
    func_001063F8(0);
}
