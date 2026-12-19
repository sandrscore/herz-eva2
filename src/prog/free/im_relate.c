#include "common.h"
#include "im.h"

/* Which reply fits the relation between the two. */

int func_free_01F09230(int v)
{
    if (v < -1199)
        return 0;
    if (v < -799)
        return 1;
    if (v < -399)
        return 2;
    if (v < 400)
        return 3;
    if (v < 700)
        return 4;
    if (v < 1000)
        return 5;
    if (v < 1300)
        return 6;
    return 7;
}

/* Grade of the two strongest feelings, times 3, plus which two they are. */
int func_free_01F09290(int a, int b)
{
    int love = func_00152C40(a, b);
    int like = func_00152C08(a, b);
    int dear = func_00152C78(a, b);
    int n, pair;

    if (love > like) {
        if (like > dear) {
            pair = 1;
            n = func_free_01F09230(love + like);
        } else {
            pair = 2;
            n = func_free_01F09230(love + dear);
        }
    } else if (love > dear) {
        pair = 1;
        n = func_free_01F09230(love + like);
    } else {
        pair = 0;
        n = func_free_01F09230(like + dear);
    }
    return n * 3 + pair;
}

void func_free_01F09358(Im *im)
{
    int n = func_free_01F09290(im->act, im->pas);

    func_free_01F03910(im, "$0", n + 1);
}
