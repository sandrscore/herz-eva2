#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 297 to 299: pocket money. */

void func_free_01F0F108(Im *im)
{
    int yen = func_001657F0(im->pas);

    if (yen >= func_00167E10(im->act))
        func_free_01F042F0(im, 299);
    else
        func_free_01F042F0(im, 298);
}

void func_free_01F0F170(Im *im)
{
    int yen = func_00167E10(im->pas);

    func_00165888(im->act, yen);
    func_00165850(im->pas, yen);
}

void func_free_01F0F1B8(Im *im)
{
    switch (im->pas) {
    case CP_SHINJI:
        func_00164C18(0xA15, 0);
        break;
    case CP_ASUKA:
        func_00164C18(0xA16, 0);
        break;
    }
}
