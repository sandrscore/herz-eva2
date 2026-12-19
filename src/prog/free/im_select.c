#include "common.h"
#include "im.h"

/* Choice windows of events: a person, an item, a shop. */

#define CENTER 0x4000

extern int D_free_01F7C880[][3][2];                 /* wares by hour class */

/* Choose one of those a and b both know. */
int func_free_01F05540(int a, int b, const char *title)
{
    int win, sno, i, r;

    win = func_0014C5D0(CENTER, 0x50, 8, 2, -1);
    sno = func_0014DAB0(CENTER, 0xA0, 6, 8, -1);
    for (i = 1; i < CP_MAX; i++) {
        if (i == a || i == b)
            continue;
        if (!func_00167FA0(i) || func_00167FB8(i))
            continue;
        if (!func_001682D0(a, i))
            continue;
        if (b && !func_001682D0(b, i))
            continue;
        func_0014DCE0(sno, i, func_001695D8(0, i));
    }
    func_0014C670(win, title);
    func_0014CC18(win, 2);
    func_0014E6B0(sno, 2);
    r = func_0014DDF8(sno, 0);
    func_0014DC50(sno);
    func_0014C610(win);
    return r;
}

/* Choose one of a person's items. */
int func_free_01F05698(int cid, const char *title)
{
    int n = func_00165C68(cid);
    int win = func_0014C5D0(CENTER, 0x50, 8, 2, -1);
    int sno = func_0014DAB0(CENTER, 0xA0, 10, 8, -1);
    int i, r;

    func_0014E258(sno, 4, 0);
    for (i = 0; i < n; i++)
        func_0014DCB0(sno, (const char *)func_00165C88(cid, i));
    func_0014C670(win, title);
    func_0014CC18(win, 2);
    func_0014E6B0(sno, 2);
    r = func_0014DDF8(sno, 0);
    func_0014DC50(sno);
    func_0014C610(win);
    return r;
}

/* The shop; returns the item bought or 0. */
int func_free_01F057B0(void)
{
    int win[2];
    int cid, hour, money, sno, i, r, price;
    const char *name;

    cid = func_00159D20();
    money = func_001657F0(cid);
    hour = func_0015CA88();
    win[0] = func_0014C5D0(CENTER, 0x3C, 13, 1, -1);
    win[1] = func_0014C5D0(CENTER, 0x13A, 13, 2, -1);
    sno = func_0014DAB0(CENTER, 0x6E, 13, 7, -1);
    for (i = 0; i < 6; i++) {
        int ino = D_free_01F7C880[hour][0][i];

        price = func_001652D0(ino);
        name = (const char *)func_001652F0(ino);
        func_0014DD50(sno, "%-20s%3d 円", name, func_001652D0(ino));
        if (money < price)
            func_0014E7F0(sno, i, 1);
    }
    func_0014DCB0(sno, "やっぱり買わない");
    func_0014C670(win[0], "購入する商品を選んで下さい");
    func_0014C6B0(win[1], "現在の所持金\n　　　　　　　 %8d 円", func_001657F0(cid));
    r = func_0014DDF8(sno, 0);
    func_0014DC50(sno);
    func_0014C610(win[0]);
    func_0014C610(win[1]);
    if (r < 0 || r >= 6)
        return 0;
    return D_free_01F7C880[hour][0][r];
}
