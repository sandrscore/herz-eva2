#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Choosing an item to show somebody. */

/* The best of the items in list for a wish; -1 when none. */
int func_free_01F17370(int cid, int rank, int *list, int n)
{
    int best = 0;
    int r = -1;
    int want = func_00152DE0(cid, rank);
    int i;

    for (i = 0; i < n; i++) {
        int item = func_00166808(cid, list[i]);

        if (func_001652B0(item) == want) {
            int v = func_001652D0(item);

            if (v == 0)
                v = 0x7FFFFFFF;
            if ((v == best && func_0010CC00(2)) || best < v) {
                r = list[i];
                best = v;
            }
        }
    }
    return r;
}

int func_free_01F17460(int cid, int *list, int n)
{
    return list[func_0010CC00(n)];
}

int func_free_01F17498(int cid, int *list)
{
    int c = 0;
    int n = func_00165C68(cid);
    int i;

    for (i = 0; i < n; i++) {
        int kind = func_00165160(func_00166808(cid, i));

        if (kind == 1 || kind == 8)
            list[c++] = i;
    }
    return c;
}

int func_free_01F17550(int cid)
{
    int list[16];
    int n = func_free_01F17498(cid, list);
    int r;

    r = func_free_01F17370(cid, 1, list, n);
    if (r != -1)
        return r;
    r = func_free_01F17370(cid, 2, list, n);
    if (r != -1)
        return r;
    r = func_free_01F17370(cid, 3, list, n);
    if (r == -1)
        r = func_free_01F17460(cid, list, n);
    return r;
}

void func_free_01F17600(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        im->sno = func_free_01F05698(cid, "見せるアイテムを\n選んで下さい");
    else
        im->sno = func_free_01F17550(cid);
    func_free_01F03A20(im, "$o", func_001652F0(func_00166808(cid, im->sno)));
}
