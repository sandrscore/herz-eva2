#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F0D528(Im *im)
{
    if (func_free_01F3CD40(1) == 1) {
        func_free_01F4A370(5, 2, im->act);
        func_free_01F052E8(im->act, 0x1000370);
    }
    func_free_01F030D8(im);
    func_free_01F05488(im->act, im->pas, 0x3000370);
    func_free_01F3C218(im->act);
    func_free_01F3C218(im->pas);
    GM_NO_SIBCALL(im);
}

void func_free_01F0D5A8(Im *im)
{
    func_free_01F0D528(im);
}
