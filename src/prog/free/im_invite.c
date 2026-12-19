#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Choosing where to go together. */

int D_free_01F7D958[3] = {2, 3, 4};
int D_free_01F7D968[3] = {1, 2, 3};
int D_free_01F7D978[3] = {0, 1, 2};

int func_free_01F18208(Im *im)
{
    int *place;
    const char *name[4];
    int i;

    switch (im->act) {
    case CP_GENDO:
    case CP_FUYUTSUKI:
        place = D_free_01F7D978;
        break;
    case CP_SHINJI:
    case CP_ASUKA:
    case CP_MISATO:
        place = D_free_01F7D958;
        break;
    default:
        place = D_free_01F7D968;
        break;
    }
    for (i = 0; i < 3; i++)
        name[i] = func_free_01F0FBB0(place[i]);
    name[3] = 0;
    return place[func_001615B0(name)];
}

void func_free_01F182D0(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int place;

    func_free_01F02C38(im, act, 1, act, pas);
    if (act == func_00159D20())
        place = func_free_01F18208(im);
    else
        place = func_free_01F0FCD0(im);
    func_free_01F03A20(im, "$o", func_free_01F0FBB0(place));
    func_free_01F02C38(im, act, 2, act, pas);
}
