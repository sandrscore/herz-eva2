#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 45: asking a favour. */

static char message[0x100];

const char *D_free_01F7CD10[4] = {"お金の融通", "アイテムの催促", "メッセージを\n伝えて", "○○と仲良くして"};
const char *D_free_01F7CD20[4] = {"食べ物", "なんかプレゼント", "世界の謎アイテム", "戻る"};
const char *D_free_01F7CD30[4] = {"はげまして", message, "気を付けて", "戻る"};
const char *D_free_01F7CD40[5] = {"好きだ", "気になる", "興味がない", "目障りだ", "嫌い"};
const char *D_free_01F7CD58[17] = {
    "", "１０００", "２０００", "１０００", "４０００", "５万", "４万", "３万", "２万",
    "２万", "２万", "３万", "２０００", "７００", "２０００", "２０００", "１００",
};
int D_free_01F7CDA0[17] = {
    0, 1000, 2000, 1000, 4000, 50000, 40000, 30000, 20000,
    20000, 20000, 30000, 2000, 700, 2000, 2000, 100,
};

static char message[0x100] = {0};

const char *func_free_01F0A7E0(int cid)
{
    return D_free_01F7CD58[cid];
}

/* How much each person borrows. */
int func_free_01F0A7F8(int cid)
{
    return D_free_01F7CDA0[cid];
}

/* Can b lend a the money? */
int func_free_01F0A810(int a, int b)
{
    return func_001657F0(b) >= func_free_01F0A7F8(a);
}

/* Item class by menu line. */
int func_free_01F0A858(int sel)
{
    switch (sel) {
    case 0:
        return 1;
    case 1:
        return 8;
    case 2:
        return 6;
    }
    return 0;
}

/* Hands full? */
int func_free_01F0A898(int cid)
{
    int n = func_00165C68(cid);

    if (func_free_01F4D128(cid) == 23)
        n += func_free_01F789E8(cid);
    if (n < 16)
        return 0;
    return 1;
}

void func_free_01F0A8F0(Im *im)
{
    func_001433A8("im0045 can't OK\n");
    func_free_01F042F0(im, 50);
}

int func_free_01F0A928(int a, int b)
{
    int rel = func_00152CB0(a, b);
    int r;

    if (rel >= 1200)
        r = 0;
    else if (rel >= 600)
        r = 1;
    else if (rel >= -599)
        r = 2;
    else if (rel >= -1199)
        r = 3;
    else
        r = 4;
    return r;
}

const char *func_free_01F0A980(int i)
{
    return D_free_01F7CD40[i];
}

int func_free_01F0A998(int others)
{
    int r;

    func_00161070();
    func_00161198(-1, FAVOUR_MONEY, D_free_01F7CD10[FAVOUR_MONEY]);
    func_00161198(-1, FAVOUR_ITEM, D_free_01F7CD10[FAVOUR_ITEM]);
    if (others > 0) {
        func_00161198(-1, FAVOUR_MESSAGE, D_free_01F7CD10[FAVOUR_MESSAGE]);
        func_00161198(-1, FAVOUR_FRIEND, D_free_01F7CD10[FAVOUR_FRIEND]);
    }
    r = func_00161348();
    func_001614C8();
    return r;
}

int func_free_01F0AA28(void)
{
    return func_free_01F0AA68(D_free_01F7CD20);
}

int func_free_01F0AA48(void)
{
    return func_free_01F0AA68(D_free_01F7CD30);
}

int func_free_01F0AA68(const char **text)
{
    int r;

    func_00161070();
    func_00161198(1, 3, text[3]);
    func_00161198(-1, 0, text[0]);
    func_00161198(-1, 1, text[1]);
    func_00161198(-1, 2, text[2]);
    r = func_00161348();
    func_001614C8();
    return r;
}

/* How many know both. */
int func_free_01F0AAE0(int a, int b)
{
    int i, n = 0;

    for (i = 1; i < CP_MAX; i++)
        if (i != a && i != b && func_00168300(a, b, i))
            n++;
    return n;
}

/* The player chooses; returns the message's number. */
int func_free_01F0AB58(Im *im)
{
    int others = func_free_01F02F70(im);
    int r;
    const char *feel;

again:
    im->whom = 0;
    im->detail = 0;
    im->feel = 0;
    im->favour = func_free_01F0A998(others);
    switch (im->favour) {
    case FAVOUR_MONEY:
        if (!func_free_01F0A810(im->act, im->pas))
            func_free_01F0A8F0(im);
        return 0;
    case FAVOUR_ITEM:
        im->detail = func_free_01F0AA28();
        if (im->detail == 3)
            goto again;
        if (!func_00165F58(im->pas, func_free_01F0A858(im->detail)) || func_free_01F0A898(im->act))
            func_free_01F0A8F0(im);
        return im->detail + 1;
    case FAVOUR_MESSAGE:
        r = func_free_01F05540(im->act, im->pas, "誰に");
        if (r == -1)
            goto again;
        im->whom = r;
        im->feel = func_free_01F0A928(im->act, im->whom);
        feel = D_free_01F7CD40[im->feel];
        func_001BE248(message, "%sと%s伝えて", feel, func_001BE7EC(feel) >= 10 ? "\n" : "");
        im->detail = func_free_01F0AA48();
        if (im->detail == 3)
            goto again;
        return im->detail + 4;
    case FAVOUR_FRIEND:
        r = func_free_01F05540(im->act, im->pas, "誰と");
        if (r == -1)
            goto again;
        im->whom = r;
        return 7;
    }
    return 0;
}

/* Does this wish lead to a favour? */
int func_free_01F0AD40(int wish, int others)
{
    switch (wish) {
    case 1:
    case 2:
    case 6:
    case 7:
    case 9:
        return 1;
    case 10:
    case 11:
    case 12:
    case 15:
    case 16:
        return others > 0;
    }
    return 0;
}

/* Someone a has feelings of the given kind for, and b knows. */
int func_free_01F0AD80(int a, int b, int kind, int reverse)
{
    int id[20];
    int n = func_00158B68(a, id, 7, kind);
    int i;

    if (reverse)
        func_00158B18(id, n);
    for (i = 0; i < n; i++) {
        if (a == id[i])
            continue;
        if (b == id[i])
            continue;
        if (func_001682D0(b, id[i]))
            return id[i];
    }
    ASSERT_AT("../im/im0045.c", 0x1AA, 0);
    return 0;
}

/* Choose by the actor's strongest wishes. */
int func_free_01F0AE58(Im *im)
{
    int list[4];
    int act = im->act;
    int pas = im->pas;
    int others = func_free_01F02F70(im);
    int i, rank = 1, wish;

    for (i = 0; i < 3; i++) {
        do {
            wish = func_00152DE0(im->act, rank++);
        } while (!func_free_01F0AD40(wish, others));
        list[i] = wish;
    }
    wish = list[func_0010CC00(3)];
    im->favour = 0;
    im->whom = 0;
    im->detail = 0;
    im->feel = 0;
    switch (wish) {
    case 7:
        im->favour = FAVOUR_MONEY;
        if (!func_free_01F0A810(act, pas))
            func_free_01F0A8F0(im);
        return 0;
    case 1:
    case 2:
        im->favour = FAVOUR_ITEM;
        im->detail = 0;
        if (!func_00165F58(pas, 1))
            func_free_01F0A8F0(im);
        return im->detail + 1;
    case 6:
        im->favour = FAVOUR_ITEM;
        im->detail = 1;
        if (!func_00165F58(pas, 8))
            func_free_01F0A8F0(im);
        return im->detail + 1;
    case 9:
        im->favour = FAVOUR_ITEM;
        im->detail = 2;
        if (!func_00165F58(pas, 6))
            func_free_01F0A8F0(im);
        return im->detail + 1;
    case 16:
        im->favour = FAVOUR_MESSAGE;
        im->detail = 0;
        im->whom = func_free_01F0AD80(act, pas, 2, 0);
        return im->detail + 4;
    case 12:
        im->favour = FAVOUR_MESSAGE;
        im->detail = 1;
        im->whom = func_free_01F0AD80(act, pas, 1, 0);
        im->feel = func_free_01F0A928(act, im->whom);
        return im->detail + 4;
    case 15:
        im->favour = FAVOUR_MESSAGE;
        im->detail = 2;
        im->whom = func_free_01F0AD80(act, pas, 0, 0);
        return im->detail + 4;
    case 10:
    case 11:
        im->favour = FAVOUR_FRIEND;
        im->whom = func_free_01F0AD80(pas, act, 3, 1);
        return 7;
    }
    return 0;
}

void func_free_01F0B0B0(Im *im)
{
    int act = im->act;
    int n;

    if (act == func_00159D20())
        n = func_free_01F0AB58(im);
    else
        n = func_free_01F0AE58(im);
    func_free_01F03910(im, "$0", n + 2);
    if (im->favour == FAVOUR_MESSAGE || im->favour == FAVOUR_FRIEND) {
        if (act == CP_PENPEN)
            func_free_01F03A20(im, "$c", func_001695D8(0, im->whom));
        else
            func_free_01F03A20(im, "$c", func_001695D8(act, im->whom));
    }
    if (im->favour == FAVOUR_MESSAGE || im->detail == 1)
        func_free_01F03A20(im, "$o", func_free_01F0A980(im->feel));
}
