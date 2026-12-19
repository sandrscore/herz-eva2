#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F1AD58(Im *im)
{
    int act = im->act;
    int pas = im->pas;

    imMotionAuto(act, 0x420);
    imMotionAuto(pas, 0);
    func_free_01F052D0(act, 0x420);
}
