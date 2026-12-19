#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 576: ringing at the door; someone answers or not. */

int func_free_01F12A80(Im *im)
{
    int sel, n;

    func_free_01F06640(im, 0, "im/im057601.zpt", 0x4000, 0x4000, 0x48);
    func_free_01F06780(im, 0);
    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F02C38(im, 0, 4, im->act, 0);
    func_free_01F02C38(im, 0, 5, im->act, 0);
    func_free_01F02C38(im, 0, 6, im->act, 0);
    func_00161070();
    func_00161178(-1, "入る");
    func_00161178(-1, "入らない");
    sel = func_00161348();
    func_001614C8();
    if (sel == 0) {
        n = 0;
        func_free_01F02C38(im, im->act, 2, im->act, 0);
    } else {
        n = 1;
        func_free_01F02C38(im, im->act, 3, im->act, 0);
    }
    func_free_01F12A58(im);
    func_free_01F067A8(im, 0);
    return n;
}

void func_free_01F12BC0(Im *im)
{
    func_free_01F06640(im, 0, "im/im057601.zpt", 0x4000, 0x4000, 0x48);
    func_free_01F06780(im, 0);
    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F3D188(im->pas, 2);
}

void func_free_01F12C28(Im *im)
{
    func_00169C48(0x63, 0x30);
    func_free_01F06640(im, 0, "im/im057602.zpt", 0x4000, 0x4000, 0x48);
    func_free_01F06780(im, 0);
    func_free_01F03938(im);
    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F03968(im);
    func_free_01F3D188(im->pas, 2);
}

void func_free_01F12CB0(Im *im)
{
    func_free_01F3D118(im->pas, 2);
}

void func_free_01F12CD0(Im *im)
{
    int door = fmCharaMapChangeDestGet(im->act);
    int mine = im->act == func_00159D20();
    int i;

    func_free_01F04578(im, 0x1F);
    for (i = 0; i < 20; i++) {
        int cid = func_free_01F404C0(door);

        if (cid) {
            func_free_01F02DE8(im, cid);
            switch (im->kind) {
            case 1:
                func_free_01F12BC0(im);
                break;
            case 2:
                func_free_01F12C28(im);
                break;
            default:
                func_free_01F12CB0(im);
                break;
            }
            return;
        }
        if (mine)
            break;
        func_free_01F03AD8(im, 1);
    }
    func_free_01F04328(im);
    im->xC4 = mine ? func_free_01F12A80(im) : 1;
}
