#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F18378(Im *im)
{
    int cid = im->act;

    func_free_01F748D0();
    func_free_01F3BFE8(cid, im->number);
    func_free_01F3C6B8(cid);
    func_free_01F3C788(cid);
    func_free_01F7A5A0();
    func_00169C48(0x1F, 0x30);
    func_00169D08(0x1F, 0x30);
    func_free_01F3C218(im->act);
    func_free_01F74830();
}
