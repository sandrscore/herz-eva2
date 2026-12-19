#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Nothing to ask for if the other has no items. */
void func_free_01F091E8(Im *im)
{
    if (func_00165C68(im->pas) == 0)
        func_free_01F042F0(im, 105);
}
