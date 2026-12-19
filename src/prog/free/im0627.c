#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 627: using an item. */

void func_free_01F16E90(int *a, int *b)
{
    int t = *a;

    *a = *b;
    *b = t;
}

/* The item for the person's strongest wish: -1 when none. */
int func_free_01F16EA8(int cid)
{
    int slot[16];
    int n = func_00165C68(cid);
    int i, j, rank;

    for (i = 0; i < n; i++)
        slot[i] = i;
    for (i = 0; i < n; i++)
        func_free_01F16E90(&slot[i], &slot[func_0010CC00(n)]);
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            int a = func_00166838(cid, slot[i]);
            int b = func_00166838(cid, slot[j]);

            if (func_001652D0(a) < func_001652D0(b))
                func_free_01F16E90(&slot[i], &slot[j]);
        }
    }
    for (rank = 1; rank < CP_MAX; rank++) {
        int want = func_00152DE0(cid, rank);

        for (i = 0; i < n; i++) {
            if (want == func_001652B0(func_00166838(cid, slot[i])))
                return slot[i];
        }
    }
    return -1;
}

/* Returns the motion to go on with. */
int func_free_01F17078(int cid, int sno)
{
    int motion, next;

    switch (func_00166AC8(cid, sno)) {
    case 1:
        motion = 0x520;
        next = 0x2000520;
        break;
    case 0:
        motion = 0x1A0;
        next = 0x20001A0;
        break;
    case 2:
        motion = 0x3F0;
        next = 0;
        break;
    default:
        motion = 0x1A0;
        next = 0x20001A0;
        break;
    }
    func_free_01F052E8(cid, motion);
    return next;
}

void func_free_01F17110(int cid, int motion)
{
    if (motion) {
        if (cid == func_00159D20())
            imMotionAuto(cid, motion);
        else
            func_free_01F052E8(cid, motion);
    }
}

void func_free_01F17188(Im *im)
{
    int sno = func_free_01F16EA8(im->act);

    if (sno != -1) {
        int motion;
        char *name;

        im->item = func_00166838(im->act, sno);
        motion = func_free_01F17078(im->act, sno);
        name = func_001697A8(im->act);
        func_001433A8("IM0627: %sが%sを使用しました。\n", name, func_00165C88(im->act, sno));
        func_free_01F3D898(im->act, sno);
        func_free_01F03BB0(im);
        func_free_01F17110(im->act, motion);
    }
}

void func_free_01F17260(Im *im)
{
    int sno;

    func_free_01F4AF28();
    func_free_01F748D0();
    func_free_01F784B8();
    func_free_01F74830();
    func_free_01F4AF58();
    sno = func_free_01F3D878();
    if (sno >= 0) {
        int motion;

        func_free_01F3B300();
        im->item = func_00166838(im->act, sno);
        motion = func_free_01F17078(im->act, sno);
        func_free_01F78510();
        func_free_01F04358(im);
        func_free_01F03BB0(im);
        func_free_01F17110(im->act, motion);
        imFadeIn(im);
        func_free_01F3B318();
    }
}

void func_free_01F17320(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F17260(im);
    else
        func_free_01F17188(im);
}
