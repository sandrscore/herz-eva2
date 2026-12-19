#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F0F028(Im *im)
{
    int cid = im->act;

    if (func_free_01F488E0(cid))
        func_free_01F48D68(cid, 1);
    GM_NO_SIBCALL(im);
}
