#include "common.h"
#include "im.h"
#include "im_trace.h"

typedef struct RoomInfo {
    char pad0[0x26];
    unsigned char x26;
    char pad27[0x39];
} RoomInfo;

/* Whether a follow-up event is possible now (1: no). */

int func_free_01F03BE0(int a, int b)
{
    return func_00152C40(a, b) < 300;
}

int D_free_01F7AA70[12] = {1, 2, 3, 4, 19, 21, 22, 47, 51, 53, 96, 111};

int func_free_01F03C00(int cid)
{
    int i;

    if (func_0015C928() == 6)
        return 1;
    if (func_free_01F4D168(25, 0) > 0)
        return 1;
    if (!func_free_01F0A0B8())
        return 1;
    for (i = 0; i < 12; i++)
        if (func_free_01F58F50(((RoomInfo *)func_free_01F6D868(D_free_01F7AA70[i]))->x26) && !func_free_01F48958(D_free_01F7AA70[i]))
            return 1;
    if (func_001582A8(cid, 3) >= 20)
        return 0;
    if (func_001582A8(cid, 4) >= 20)
        return 0;
    if (func_001582A8(cid, 5) >= 20)
        return 0;
    if (func_001582A8(cid, 6) >= 20)
        return 0;
    return 1;
}

int func_free_01F03D08(int a, int b)
{
    int m[2];

    if (func_0015C928() == 6)
        return 1;
    m[0] = func_001672B0(a);
    m[1] = func_001672B0(b);
    if (m[0] >= 72)
        return 1;
    if (m[1] < m[0]) {
        if (m[0] > m[1] + 15)
            goto yes;
        return 0;
    }
    if (m[1] <= m[0] + 15)
        return 0;
yes:
    return 1;
}

int func_free_01F03DA8(int a, int b)
{
    return func_00152C40(a, b) < 500;
}

int func_free_01F03DC8(int a, int b)
{
    return func_00152C40(a, b) < 500;
}

int func_free_01F03DE8(int a, int b)
{
    return func_00152C40(a, b) < 500;
}

int func_free_01F03E08(int a, int b)
{
    int n;

    if (!func_00165F58(a, 6))
        return 1;
    if (b == func_00159D20()) {
        n = func_00165C68(b);
        if (func_free_01F4D128(b) == 23)
            n += func_free_01F789E8(b);
        if (n >= 16)
            return 1;
    }
    return 0;
}

int func_free_01F03E90(int a, int b)
{
    return func_00152C40(a, b) < 500;
}

int func_free_01F03EB0(int cid)
{
    int n = func_001801A0(cid);

    if (n >= 24 && n <= 32)
        return 0;
    return 1;
}

int func_free_01F03ED8(int cid)
{
    int n = func_001801A0(cid);

    if (n >= 16 && n <= 23)
        return 0;
    return 1;
}

int func_free_01F03F00(int cid)
{
    int n = func_001801A0(cid);

    if (n >= 8 && n <= 15)
        return 0;
    return 1;
}

int func_free_01F03F28(int cid)
{
    int n = func_001801A0(cid);

    if (n >= 1 && n <= 7)
        return 0;
    return 1;
}

int func_free_01F03F50(int cid)
{
    return func_00168090(cid) != 0;
}

/* Is follow-up n impossible for the one who would start it? */
int func_free_01F03F70(Im *im, int n)
{
    int a, b, r;

    if (func_00169000(im->number, 2)) {
        a = im->act;
        b = im->pas;
    } else {
        a = im->pas;
        b = im->act;
    }
    if (func_001695A0(a, n))
        return 1;
    switch (n) {
    case 18:
        r = func_free_01F03BE0(a, b);
        break;
    case 35:
        r = func_free_01F03C00(a);
        break;
    case 44:
        r = func_free_01F03D08(a, b);
        break;
    case 75:
        r = func_free_01F03DA8(a, b);
        break;
    case 91:
        r = func_free_01F03DC8(a, b);
        break;
    case 93:
        r = func_free_01F03DE8(a, b);
        break;
    case 96:
        r = func_free_01F03E08(a, b);
        break;
    case 101:
        r = func_free_01F03E90(a, b);
        break;
    case 248:
        r = func_free_01F03EB0(b);
        break;
    case 249:
        r = func_free_01F03ED8(b);
        break;
    case 250:
        r = func_free_01F03F00(b);
        break;
    case 251:
        r = func_free_01F03F28(b);
        break;
    case 370:
        r = func_free_01F03F50(b);
        break;
    default:
        r = 0;
        break;
    }
    if (r == 1)
        func_001433A8("☆ 条件不充分： ( 親 IM-%04d 子 IM-%04d )\n", im->number, n);
    return r;
}

void func_free_01F041D0(Im *im)
{
    ImInfo *info = func_00168FB8(im->number);
    int i;

    for (i = 0; i < 4; i++)
        im->next[i] = info->next[i].number;
}

/* Collect the follow-ups that are possible; returns how many. */
int func_free_01F04228(Im *im, ImNext *out)
{
    ImInfo *info;
    int i, n = 0;

    func_001BD148(out, 0, sizeof(ImNext) * 4);
    info = func_00168FB8(im->number);
    for (i = 0; i < 4; i++)
        if (!func_free_01F03F70(im, im->next[i]) && im->next[i])
            out[n++] = info->next[i];
    return n;
}

void func_free_01F042F0(Im *im, int number)
{
    int i;

    for (i = 0; i < 4; i++)
        if (im->next[i] == number)
            im->next[i] = 0;
}

void func_free_01F04328(Im *im)
{
    int i;

    for (i = 0; i < 4; i++)
        im->next[i] = 0;
}
