#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F105E0(Im *im)
{
    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F78860(im->act);
    func_free_01F74AE8(0);
    func_free_01F748D0();
    fcAIStateNPCPauseStart();
    if (func_free_01F62730(func_00159D20()))
        fvCharaDisperse(func_00159D20());
    func_free_01F3E098(30);
    func_free_01F74830();
    func_free_01F74AE8(1);
    func_free_01F31218();
    GM_NO_SIBCALL(im);
}
