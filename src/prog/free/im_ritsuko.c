#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Only Ritsuko can; the others go on with event 813. */
void func_free_01F0F260(Im *im)
{
    if (im->act != CP_RITSUKO)
        func_free_01F042F0(im, 813);
}

void func_free_01F0F290(Im *im)
{
    func_free_01F0F260(im);
}

void func_free_01F0F2A8(Im *im)
{
    func_free_01F0F260(im);
}
