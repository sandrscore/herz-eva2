#include "common.h"
#include "im.h"

/* Event 296: first time or not, for Shinji and Asuka. */
void func_free_01F0F068(Im *im)
{
    int flag, n;

    func_001433A8("im0296 chr =%d\n", im->act);
    switch (im->act) {
    case CP_SHINJI:
        flag = 0xA13;
        break;
    case CP_ASUKA:
        flag = 0xA14;
        break;
    default:
        return;
    }
    if (!func_00164CA0(flag)) {
        func_00164C18(flag, 1);
        n = 1;
    } else {
        n = 2;
    }
    func_free_01F03910(im, "$0", n);
}
