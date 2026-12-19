#include "common.h"
#include "im.h"

/* What depends on how many angels have come. */
int func_free_01F401F8(void)
{
    static unsigned char rate[] = {
        0, 50, 50, 55, 60, 64, 68, 72, 75, 78, 81, 84, 86, 88, 90, 92, 94, 95, 96
    };

    int count = func_0014FBD0(func_0017AE68(), 0, 19);          /* sic: 19 entries */

    return rate[count];
}

/* Everybody's needs at the start. */
void func_free_01F40230(void)
{
    int cid;
    int count = func_0017AE68();

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        if (cid == func_00159D20()) {
            func_00180330(cid, 1, 100);
            func_00180330(cid, 2, 100);
            func_00180330(cid, 3, 100);
            func_00180330(cid, 4, 100);
            func_00180330(cid, 5, 100);
        } else if (func_00167FA0(cid)) {
            if (count == 1) {
                func_00180330(cid, 1, 80);
                func_00180330(cid, 2, 80);
                func_00180330(cid, 3, 80);
                func_00180330(cid, 4, 80);
                func_00180330(cid, 5, 80);
            } else {
                func_00180330(cid, 1, func_0010CC00(41) + 40);
                func_00180330(cid, 2, func_0010CC00(61) + 20);
                func_00180330(cid, 3, func_0010CC00(21) + 80);
                func_00180330(cid, 4, func_0010CC00(81));
                func_00180330(cid, 5, func_0010CC00(41) + 40);
            }
        }
    }
}
