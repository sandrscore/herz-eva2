#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 330 and 331: synchronisation training. */

short D_free_01F7D180[4] = {0, 0x60, 0x200, 0x160};
Vec4 D_free_01F7D190 = {0.0f, 0.0f, 0.0f, 0.0f};

void func_free_01F0F468(HHObject *prim, int v, int alpha)
{
    func_00133E10(*(HHMaterial **)prim->work, 0, v, 0x200, 0x100);
    func_0012B458(prim);
    func_0012B7A0(prim);
    hhPrimAddTRect(prim, 0, D_free_01F7D180, (alpha << 24) | 0x808080);
    func_0012B4A8(prim);
}

#ifdef NON_MATCHING /* s6 and s7 swapped (the end value and the parts) */
/* The synchronisation graph rises by the gain. */
void func_free_01F0F4E8(int cid, int gain)
{
    char name[0x50];
    int pic, face, label, graph, parts, a, b, i, v, se;
    int y, to;
    HHObject *prim;

    switch (cid) {
    case CP_SHINJI:
        pic = 1;
        face = 1;
        label = 7;
        break;
    case CP_ASUKA:
        pic = 2;
        face = 2;
        label = 8;
        break;
    case CP_REI:
        pic = 3;
        face = 3;
        label = 6;
        break;
    case CP_TOJI:
        pic = 4;
        face = 4;
        label = 8;
        break;
    case CP_KAWORU:
        pic = 5;
        face = 5;
        label = 8;
        break;
    default:
        ASSERT_AT("../im/im0331.c", 0x3B, 0);
        return;
    }
    y = 0x30;
    func_001BE248(name, "im/im03311%1d.zpt", pic);
    to = 0;
    graph = func_0014B898(name, 0x4000, 0x4000, 0x30);
    parts = func_0014B898("im/im033101.zpt", 0x4000, 0x4000, 0x30);
    a = func_0014BB88(parts, face, 16, 104, 0x2F);
    b = func_0014BB88(parts, label, 340, 288, 0x2F);
    prim = hhPrimCreate(0x30);
    func_00133F08(*(HHMaterial **)prim->work, func_0014BE58(graph));
    if (gain < 5)
        to = gain >= 0 ? 0x30 : 0x60;
    func_001213D8(prim, 1);
    func_0014B410(a);
    func_0014B410(b);
    for (i = 0; i <= 48; i++) {
        v = func_0014FAA0(0, 0x80, i, 48);
        func_0014B6C8(a, v);
        func_0014B6C8(b, v);
        func_free_01F0F468(prim, 0x30, v);
        hhTaskTrans();
    }
    se = func_0010FBB0(0x9054);
    for (i = 0; i < 120; i++) {
        y = func_0014FAA0(0x30, to, i, 120);
        func_free_01F0F468(prim, y, 0x80);
        hhTaskTrans();
    }
    for (i = 0; i <= 48; i++) {
        v = func_0014FAA0(0x80, 0, i, 48);
        func_0014B6C8(a, v);
        func_0014B6C8(b, v);
        func_free_01F0F468(prim, y, v);
        hhTaskTrans();
    }
    func_0010FEE0(se);
    hhObjectDestroy(prim);
    func_0014BCF8(a);
    func_0014BCF8(b);
    func_0014B988(parts);
    func_0014B988(graph);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im0331", func_free_01F0F4E8);
#endif

void func_free_01F0F800(int cid, int kind, Vec4 *pos)
{
    int map = func_free_01F4D128(cid);
    int n = func_free_01F439C8(map, kind, cid);

    if (n >= 0)
        func_free_01F6D278(map, n, pos);
}

void func_free_01F0F888(int a, int b)
{
    func_free_01F4C4C8(a, 0x20, &D_free_01F7D190, 0);
    func_free_01F4C4C8(b, 0x20, &D_free_01F7D190, 0);
    while (func_00159538(b) != 0x20 && func_00159538(a) != 0x20)
        hhTaskTrans();
}

void func_free_01F0F920(Im *im)
{
    int pas = im->pas;
    int act = im->act;
    int second = im->number == 330;
    int at, gain, n;

    if (im->kind) {
        func_free_01F748D0();
        func_free_01F04358(im);
        func_free_01F4D128(func_00159D20());
        func_free_01F43E30(func_00159D20(), 0x27);
        func_free_01F435D8(0x27, 0, 0);
        func_free_01F03AD8(im, 5);
        func_free_01F06640(im, 0, "im/im033102.zpt", 0x4000, 0x4000, 0x64);
        func_free_01F06740(im, 0);
        imFadeIn(im);
        func_free_01F74830();
        func_00169CC8(0x63, 24);
    } else {
        func_free_01F0F888(pas, act);
    }
    at = func_00152BC8(pas);
    func_free_01F02C38(im, pas, second + 1, pas, act);
    func_free_01F01F80(im);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    func_00157E10(pas);
    gain = func_00152BC8(pas) - at;
    if (im->kind)
        func_free_01F0F4E8(pas, gain);
    if (gain >= 5)
        n = 2;
    else if (gain >= 0)
        n = 3;
    else
        n = 4;
    func_free_01F02C38(im, act, second + n, act, pas);
    func_free_01F01F80(im);
    if (im->kind) {
        func_00169BE0("im0330", 0x63, 24);
        func_free_01F067A8(im, 0);
        func_free_01F066D8(im, 0);
    }
    if (im->kind) {
        fcAIStateNextReserve(pas, 0x14B);
        fcAIStateNextReserve(act, 0x14B);
    } else {
        func_free_01F43E30(pas, 0x20);
        func_free_01F43E30(act, 0x20);
    }
}

void func_free_01F0FB60(Im *im)
{
    int cid = im->act;

    func_free_01F43E30(cid, 0x20);
    if (cid == func_00159D20())
        func_free_01F43598(0x20);
}
