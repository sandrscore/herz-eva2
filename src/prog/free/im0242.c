#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Searching a desk or locker; each hides one item. */

#define DROP_MAX 18

typedef struct Drop {
    unsigned short seat;
    unsigned short ino;
} Drop;

Drop D_free_01F7D108[DROP_MAX] = {
    {0x27, 0x35}, {0x25, 0x21}, {0x24, 0x26}, {0x26, 0x12}, {0xCF, 0x14}, {0xD0, 0x05},
    {0xD1, 0x01}, {0xD2, 0x15}, {0xD3, 0x0F}, {0xD4, 0x16}, {0xD5, 0x18}, {0xD6, 0x1E},
    {0xD7, 0x1F}, {0xD8, 0x3E}, {0xC8, 0x10}, {0xC9, 0x0F}, {0xCA, 0x0E}, {0xC7, 0x24},
};

void func_free_01F0E448(Im *im)
{
    int cid = im->act;
    int seat, i, flag, side = 0;
    Vec4 pos;
    int dir;

    func_free_01F3BFE8(cid, im->number);
    func_free_01F3C6B8(cid);
    seat = func_free_01F3C690(cid);
    switch (seat) {
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0xC7:
    case 0xC8:
    case 0xC9:
    case 0xCA:
        side = 1;
        break;
    }
    if (side) {
        func_free_01F3C850(cid, &pos, &dir);
        dir = (dir + 0x4000) % 0x10000;
        if (im->kind) {
            func_free_01F4BBF0(cid, dir);
        } else {
            func_free_01F4BA88(cid, dir);
            func_free_01F4DF78(cid);
        }
    }
    func_free_01F3C788(cid);
    func_free_01F052E8(cid, 0x570);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    for (i = 0; i < DROP_MAX; i++)
        if (D_free_01F7D108[i].seat == seat)
            break;
    if (i != DROP_MAX) {
        flag = i + 0xA30;
        func_free_01F052E8(cid, 0x2000570);
        if (!func_00164CA0(flag)) {
            int ino = D_free_01F7D108[i].ino;
            char *buf = func_0016DA78();

            func_001507C8(buf, "%sを見つけた。", func_001652F0(ino));
            func_free_01F029A8(im, 0, buf);
            func_0016DA90(buf);
            if (func_00165C68(cid) >= 16) {
                func_free_01F029A8(im, 0, "アイテムがいっぱいなので持つことができない。");
            } else {
                func_00165E08(cid, ino);
                func_00164C18(flag, 1);
            }
        } else {
            goto none;
        }
    } else {
    none:
        func_free_01F029A8(im, 0, "何も見つからない。");
    }
    func_free_01F3C218(cid);
}

void func_free_01F0E6A0(Im *im)
{
    if (im->kind)
        func_free_01F0E448(im);
}
