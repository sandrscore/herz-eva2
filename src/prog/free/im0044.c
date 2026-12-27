#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 44: talking about one of the mysteries. */

#define NAZO_MAX 25

/* What each person calls Asuka, Yui, Gendo and Gendo's plan. */
const char *D_free_01F7CBF0[17] = {
    "", "アスカ", "私", "セカンド", "アスカ", "セカンド", "アスカ", "アスカ", "アスカ", "アスカ",
    "アスカ", "アスカ", "アスカ", "アスカ", "アスカ", "セカンド", "グエッ",
};
const char *D_free_01F7CC38[17] = {
    "", "母さん", "シンジのママ", "碇君のお母さん", "シンジ君のお母さん", "ユイ", "ユイ君",
    "シンジ君のお母さん", "シンジ君のお母さん", "シンジ君のお母さん", "シンジ君のお母さん",
    "シンジ君のお母さん", "碇君のお母さん", "シンジのおかん", "シンジのお母さん", "シンジ君のお母さん", "グエッ",
};
const char *D_free_01F7CC80[17] = {
    "", "父さん", "碇司令", "碇司令", "碇司令", "私", "碇", "碇司令", "碇司令", "碇司令",
    "碇司令", "碇司令", "碇君のお父さん", "シンジのおとん", "碇司令", "碇司令", "グエッ",
};
const char *D_free_01F7CCC8[17] = {
    "", "父さんの目的", "碇司令のたくらみ", "碇司令の目的", "碇司令の目的", "私の目的", "碇の目的",
    "碇司令の目的", "碇司令の目的", "碇司令の目的", "碇司令の目的", "碇司令の目的",
    "碇君のお父さんの目的", "シンジのおとんの目的", "碇司令の目的", "碇司令の目的", "グエッ",
};

const char *func_free_01F0A238(int cid, int nazo)
{
    if (cid == CP_PENPEN)
        return "グエッ";
    if (nazo == 3)
        return D_free_01F7CBF0[cid];
    if (nazo == 4)
        return D_free_01F7CC38[cid];
    if (nazo == 5)
        return D_free_01F7CC80[cid];
    if (nazo == 8)
        return D_free_01F7CCC8[cid];
    return func_00169A08(nazo);
}

/* Asuka and Gendo do not discuss the mysteries about themselves. */
int func_free_01F0A300(int a, int b, int nazo)
{
    if (a == CP_ASUKA || b == CP_ASUKA) {
        if (nazo == 3)
            return 0;
    }
    if (a == CP_GENDO || b == CP_GENDO) {
        if (nazo == 5)
            return 0;
        if (nazo == 8)
            return 0;
    }
    return 1;
}

/* Choose up to four mysteries, first those b knows more about; returns how many. */
int func_free_01F0A350(int a, int b, int *list)
{
    int i, lv, max;

    func_001683C8(-1);
    for (i = 1; i < NAZO_MAX; i++)
        if (func_free_01F0A300(a, b, i)) {
            lv = func_00167140(a, i);
            if (lv < func_00167140(b, i))
                func_00168410(i, func_00169A50(i, lv + 1));
        }
    for (i = 0; i < 4; i++)
        list[i] = func_001684A8(1);
    func_001683C8(-1);
    for (i = 1; i < NAZO_MAX; i++) {
        if (i == list[0] || i == list[1] || i == list[2] || i == list[3])
            continue;
        if (!func_free_01F0A300(a, b, i))
            continue;
        lv = func_00167140(a, i);
        if (lv < 3)
            func_00168410(i, (3 - lv) * func_00169A50(i, lv + 1) + 1);
    }
    for (i = 0; i < 4; i++)
        if (list[i] == -1)
            list[i] = func_001684A8(1);
    max = 0;
    for (i = 0; i < 4; i++)
        if (list[i] != -1)
            max++;
    ASSERT_AT("../im/im0044.c", 0xE6, max>0);
    return max;
}

int func_free_01F0A568(Im *im, int *list)
{
    return func_free_01F0A350(im->act, im->pas, list);
}

#ifdef EVA2_DESKTOP
extern int desktop_word_wrap;
#endif

int func_free_01F0A588(Im *im)
{
    int list[4];
    char top[0x40];
    int n, i, j, r;

    n = func_free_01F0A568(im, list);
    func_00161070();
    for (i = 0; i < n; i++) {
        const char *name = func_00169A08(list[i]);
        int width = func_00169A20(list[i]);

#ifdef EVA2_DESKTOP
        if (desktop_word_wrap)          /* the widths are for the Japanese names */
            width = 0;
#endif
        if (width > 0) {
            int len = width * 2;

            for (j = 0; j < len; j++)
                top[j] = name[j];
            top[j] = 0;
            func_001612D8(i, "%s\n%s", top, name + len);
        } else {
            func_00161178(i, name);
        }
    }
    r = func_00161348();
    func_001614C8();
    return list[r];
}

int func_free_01F0A6A0(Im *im)
{
    int list[4];

    return list[func_0010CC00(func_free_01F0A568(im, list))];
}

void func_free_01F0A6D0(Im *im)
{
    int alv = func_00167140(im->act, im->nazo);
    int plv = func_00167140(im->pas, im->nazo);

    func_001433A8("nazo:(%2d) alv:(%d) plv:(%d)\n", im->nazo, alv, plv);
    if (alv >= plv)
        func_free_01F042F0(im, 65);
}

void func_free_01F0A760(Im *im)
{
    int nazo;

    if (im->act == func_00159D20())
        nazo = func_free_01F0A588(im);
    else
        nazo = func_free_01F0A6A0(im);
    im->nazo = nazo;
    func_free_01F03A20(im, "$o", func_free_01F0A238(im->act, nazo));
    func_free_01F0A6D0(im);
}
