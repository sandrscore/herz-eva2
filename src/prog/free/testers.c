#include "common.h"
#include "im.h"

/* What two of the programmers want run at the start. */

void func_free_01F1E130(void)
{
    func_free_01F01480();
}

void func_free_01F1E148(void)
{
    func_free_01F01480();
}

void func_free_01F1E160(unsigned char *who)
{
    if (who == &D_001D3914) {
        if (*who == 3)
            func_free_01F1E130();
        if (*who == 4)
            func_free_01F1E148();
    }
}
