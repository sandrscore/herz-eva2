#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F18438(Im *im)
{
    _fmCharaMotionJump(im->act, 0x4000360, "im0738");
    func_free_01F4DDB0(im->act, 0x4000360);
    fcLocateFree(im->act);
    fcAIStateModeSet(im->act, 0);
}
