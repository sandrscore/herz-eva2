#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Script variables. */

void func_free_01F03910(Im *im, const char *var, int v)
{
    if (im->kind)
        func_00148668(im->code.handle, var, v);
}
