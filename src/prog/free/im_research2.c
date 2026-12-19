#include "common.h"
#include "im.h"
#include "im_trace.h"

int func_free_01F19C78(Im *im)
{
    return func_free_01F19988(im) ? 0xA2B : -1;
}

void func_free_01F19CA8(Im *im)
{
    func_free_01F19B28(im, func_free_01F19C78);
}
