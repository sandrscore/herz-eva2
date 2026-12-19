#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The opening line of a conversation with the player, and the report of what it changed. */

#define CENTER 0x4000

typedef struct CallWho {
    int cid;                        /* +0x00 */
    int at[2];                      /* +0x04 before and after */
    int friendly[2];                /* +0x0C towards the other */
    int love[2];                    /* +0x14 */
    int dear[2];                    /* +0x1C */
} CallWho;

typedef struct Rel {
    int friendly, love, dear;
} Rel;

typedef struct CallState {
    CallWho who[2];
    int on;                         /* +0x48 */
} CallState;

extern CallState D_free_01FB6060;

const char *D_free_01F7C8F8[3][12] = {
    {"きずなを感じる", "かけがえのない人", "目標とする人物", "気が置けない相手", "会話を交わす仲", "無関心",
     "無関心", "できれば避けたい", "ストレスの原因", "軽蔑している", "憎しみを感じる", "憎悪の対象"},
    {"運命の相手", "愛している", "好き", "たまにトキメク", "少しは興味あり", "無関心",
     "無関心", "ちょっと苦手", "嫌いなタイプ", "不快な存在", "近寄りたくない", "キモチワルイ"},
    {"生きがい", "不可欠な存在", "いつも気になる", "ほっておけない", "少し気になる", "無関心",
     "無関心", "どうでもいい", "滅入る相手", "目障り", "邪魔な存在", "存在を否定する"},
};
/* Arrow icons by how much a value changed. */
const char *D_free_01F7C988[7] = {"%5i", "%6i", "%7i", "%8i", "%9i", "%10i", "%11i"};

void func_free_01F059A0(Im *im)
{
    const char *name[2];
    char *buf;

    name[0] = func_001697A8(im->act);
    name[1] = func_001697A8(im->pas);
    buf = func_0016DA78();
    switch (im->number) {
    case 848:
    case 21:
        if (!func_free_01F31600(im->act))
            func_free_01F4EE20(im->act, im->pas, 0);
        func_001BE248(buf, "%sの様子を%sが見ている。", name[1], name[0]);
        break;
    case 125:
        func_001BE248(buf, "%sが抱きついてきた。", name[0]);
        break;
    case 559:
        func_001BE248(buf, "寝ている%sの横に\n%sが佇んでいる。", name[1], name[0]);
        break;
    case 903:
        func_001BE248(buf, "%sが側に近づいてきた。", name[0]);
        break;
    case 576:
    case 605:
        func_001BE248(buf, "誰か訪ねてきた、来客のようだ。");
        break;
    default:
        if (!func_free_01F31600(im->act))
            func_free_01F4EE20(im->act, im->pas, 0);
        func_001BE248(buf, "%sが話し掛けてきた。", name[0]);
        break;
    }
    func_0014FC38(buf);
    func_0016DA90(buf);
}

int func_free_01F05B50(int d)
{
    if (d >= 160)
        return 0;
    if (d >= 80)
        return 1;
    if (d >= 20)
        return 2;
    if (d >= -20)
        return 3;
    if (d >= -80)
        return 4;
    if (d >= -160)
        return 5;
    return 6;
}

int func_free_01F05BA8(int v)
{
    if (v >= 950)
        return 0;
    if (v >= 700)
        return 1;
    if (v >= 450)
        return 2;
    if (v >= 250)
        return 3;
    if (v >= 100)
        return 4;
    if (v >= 0)
        return 5;
    if (v >= -100)
        return 6;
    if (v >= -250)
        return 7;
    if (v >= -450)
        return 8;
    if (v >= -700)
        return 9;
    if (v >= -950)
        return 10;
    return 11;
}

/* names[i], padded to the longer of the two. */
void func_free_01F05C38(char *buf, const char **name, int i)
{
    int a = func_001BE7EC(name[0]);
    int b = func_001BE7EC(name[1]);

    switch (a > b ? a / 2 : b / 2) {
    case 2:
        func_001507C8(buf, "%4s", name[i]);
        break;
    case 3:
        func_001507C8(buf, "%6s", name[i]);
        break;
    default:
        func_001507C8(buf, "%8s", name[i]);
        break;
    }
}

#ifdef NON_MATCHING /* which of the three values stay in registers */
void func_free_01F05D48(char *buf, int a, int b)
{
    Rel v, grade, per;

    func_00152E68(a);
    v.friendly = func_00152C08(a, b);
    v.love = func_00152C40(a, b);
    v.dear = func_00152C78(a, b);
    grade.friendly = func_free_01F05BA8(v.friendly);
    grade.love = func_free_01F05BA8(v.love);
    grade.dear = func_free_01F05BA8(v.dear);
    per.friendly = func_0014FBD0(v.friendly / 10, -100, 100);
    per.love = func_0014FBD0(v.love / 10, -100, 100);
    per.dear = func_0014FBD0(v.dear / 10, -100, 100);
    func_001507C8(buf, "友情%-4D％　%s\n愛情%-4D％　%s\n親愛%-4D％　%s\n", per.friendly, D_free_01F7C8F8[0][grade.friendly],
                  per.love, D_free_01F7C8F8[1][grade.love], per.dear, D_free_01F7C8F8[2][grade.dear]);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im_call", func_free_01F05D48);
#endif

#ifdef NON_MATCHING /* register assignment */
/* Show what the conversation changed. */
void func_free_01F05EC0(void)
{
    const char *name[2];
    char padded[0x10];
    int cid[2];
    char *buf;
    int win, i, n, d, v;

    buf = func_0016DA78();
    cid[0] = D_free_01FB6060.who[0].cid;
    cid[1] = D_free_01FB6060.who[1].cid;
    name[0] = func_001697A8(cid[0]);
    name[1] = func_001697A8(cid[1]);
    win = func_0014C5D0(CENTER, CENTER, 17, 2, -1);
    for (i = 0; i < 2; i++) {
        func_free_01F05C38(padded, name, i);
        d = D_free_01FB6060.who[i].at[1] - D_free_01FB6060.who[i].at[0];
        if (d == 0) {
            func_001507C8(buf, "%sのΑΤには変化が無かった。\n", padded);
            func_0014C670(win, buf);
        } else {
            if (d < 0)
                func_001507C8(buf, "%sのΑΤは%%%dp%+D%%%dp下がった。\n", padded, 4, d, 1);
            else
                func_001507C8(buf, "%sのΑΤは%%%dp%+D%%%dp上がった。\n", padded, 2, d, 1);
            func_0014C670(win, buf);
        }
    }
    func_0014C7A0(win);
    func_0014C610(win);
    n = 0;
    for (i = 0; i < 2; i++) {
        int a = D_free_01FB6060.who[i].at[0];
        int b = D_free_01FB6060.who[i].at[1];

        if (a >= 30 && b < 30)
            n += func_001BE248(&buf[n], "%sの気分は、深く沈み込んだ。\n", name[i]);
        if (a < 70 && b >= 70)
            n += func_001BE248(&buf[n], "%sの気分は、自信に満ちてきた。\n", name[i]);
    }
    if (n > 0) {
        win = func_0014C5D0(CENTER, CENTER, 18, 2, -1);
        func_0014C670(win, buf);
        func_0014C7A0(win);
        func_0014C610(win);
    }
    win = func_0014C5D0(CENTER, CENTER, 18, 4, -1);
    func_001507C8(buf, "%sの、%sに対する人物評価\n", func_001697A8(cid[1]), func_001697A8(cid[0]));
    func_0014C6B0(win, buf);
    v = D_free_01FB6060.who[1].friendly[1];
    d = func_0014FBD0(v / 10, -100, 100);
    func_001507C8(buf, "　友情%-4D％%s　%s\n", d, D_free_01F7C988[func_free_01F05B50(v - D_free_01FB6060.who[1].friendly[0])],
                  D_free_01F7C8F8[0][func_free_01F05BA8(v)]);
    func_0014C6B0(win, buf);
    v = D_free_01FB6060.who[1].love[1];
    d = func_0014FBD0(v / 10, -100, 100);
    func_001507C8(buf, "　愛情%-4D％%s　%s\n", d, D_free_01F7C988[func_free_01F05B50(v - D_free_01FB6060.who[1].love[0])],
                  D_free_01F7C8F8[1][func_free_01F05BA8(v)]);
    func_0014C6B0(win, buf);
    v = D_free_01FB6060.who[1].dear[1];
    d = func_0014FBD0(v / 10, -100, 100);
    func_001507C8(buf, "　親愛%-4D％%s　%s\n", d, D_free_01F7C988[func_free_01F05B50(v - D_free_01FB6060.who[1].dear[0])],
                  D_free_01F7C8F8[2][func_free_01F05BA8(v)]);
    func_0014C6B0(win, buf);
    func_0014C7A0(win);
    func_0014C610(win);
    func_0016DA90(buf);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im_call", func_free_01F05EC0);
#endif

/* Record the values before (0) or after (1). */
void func_free_01F06318(int i)
{
    int a = D_free_01FB6060.who[0].cid;
    int b = D_free_01FB6060.who[1].cid;

    func_00152E68(a);
    func_00152E68(b);
    D_free_01FB6060.who[0].at[i] = func_00152BC8(a);
    D_free_01FB6060.who[1].at[i] = func_00152BC8(b);
    D_free_01FB6060.who[0].friendly[i] = func_00152C08(a, b);
    D_free_01FB6060.who[1].friendly[i] = func_00152C08(b, a);
    D_free_01FB6060.who[0].love[i] = func_00152C40(a, b);
    D_free_01FB6060.who[1].love[i] = func_00152C40(b, a);
    D_free_01FB6060.who[0].dear[i] = func_00152C78(a, b);
    D_free_01FB6060.who[1].dear[i] = func_00152C78(b, a);
}

void func_free_01F06440(Im *im)
{
    if (im->kind) {
        func_001BD148(&D_free_01FB6060, 0, sizeof(D_free_01FB6060));
        if (im->act == func_00159D20()) {
            D_free_01FB6060.who[0].cid = im->act;
            D_free_01FB6060.who[1].cid = im->pas;
        } else {
            D_free_01FB6060.who[0].cid = im->pas;
            D_free_01FB6060.who[1].cid = im->act;
        }
        if (D_free_01FB6060.who[1].cid) {
            func_free_01F06318(0);
            D_free_01FB6060.on = 1;
        }
        if (im->pas == func_00159D20())
            func_free_01F059A0(im);
    }
}

#ifdef NON_MATCHING /* one branch is bnel in the original while func_free_01F05EC0 is assembly */
void func_free_01F06518(Im *im)
{
    if (im->kind) {
        if (im->trd == 0 && D_free_01FB6060.on) {
            func_free_01F06318(1);
            func_free_01F05EC0();
        }
        func_001BD148(&D_free_01FB6060, 0, sizeof(D_free_01FB6060));
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im_call", func_free_01F06518);
#endif

/* No report this time. */
void func_free_01F06598(Im *im)
{
    if (im->kind)
        D_free_01FB6060.on = 0;
}
