#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Picking things off the shelves of the shop. */

/* The player's shopping. */
void func_free_01F18B30(Im *im)
{
    func_free_01F3B300();
    func_free_01F748D0();
    func_free_01F79B10(im->act);
    func_free_01F03BB0(im);
    func_free_01F74830();
    func_free_01F3B318();
}

/* Somebody else's: up to three rounds, wish by wish. */
void func_free_01F18B78(Im *im)
{
    int cid = im->act;
    int want = func_00167E10(cid);
    int have = func_001657F0(cid);
    unsigned char *pick = func_0014A420(func_001653F0());
    unsigned char *shelf = func_0014A420(func_001653F0());
    int num = func_free_01F78BA8(cid, shelf);
    int rate = 100;
    int rank, most, max;

    if (have < want)
        rate = have * 100 / want;
    if (rate >= 50)
        most = 3;
    else if (rate >= 20)
        most = 2;
    else
        most = 1;
    func_001433A8("shopping MAX = %d\n", most);
    max = most;
    rank = 1;
    do {
        int room = func_free_01F78A38(cid);
        int kind, n, left;

        if (!room)
            break;
again:
        kind = func_00152DE0(cid, rank++);
        if (kind == 7 || kind == 14 || kind == 11 || kind == 15 || kind == 4)
            goto again;
        n = func_free_01F18E20(cid, kind, pick, shelf, num);
        if (n > 0) {
            int item = pick[func_0010CC00(n)];

            left = func_001657F0(cid) - func_free_01F78A90(cid);
            if (left >= func_001652D0(item)) {
                func_free_01F788A8(cid, item);
                if (max >= 2 && room >= 2 && (kind == 1 || kind == 2)) {
                    int item = pick[func_0010CC00(n)];

                    left = func_001657F0(cid) - func_free_01F78A90(cid);
                    if (left >= func_001652D0(item))
                        func_free_01F788A8(cid, item);
                }
            }
        }
        max--;
    } while (max > 0);
    func_0014A530(pick);
    func_0014A530(shelf);
    func_free_01F03BB0(im);
}

int func_free_01F18DE0(const void *a, const void *b)
{
    return func_001652D0(*(unsigned char *)a) - func_001652D0(*(unsigned char *)b);
}

/* What on the shelf answers a wish, can be paid for and is not owned yet; cheapest first. */
int func_free_01F18E20(int cid, int kind, unsigned char *pick, unsigned char *shelf, int num)
{
    int n = 0;
    int left = func_001657F0(cid) - func_free_01F78A90(cid);
    int i, j, c;

    for (i = 0; i < num; i++) {
        int item = shelf[i];

        if (func_001653B0(item, 0x20) && !func_001680D8(cid))
            continue;
        if (func_001652B0(item) != kind)
            continue;
        if (left < func_001652D0(item))
            continue;
        if (func_00165160(item) & 0xE) {
            c = func_00165C68(cid);
            for (j = 0; j < c; j++) {
                if (item == func_00166838(cid, j))
                    goto next;
            }
            c = func_free_01F789E8(cid);
            for (j = 0; j < c; j++) {
                if (item == func_free_01F789A8(cid, j))
                    goto next;
            }
        }
        if (item)
            pick[n++] = item;
next:;
    }
    if (n > 1)
        func_001BD2D8(pick, n, 1, func_free_01F18DE0);
    return n;
}

void func_free_01F18FE0(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20())
        func_free_01F18B30(im);
    else
        func_free_01F18B78(im);
}
