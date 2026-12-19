#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F0C1C0(Im *im)
{
    func_free_01F038B0(im, 0);
    imFadeInTrap(im);
    func_free_01F052E8(im->pas, 0x4000610);
    func_free_01F038B0(im, 1);
}
