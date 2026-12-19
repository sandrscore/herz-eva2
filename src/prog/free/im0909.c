#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 909: washing one's hands, with a picture. */

void func_free_01F1C1E0(Im *im)
{
    func_free_01F04578(im, 30);
    if (im->kind) {
        func_free_01F06640(im, 0, "im/im090901.zpt", 0x4000, 0x4000, 0x30);
        func_free_01F02098(im, 30);
        func_free_01F06780(im, 0);
        func_free_01F02098(im, 90);
    }
    func_free_01F14210(im, 0);
    func_free_01F045A8(im, 30);
    if (im->kind) {
        func_free_01F02098(im, 30);
        func_free_01F067A8(im, 0);
        func_free_01F066D8(im, 0);
    }
}

void func_free_01F1C2B0(Im *im)
{
    func_free_01F16400(im, func_free_01F1C1E0);
}

int func_free_01F1C2D0(Im *im)
{
    return func_00180300(im->act, 5) < 80;
}

void func_free_01F1C2F8(Im *im)
{
    func_free_01F16728(im, func_free_01F1C2D0, func_free_01F1C1E0);
}

void func_free_01F1C320(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F1C2B0(im);
    else
        func_free_01F1C2F8(im);
}
