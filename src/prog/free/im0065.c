#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 65: teaching the mystery of im0044.c. */

#define NAZO_TOP 1
#define NAZO_MAX 25

/* Action number of learning a mystery. */
int func_free_01F0B7D8(int Mystery)
{
    ASSERT_AT("../im/im0065.c", 0x12, Mystery>=NAZO_TOP&&Mystery<NAZO_MAX);
    return Mystery + 930;
}

void func_free_01F0B820(int cid, int other, int nazo)
{
    unsigned char bad[3] = {0x2A, 0x32, 0x33};
    int power[4] = {0, 200, 250, 300};
    int emo = 13;
    int know = func_001672B0(cid);
    int lv, n, t;

    if (know < func_0010CC00(200)) {
        if (100 - know >= func_0010CC00(200))
            emo = func_0010CC00(2) == 0 ? 0x17 : 0x1A;
        else
            emo = bad[func_0010CC00(3)];
    }
    lv = func_00167140(cid, nazo);
    t = func_0015F518(cid, 0);
    if (t == 0)
        t = 1;
    n = power[lv] * (sqrtf(t) * 0.25f + 0.75f);
    func_001579C8(cid, -1, 0, cid, other, func_free_01F0B7D8(nazo), emo, n);
}

void func_free_01F0B9E0(Im *im, int cid, int other, int nazo)
{
    func_001671A8(cid, nazo);
    func_free_01F0B820(cid, other, nazo);
}

void func_free_01F0BA30(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int nazo = im->nazo;

    if (im->kind) {
        int lv = func_00167140(pas, nazo);

        func_free_01F03A20(im, "$o", func_00169A08(nazo));
        func_free_01F03A20(im, "$p", func_00169A38(lv + 1));
        func_free_01F03A20(im, "$q", func_00169A38(lv));
        func_free_01F02C38(im, 0, 2, act, pas);
        if (pas == func_00159D20())
            func_free_01F02C38(im, 0, 3, pas, act);
    }
    func_free_01F0B9E0(im, pas, act, nazo);
}
