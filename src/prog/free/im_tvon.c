#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Watching television. */

void func_free_01F0D460(Im *im)
{
    func_free_01F3BFE8(im->act, 0x247);
    func_free_01F3C6B8(im->act);
    func_free_01F4A370(5, 1, im->act);
    func_free_01F052E8(im->act, 0x370);
    func_free_01F052E8(im->act, 0x2000370);
}
