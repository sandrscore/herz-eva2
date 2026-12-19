#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 598: wandering about the city. */

const char *D_free_01F7D480[3] = {"家に戻る", "あてもなく\nさまよう", 0};
Vec4 D_free_01F7D490 = {0.0f, 0.0f, 0.0f, 0.0f};

/* Where each one lives. */
int func_free_01F14730(int cid)
{
    switch (cid) {
    case CP_SHINJI:
    case CP_ASUKA:
    case CP_MISATO:
        return 2;
    case CP_REI:
        return 19;
    default:
        return 0;
    }
}

void func_free_01F14770(int cid, int map, int from, Vec4 *pos)
{
    int n = func_free_01F439C8(map, from, cid);

    if (n >= 0)
        func_free_01F6D278(map, n, pos);
}

void func_free_01F147D8(Im *im)
{
    int cid = im->act;
    int turn = 0;
    int how = 0;
    int sel, map;
    Vec4 pos;

    func_free_01F748D0();
    func_free_01F04358(im);
    func_free_01F43E30(cid, 0x27);
    func_free_01F43598(0x27);
    func_00166BA0(cid, 3);
    func_00166BE8(cid, 3);
    do {
        func_free_01F06640(im, 0, func_free_01F10680(turn & 1 ? "im03590" : "im05980"), 0x4000, 0x4000, 0x64);
        func_free_01F06740(im, 0);
        imFadeIn(im);
        if (func_free_01F38BC0() < 120 && func_free_01F387B0()) {
            how = 1;
            break;
        }
        func_free_01F03AD8(im, 120);
        if (turn > 0 && func_0010CC00(100) < 10) {
            how = 2;
            break;
        }
        turn++;
        func_free_01F02C38(im, 0, 4, 0, 0);
        sel = func_001615B0(D_free_01F7D480);
        func_free_01F04358(im);
        func_free_01F066D8(im, 0);
    } while (sel == 1);
    switch (how) {
    case 1:
        func_free_01F066D8(im, 0);
        func_free_01F31188(cid, 0x169);
        break;
    case 2:
        func_free_01F066D8(im, 0);
        func_free_01F06640(im, 0, "im/im059811.zpt", 0x4000, 0x4000, 0x64);
        func_free_01F06740(im, 0);
        imFadeIn(im);
        func_free_01F02C38(im, 0, 6, 0, 0);
        func_free_01F02C38(im, cid, 1, cid, 0);
        func_free_01F02C38(im, 0, 7, 0, 0);
        func_free_01F04358(im);
        func_free_01F066D8(im, 0);
        func_001579C8(cid, -1, 0x27, 0, 0, 0x3BB, 0x2D, 800);
        /* fall through */
    case 0:
        map = func_free_01F14730(cid);
        func_free_01F43E30(cid, map);
        func_free_01F435D8(map, 1, 1);
        func_free_01F14770(cid, func_free_01F4D128(cid), 0x1F, &pos);
        func_free_01F4BB70(cid, &pos);
        imFadeIn(im);
        func_free_01F74830();
        func_free_01F02C38(im, cid, 8, cid, 0);
        func_00166BA0(cid, 1);
        func_00166BE8(cid, 0);
        break;
    }
}

void func_free_01F14B08(Im *im)
{
    int cid = im->act;
    int map;
    Vec4 pos;

    func_free_01F4C4C8(cid, 0x1F, &D_free_01F7D490, 0);
    func_free_01F4C880(cid);
    func_free_01F03AD8(im, 120);
    map = func_free_01F14730(cid);
    func_free_01F14770(cid, map, 0x1F, &pos);
    func_free_01F4C4C8(cid, map, &pos, 0);
    func_free_01F4C880(cid);
}

void func_free_01F14BA0(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F147D8(im);
    else
        func_free_01F14B08(im);
}
