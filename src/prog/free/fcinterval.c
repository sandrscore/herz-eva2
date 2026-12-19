#include "common.h"
#include "im.h"

/* How fast the needs grow (hours between steps). */
void func_free_01F40530(int cid, int k, int rate)
{
    fcAIStateSufUpdateIntervalSet(cid, k, func_0017AE98(k) * rate);
}

void func_free_01F40580(int cid)
{
    int k;

    for (k = 1; k < 6; k++)
        fcAIStateSufUpdateIntervalSet(cid, k, func_0017AE98(k));
}
