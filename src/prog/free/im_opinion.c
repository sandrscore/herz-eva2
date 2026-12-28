#include "common.h"
#include "im.h"
#include "im_trace.h"
#include "desktop_pointer.h"

/* What the others think of someone. */

int func_free_01F0EC38(int cid, int *list)
{
    int i, n = 0;

    for (i = 1; i < CP_MAX; i++)
        if (cid != i && func_00167FA0(i) && func_001682D0(cid, i)) {
            *list++ = i;
            n++;
        }
    return n;
}

void func_free_01F0ECC8(int cid, int *list, int n)
{
    int spr[20];
    int win[2];
    int arrow[2];
    int now;
    int i, sel, redraw, last;
    char *buf;

    func_00169AC0(0x64, 0x40);
    buf = func_0016DA78();
    for (i = 0; i < n; i++) {
        func_001BE248(buf, "fs_%02d_01", list[i]);
        spr[i] = func_0014B898(buf, 28, 206, 0x41);
    }
    sel = 0;
    win[0] = func_0014C5D0(0x4000, 150, 20, 1, 0x40);
    win[1] = func_0014C5D0(124, 221, 16, 3, 0x40);
    func_00148FD0(0x4B);
    arrow[0] = func_001830A0(10, 60, 196, 0x40);
    arrow[1] = func_001830A0(11, 60, 302, 0x40);
    func_001063F8(9);
    now = 0;
    redraw = 1;
    last = n - 1;
    do {
        if (redraw) {
            int who = list[sel];

            redraw = 0;
            func_0014B458(spr[now]);
            now = sel;
            func_0014B410(spr[sel]);
            func_0014C760(win[0]);
            func_0014C6B0(win[0], "%sの、%sに対する人物評価", func_001697A8(who), func_001697A8(cid));
            func_0014C760(win[1]);
            func_free_01F05D48(buf, who, cid);
            func_0014C6B0(win[1], buf);
            if (sel == 0)
                func_001831E8(arrow[0]);
            else
                func_00183228(arrow[0]);
            if (sel == last)
                func_001831E8(arrow[1]);
            else
                func_00183228(arrow[1]);
        }
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        DESKTOP_NEXT();
        if (sel > 0)
            desktop_hot(HOT_SCROLL, 0x1000, 52, 188, 34, 26);
        if (sel < last)
            desktop_hot(HOT_SCROLL, 0x4000, 52, 294, 34, 26);
#endif
        if ((D_00215814 & 0x1000) && sel > 0) {
            sel--;
            func_00148FD0(0x3F);
            redraw = 1;
        }
        if ((D_00215814 & 0x4000) && sel < last) {
            sel++;
            func_00148FD0(0x3F);
            redraw = 1;
        }
    } while (!(D_00215804 & 0x6F));
    func_00148FD0(0x3D);
    func_001063F8(0);
    func_0014C610(win[1]);
    func_0014C610(win[0]);
    func_00183198(arrow[0]);
    func_00183198(arrow[1]);
    for (i = 0; i < n; i++)
        func_0014B988(spr[i]);
    func_0016DA90(buf);
    func_00169BC8(0x64);
}

void func_free_01F0EFD0(Im *im)
{
    int list[20];
    int n = func_free_01F0EC38(im->act, list);

    if (n > 0)
        func_free_01F0ECC8(im->act, list, n);
    else
        func_0014FC38("評価できる相手が存在しません。");
}
