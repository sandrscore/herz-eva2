#include "common.h"
#include "im.h"
#include "im_trace.h"

int func_free_01F19CC8(Im *im)
{
    return func_free_01F19988(im) ? 0xA2D : -1;
}

void func_free_01F19CF8(Im *im)
{
    func_free_01F19B28(im, func_free_01F19CC8);
}
