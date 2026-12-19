#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F10500(Im *im)
{
    func_free_01F78860(im->act);
    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F4F098(im->act, 0x20);
    GM_NO_SIBCALL(im);
}
