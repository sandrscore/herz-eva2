#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F09398(Im *im)
{
    char buf[0x40];

    if (im->pas == func_00159D20()) {
        func_001507C8(buf, "%sが、近づいてきた。", func_001697A8(im->act));
        func_0014FC38(buf);
    }
}
