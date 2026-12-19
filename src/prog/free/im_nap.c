#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Dozing and other short pauses: those at work take half as long. */

int func_free_01F1DEE8(int cid)
{
    switch (cid) {
    case CP_MISATO:
    case CP_GENDO:
    case CP_FUYUTSUKI:
    case CP_RITSUKO:
    case CP_MAYA:
    case CP_HYUGA:
    case CP_AOBA:
    case CP_KAJI:
    case CP_KAWORU:
        return 1;
    default:
        return 0;
    }
}

void func_free_01F1DF18(Im *im, int n)
{
    if (func_free_01F1DEE8(im->act))
        n /= 2;
    func_free_01F03AD8(im, n);
}

void func_free_01F1DF68(Im *im)
{
    func_free_01F1DF18(im, func_00152690(4, 6));
}

int func_free_01F1DFA0(int cid)
{
    int item[CP_MAX] = {0, 8, 8, 8, 11, 11, 11, 11, 8, 11, 11, 11, 8, 8, 8, 8, 11};

    return item[cid];
}

void func_free_01F1E070(Im *im)
{
    func_001650E0(im->act, func_free_01F1DFA0(im->act));
    func_free_01F1DF18(im, 5);
}

void func_free_01F1E0B0(Im *im)
{
    func_free_01F14210(im, 1);
}

void func_free_01F1E0C8(Im *im)
{
    func_00180388(im->act, 1, 60);
    func_free_01F1DF18(im, 30);
}

void func_free_01F1E100(Im *im)
{
    func_free_01F13BC0(im);
}

void func_free_01F1E118(Im *im)
{
    func_free_01F1DF18(im, 15);
}
