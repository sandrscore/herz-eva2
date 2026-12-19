#include "common.h"
#include "im.h"
#include "im_trace.h"

/* A full-figure picture slides past while two persons embrace. */

#define SKIP() \
    hhTaskTrans(); \
    if (func_free_01F03368()) \
        return

int func_free_01F03320(int cid)
{
    if (cid == CP_RITSUKO && !func_free_01F62D00(cid, func_free_01F4D128(cid)))
        return 1;
    return 0;
}

int func_free_01F03368(void)
{
    return (D_00215804 & 0x40) != 0;
}

void func_free_01F03380(int no)
{
    int t, y, a, n;

    n = 48;
    for (t = 1; t <= n; t++) {
        y = func_0014FAF8(0, -128, t, n);
        a = func_0014FAF8(0, 128, t, n);
        func_0014B5A0(no, 0x4000, y);
        func_0014B6C8(no, a);
        SKIP();
    }
    n = 60;
    for (t = 1; t <= n; t++) {
        SKIP();
    }
    n = 24;
    for (t = 1; t <= n; t++) {
        func_0014B6C8(no, func_0014FAA0(128, 0, t, n));
        SKIP();
    }
    hhTaskTrans();
}

void func_free_01F034E0(int no)
{
    int t, y, a, n;

    func_0014B5A0(no, 0x4000, -320);
    n = 48;
    for (t = 1; t <= n; t++) {
        y = func_0014FAF8(-320, -448, t, n);
        a = func_0014FAF8(0, 128, t, n);
        func_0014B5A0(no, 0x4000, y);
        func_0014B6C8(no, a);
        SKIP();
    }
    n = 60;
    for (t = 1; t <= n; t++) {
        SKIP();
    }
    n = 24;
    for (t = 1; t <= n; t++) {
        func_0014B6C8(no, func_0014FAA0(128, 0, t, n));
        SKIP();
    }
    hhTaskTrans();
}

void imBodyEffect(Im *im)
{
    char name[0x40];
    int no;

    if (im->act == func_00159D20()) {
        if (!func_free_01F03320(im->pas))
            func_001BE248(name, "body/b%02d_06.zpt", im->pas);
        else
            func_001BE248(name, "body/b%02d_07.zpt", im->pas);
        no = func_0014B898(name, 0x4000, 0, 0x30);
        func_00169CC8(0x3F, 24);
        func_0014B410(no);
        switch (im->number) {
        case 18:
            func_free_01F03380(no);
            break;
        case 89:
            func_free_01F034E0(no);
            break;
        }
        func_0014B988(no);
        func_00169BE0(__FUNCTION__, 0x3F, 24);
    }
}
