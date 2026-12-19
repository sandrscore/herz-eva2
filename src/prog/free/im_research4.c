#include "common.h"
#include "im.h"
#include "im_trace.h"

int func_free_01F19D18(Im *im)
{
    return func_free_01F19988(im) ? 0xA2C : -1;
}

void func_free_01F19D48(Im *im)
{
    func_free_01F19B28(im, func_free_01F19D18);
}
