#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 492 to 494: studying together at home. */

int func_free_01F11350(int cid)
{
    switch (cid) {
    case CP_SHINJI:
        return func_00167FD0(CP_ASUKA) ? 0x25 : 0x24;
    case CP_ASUKA:
        return 0x26;
    default:
        ASSERT_AT("../im/im0492.c", 0x23, 0);
    }
}

/* One sits down, the other stands behind. */
int func_free_01F113C0(Im *im, int sit, int stand)
{
    Vec4 pos, pos2;
    int dir, dir2;
    int map;

    func_free_01F3C190(sit, func_free_01F11350(sit));
    map = func_free_01F3C7E0(sit);
    func_free_01F3C850(sit, &pos, &dir);
    func_free_01F3C850(sit, &pos2, &dir2);
    pos2.w = pos.w = 1.0f;
    if (map == 4) {
        pos2.x -= 0.6f;
        dir2 = (dir2 + 0x5555) % 0x10000;
    } else {
        pos2.x += 0.4f;
        dir2 = (dir2 + 0x1555) % 0x10000;
    }
    pos2.z -= 0.2f;
    if (im->kind) {
        func_free_01F04358(im);
        func_free_01F4C130(sit, map, &pos, dir);
        func_free_01F4C130(stand, map, &pos2, dir2);
        func_free_01F10150(sit, 12, 0x580);
        func_free_01F4B850(sit, 0x1000580, "LocateKeep_im0492");
        func_free_01F4B850(stand, 0x600, "LocateKeep_im0492");
        func_free_01F038B0(im, stand != im->act);
        func_free_01F3C8E8(sit, 1);
        func_free_01F41388(map, 1);
        imFadeIn(im);
    }
    return sit;
}

/* Shinji or Asuka sits. */
void func_free_01F115C8(Im *im, int *sit, int *stand)
{
    int act = im->act;

    if (act == CP_SHINJI || act == CP_ASUKA) {
        *sit = act;
        *stand = im->pas;
    } else {
        *sit = im->pas;
        *stand = act;
    }
}

void func_free_01F11600(Im *im)
{
    int sit = im->act;
    int stand = im->pas;
    int both, a, b;

    both = func_free_01F11988(sit, stand);
    func_free_01F02C38(im, sit, 1, sit, stand);
    func_free_01F01F80(im);
    func_free_01F115C8(im, &sit, &stand);
    func_free_01F113C0(im, sit, stand);
    func_free_01F052E8(sit, 0x1000610);
    func_free_01F038E8(im, sit == im->act);
    imMotionAuto(stand, 0x350);
    a = func_free_01F11940(sit);
    b = func_free_01F11940(stand);
    func_free_01F02C38(im, sit, a + 2, sit, stand);
    func_free_01F02C38(im, stand, b + 6, stand, sit);
    func_free_01F02C38(im, sit, a + 10, sit, stand);
    func_free_01F02C38(im, stand, b + 14, stand, sit);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    func_free_01F02C38(im, 0, both + 18, 0, 0);
    func_free_01F118C8(im);
    imMotionAuto(stand, 0x2000350);
    func_free_01F052E8(sit, 0x4000580);
    func_free_01F10088(sit, func_free_01F117B0);
}

void func_free_01F117B0(int cid, Vec4 *pos)
{
    if (func_free_01F4D128(cid) == 4) {
        pos->x -= 0.1f;
        pos->z -= 0.1f;
    } else {
        pos->z -= 0.2f;
    }
}

void func_free_01F11818(Im *im)
{
    if (im->kind)
        func_free_01F11600(im);
}

void func_free_01F11840(Im *im)
{
    if (im->kind)
        func_free_01F11600(im);
}

void func_free_01F11868(Im *im)
{
    if (im->kind)
        func_free_01F11600(im);
}
