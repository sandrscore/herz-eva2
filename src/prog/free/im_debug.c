#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The debug menu of the event scripts. */

#define CENTER 0x4000
#define ALL_CHARA 0x1FFFE

struct DebugItem {
    const char *name;
    void (*func)(Im *im);
};

static int sel = 0;                         /* last choice, kept while the menu is the same */
static DebugItem *last = NULL;

void func_free_01F06848(DebugItem *item, int n, int *cols, int *rows)
{
    int i, len, w = 0;

    *rows = n < 9 ? n : 8;
    for (i = 0; i < n; i++) {
        len = func_001BE7EC(item[i].name);
        w = w < len ? len : w;
    }
    *cols = (w + 1) / 2;
}

/* Run the function chosen from a menu; returns the choice or -1. */
int func_free_01F068D8(Im *im, DebugItem *item, int n)
{
    int cols, rows;
    int win, sno, i, r;

    if (last != item) {
        last = item;
        sel = 0;
    }
    func_free_01F06848(item, n, &cols, &rows);
    win = func_0014C5D0(CENTER, 0x50, 10, 1, -1);
    sno = func_0014DAB0(CENTER, 0x8C, cols, rows, -1);
    for (i = 0; i < n; i++)
        func_0014DCB0(sno, item[i].name);
    func_0014C670(win, "ＩＭデバッグ機能");
    func_0014CC18(win, 2);
    func_0014E6B0(sno, 2);
    r = sel = func_0014DDF8(sno, sel);
    func_0014DC50(sno);
    func_0014C610(win);
    if (r >= 0)
        item[r].func(im);
    return r;
}

void func_free_01F06A38(int cid)
{
    int i;

    if (func_00166B80(cid) != 1)
        func_00166BA0(cid, 1);
    for (i = 1; i < 6; i++)
        func_00180330(cid, i, 100);
}

void func_free_01F06AA0(int cid)
{
    char buf[0x80];
    float pos[4];

    func_001BD148(pos, 0, sizeof(pos));
    if (cid == func_00159D20())
        return;
    if (func_00166B80(cid) == 4)
        return;
    func_00166BA0(cid, 4);
    func_00166BE8(cid, 2);
    func_001BE248(buf, "%sは死んだ。", func_001697A8(cid));
    func_free_01F313B0(cid);
    func_free_01F4C130(cid, 0x1F, pos, 0);
    func_00161CF8(0, buf);
}

void func_free_01F06B60(int cid)
{
    char buf[0x80];
    float pos[4];
    int room = func_free_01F4D128(func_00159D20());

    if (cid == func_00159D20())
        return;
    if (func_00166B80(cid) != 1)
        return;
    if (!func_free_01F42CC0(room, cid))
        return;
    if (func_free_01F31240(cid) != 1)
        return;
    func_free_01F4D1E8(func_00159D20(), pos);
    func_free_01F4C4C8(cid, room, pos, 0);
    func_001BE248(buf, "%sを召喚した。", func_001697A8(cid));
    func_00161CF8(0, buf);
}

int func_free_01F06C40(int cid)
{
    struct {
        const char *name;
        int id;
    } tbl[7] = {
        {"はげまして", 1}, {"好きだと伝えて", 2}, {"気になると伝えて", 3}, {"興味がないと伝えて", 4},
        {"目障りだと伝えて", 5}, {"嫌いと伝えて", 6}, {"気をつけて", 7},
    };
    int win, sno, i, r;

    win = func_0014C5D0(CENTER, 0x50, 8, 2, -1);
    sno = func_0014DAB0(CENTER, 0x78, 10, 7, -1);
    for (i = 0; i < 7; i++)
        func_0014DCE0(sno, tbl[i].id, tbl[i].name);
    func_0014C670(win, "どんな");
    func_0014CC18(win, 2);
    func_0014E6B0(sno, 0);
    r = func_0014DDF8(sno, 0);
    func_0014DC50(sno);
    func_0014C610(win);
    return r;
}

#ifdef NON_MATCHING /* register assignment */
void func_free_01F06DA8(Im *im)
{
    int cid = im->act;
    int to, from, what;

    while ((to = func_free_01F05540(cid, 0, "誰に")) == -1)
        ;
    while ((from = func_free_01F05540(cid, to, "誰からの")) == -1)
        ;
    while ((what = func_free_01F06C40(cid)) == -1)
        ;
    func_00167350(cid, to, from, what);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im_debug", func_free_01F06DA8);
#endif

const char *D_free_01F7C9B0[3] = {"挨拶と再開のクリア", "挨拶のみ設定", "挨拶と再開の設定"};

void func_free_01F06E48(Im *im)
{
    int win, sno, i, j, r;

    win = func_0014C5D0(CENTER, 0x50, 8, 1, -1);
    sno = func_0014DAB0(CENTER, 0xA0, 10, 3, -1);
    for (i = 0; i < 3; i++)
        func_0014DCB0(sno, D_free_01F7C9B0[i]);
    func_0014C670(win, "挨拶と再開");
    func_0014CC18(win, 2);
    func_0014E6B0(sno, 2);
    r = func_0014DDF8(sno, 0);
    func_0014DC50(sno);
    func_0014C610(win);
    for (i = 1; i < CP_MAX; i++) {
        if (r == 0) {
            func_001675F8(i);
            func_00167710(i);
        }
        for (j = 1; j < CP_MAX; j++) {
            if (r > 0)
                func_00167588(i, j);
            if (r > 1)
                func_001676A0(i, j);
        }
    }
}

const char *D_free_01F7C9C0[4] = {"通常", "破壊", "中破壊", "大破壊"};

void func_free_01F06F98(Im *im)
{
    int win, sno, i, r, per;

    win = func_0014C5D0(CENTER, 0x50, 8, 1, -1);
    sno = func_0014DAB0(CENTER, 0xA0, 10, 4, -1);
    for (i = 0; i < 4; i++)
        func_0014DCB0(sno, D_free_01F7C9C0[i]);
    func_0014C670(win, "破壊度");
    func_0014CC18(win, 2);
    func_0014E6B0(sno, 2);
    r = func_0014DDF8(sno, func_0015C830() - 1);
    func_0014DC50(sno);
    func_0014C610(win);
    if (r < 0)
        return;
    switch (r) {
    case 1:
        per = 25;
        break;
    case 2:
        per = 50;
        break;
    case 3:
        per = 75;
        break;
    case 0:
    default:
        per = 0;
        break;
    }
    func_0015D568(per);
}

void func_free_01F070D8(Im *im)
{
    func_00161CF8(0, "レイが交換された");
    func_00164C18(0xA2E, 1);
    func_00166CE8(CP_REI, func_0014F9D8(CENTER, CENTER, func_00166CC8(CP_REI), 0, 99, 3, NULL, NULL));
}

const char *D_free_01F7C9D0[4] = {"家事技能", "事務技能", "情報技能", "戦闘技能"};

void func_free_01F07140(Im *im)
{
    int sel = 0;
    int skill = 0;
    int cid = im->act;
    int win, sno, i, v;

    while (1) {
        win = func_0014C5D0(CENTER, 0x50, 8, 1, -1);
        sno = func_0014DAB0(CENTER, 0xA0, 10, 4, -1);
        for (i = 0; i < 4; i++)
            func_0014DCB0(sno, D_free_01F7C9D0[i]);
        func_0014C670(win, "技能選択");
        func_0014CC18(win, 2);
        func_0014E6B0(sno, 2);
        sel = func_0014DDF8(sno, sel);
        func_0014DC50(sno);
        func_0014C610(win);
        if (sel < 0)
            return;
        switch (sel) {
        case 0:
            skill = 1;
            break;
        case 1:
            skill = 2;
            break;
        case 2:
            skill = 3;
            break;
        case 3:
            skill = 4;
            break;
        }
        v = func_0014F9D8(CENTER, CENTER, func_00165A38(cid, skill), 0, 99, 3, NULL, NULL);
        if (v >= 0)
            func_00165A88(cid, skill, v);
    }
}

struct {
    int id;
    const char *name;
} D_free_01F7C9E0[17] = {
    {0xA0D, "学校出現"},
    {0xA0E, "ネルフ出現"},
    {0xA0F, "レイのマンション"},
    {0xA08, "使徒全滅"},
    {0xA13, "シンジ小遣い初回"},
    {0xA14, "アスカ小遣い初回"},
    {0xA15, "シンジ小遣い"},
    {0xA16, "アスカ小遣い"},
    {0xA17, "イロウル戦中"},
    {0xA2A, "アナ：ダミープラグ"},
    {0xA2B, "アナ：稼動時間の延長"},
    {0xA2D, "アナ：ＡＴＦ変形"},
    {0xA2C, "アナ：ＡＴＦ増幅"},
    {0xA05, "開発：ダミープラグ"},
    {0xA21, "開発：稼動時間の延長"},
    {0xA1F, "開発：ＡＴＦ変形"},
    {0xA20, "開発：ＡＴＦ増幅"},
};

void func_free_01F07308(Im *im)
{
    char buf[0x30];
    int sno, i, sel = 0;

    sno = func_0014DAB0(CENTER, CENTER, 12, 7, -1);
    while (1) {
        func_0014E3C0(sno);
        for (i = 0; i < 17; i++) {
            func_001BE248(buf, "%-20s　%s", D_free_01F7C9E0[i].name, func_00164CA0(D_free_01F7C9E0[i].id) ? "○" : "×");
            func_0014DCB0(sno, buf);
        }
        sel = func_0014DDF8(sno, sel);
        if (sel < 0)
            break;
        func_00164C18(D_free_01F7C9E0[sel].id, func_00164CA0(D_free_01F7C9E0[sel].id) == 0);
    }
    func_0014DC50(sno);
}

void func_free_01F07428(Im *im)
{
    func_00164C18(0xA0D, 1);
    func_00164C18(0xA0F, 1);
    func_001655F0(0x5B);
    func_001655F0(0x1E);
    func_001655F0(5);
    func_001655F0(0x29);
    func_001655F0(0x5C);
    func_free_01F06A38(CP_REI);
    func_free_01F06A38(CP_KAWORU);
    func_free_01F06A38(CP_ASUKA);
    func_free_01F06A38(CP_HIKARI);
    func_free_01F06A38(CP_TOJI);
    func_free_01F06A38(CP_KENSUKE);
    func_00167F00(4);
    func_00161CF8(0, "学校全開");
}

void func_free_01F074C0(Im *im)
{
    func_00164C18(0xA0D, 1);
    func_001655F0(0x5B);
    func_001655F0(0x1E);
    func_free_01F06A38(CP_HIKARI);
    func_free_01F06A38(CP_TOJI);
    func_free_01F06A38(CP_KENSUKE);
    func_00161CF8(0, "学校登場");
}

void func_free_01F07518(Im *im)
{
    func_001655F0(5);
    func_free_01F06A38(CP_ASUKA);
    func_0015D218(3);
    func_00161CF8(0, "アスカ来日");
}

void func_free_01F07550(Im *im)
{
    func_001655F0(0x29);
    func_free_01F06A38(CP_KAWORU);
    func_00161CF8(0, "カヲル登場");
}

void func_free_01F07580(Im *im)
{
    func_001655F0(0x29);
    func_001655F0(8);
    func_001655F0(9);
    func_free_01F06A38(CP_KAWORU);
    func_00164C18(0xA0A, 1);
    func_0015D218(5);
    func_00161CF8(0, "カヲルがパイロットになりました");
}

void func_free_01F075D8(Im *im)
{
    func_001655F0(7);
    func_001655F0(8);
    func_free_01F06A38(CP_TOJI);
    func_00164C18(0xA09, 1);
    func_0015D218(4);
    func_00161CF8(0, "トウジがパイロットになりました");
}

void func_free_01F07628(Im *im)
{
    func_001655F0(0x5C);
    func_00164C18(0xA0F, 1);
    func_free_01F06A38(CP_REI);
    func_0015D218(1);
    func_00161CF8(0, "レイ登場");
}

void func_free_01F07670(Im *im)
{
    int i, j;

    func_00161CF8(0, "初回挨拶済みにしました");
    for (i = 1; i < CP_MAX; i++)
        for (j = 1; j < CP_MAX; j++) {
            func_001677E8(i, j, 1);
            func_001677E8(j, i, 1);
        }
}

void func_free_01F076F0(Im *im)
{
    func_00161CF8(0, "怒り＋２０個");
    func_001581C0(im->act, 4, 20);
}

#define HUNGRY(cid) \
    if (im->act != (cid)) { \
        func_001BE248(buf, "%sは腹へった。", func_001697A8(cid)); \
        func_00161CF8(0, buf); \
        func_00159898(cid, 0); \
    }

void func_free_01F07730(Im *im)
{
    char buf[0x50];

    func_free_01F07670(im);
    HUNGRY(CP_SHINJI);
    HUNGRY(CP_MISATO);
    HUNGRY(CP_GENDO);
    HUNGRY(CP_FUYUTSUKI);
    HUNGRY(CP_RITSUKO);
    HUNGRY(CP_MAYA);
    HUNGRY(CP_HYUGA);
    HUNGRY(CP_AOBA);
}

void func_free_01F07978(Im *im)
{
    int cid = im->act;

    func_00161CF8(0, "ネルフスタッフを消します");
    func_001579A8(cid, -1, 0, 1 << cid, ALL_CHARA, 0, 0x3A, 50000);
    func_free_01F06AA0(CP_MISATO);
    func_free_01F06AA0(CP_GENDO);
    func_free_01F06AA0(CP_FUYUTSUKI);
    func_free_01F06AA0(CP_RITSUKO);
    func_free_01F06AA0(CP_MAYA);
    func_free_01F06AA0(CP_HYUGA);
    func_free_01F06AA0(CP_AOBA);
}

void func_free_01F07A08(Im *im)
{
    int cid = im->act;

    func_00161CF8(0, "家出したくなります。");
    func_001579A8(cid, -1, 0, 1 << cid, ALL_CHARA, 0, 0x3B, 50000);
}

void func_free_01F07A60(Im *im)
{
    int cid = im->act;

    func_00161CF8(0, "パイロット辞めたくなります。");
    func_001581C0(im->act, 4, 20);
    func_001579A8(cid, -1, 0, 1 << cid, ALL_CHARA, 0, 0x3B, 50000);
}

void func_free_01F07AD8(Im *im)
{
    int i;

    func_00161CF8(0, "皆トイレに行きたくなります。");
    for (i = 1; i < CP_MAX; i++) {
        if (i != func_00159D20())
            func_00159A00(i, 0);
        func_free_01F06B60(i);
    }
}

void func_free_01F07B38(Im *im)
{
    func_free_01F08348(im, 0x26);
}

void func_free_01F07B50(Im *im)
{
    func_00161CF8(0, "ＡＭ８：００にしました");
    func_0015AAB8(func_0015ABD0() - func_0015AF80() + 8 * 60);
}

void func_free_01F07B98(Im *im)
{
    int cid = im->act;

    if (func_00167928(cid) < 10) {
        func_00167998(cid, func_0010CC00(4) + 1);
        func_00161CF8(0, "意見書を受け取りました");
    }
}

void func_free_01F07C00(Im *im)
{
    DebugItem item[] = {
        {"初回挨拶", func_free_01F07670},
        {"伝言", func_free_01F06DA8},
        {"挨拶と再開", func_free_01F06E48},
        {"心の迷宮３５", func_free_01F076F0},
        {"学校準備２２３", func_free_01F07B50},
        {"携帯電話２３８", func_free_01F07B38},
        {"ネルフ食堂３４１−３４５", func_free_01F07730},
        {"パイロット辞め家出３５８−３６４", func_free_01F07A60},
        {"家出５９８", func_free_01F07A08},
        {"発令所椅子関係", func_free_01F07978},
        {"トイレ症候群", func_free_01F07AD8},
        {"意見書", func_free_01F07B98},
    };

    while (func_free_01F068D8(im, item, 12) != -1)
        ;
}

const char *D_free_01F7CA68[6] = {"ＡＴアップ", "ＡＴダウン", "ＡＴ大アップ", "ＡＴ大ダウン", "ＡＴ除数変更", NULL};

void func_free_01F07CF8(Im *im)
{
    int cid = im->act;
    int sel = 0;
    int at, div, win, age, tag, v;

    at = func_00152BC8(cid);
    div = func_00153A88(cid);
    win = func_0014C5D0(CENTER, 0x50, 16, 1, -1);
    func_0014C6B0(win, "ＡＴ＝%3d 除数＝%5d", at, div);
    do {
        sel = func_0015B628(D_free_01F7CA68, CENTER, CENTER, sel);
        age = func_0010CC00(23) + 1;
        tag = func_0010CC00(900);
        switch (sel) {
        case 0:
            func_001579A8(cid, -1, age, 1 << cid, ALL_CHARA, tag, 0x3A, 50);
            break;
        case 1:
            func_001579A8(cid, -1, age, 1 << cid, ALL_CHARA, tag, 0x3B, 50);
            break;
        case 2:
            func_001579A8(cid, -1, age, 1 << cid, ALL_CHARA, tag, 0x3A, 1500);
            break;
        case 3:
            func_001579A8(cid, -1, age, 1 << cid, ALL_CHARA, tag, 0x3B, 1500);
            break;
        case 4:
            v = func_0014F9D8(CENTER, CENTER, func_00153A88(cid), 0, 5000, 3, NULL, NULL);
            if (v > 0)
                func_00153BA0(cid, v);
            break;
        }
        func_00152ED8(cid);
    } while (sel != -1);
    func_0014C610(win);
}

void func_free_01F07F00(Im *im)
{
    int cid = im->act;

    func_00161CF8(0, "セントラルドグマ出現。");
    func_001674D8(cid, 1);
    func_free_01F08348(im, 0x37);
}

/* Good memories of each other, for the player's act and Gendo (or Shinji). */
void func_free_01F07F50(Im *im)
{
    int cid = im->act;
    int other = CP_GENDO;
    int age, tag;
    char *buf;

    if (cid == CP_GENDO)
        other = CP_SHINJI;
    age = func_0010CC00(23) + 1;
    tag = func_0010CC00(900);
    for (tag = 1; tag < 30; tag++) {
        func_001579A8(cid, -1 - tag * 10, age, 1 << cid, 1 << other, tag, 0x3A, 1000);
        func_001579A8(other, -1 - tag * 10, age, 1 << other, 1 << cid, tag, 0x3A, 1000);
    }
    buf = func_0016DA78();
    func_001BE248(buf, "%sと、なかよくなります。", func_0015C110(other));
    func_00161CF8(0, buf);
    func_0016DA90(buf);
}

void func_free_01F08078(Im *im)
{
    int cid = im->act;

    func_001579A8(cid, -1, 0, 1 << cid, ALL_CHARA, 1, 0x3A, 50000);
    func_00164C18(0xA08, 1);
    func_00161CF8(0, "心の迷宮でＴＶエンディングに分岐します。");
}

void func_free_01F080D0(Im *im)
{
    DebugItem item[] = {
        {"学園全開", func_free_01F07428}, {"学校登場", func_free_01F074C0}, {"カヲル登場", func_free_01F07550},
        {"アスカ来日", func_free_01F07518}, {"レイ登場", func_free_01F07628}, {"カヲルパイロット", func_free_01F07580},
        {"トウジパイロット", func_free_01F075D8},
    };

    while (func_free_01F068D8(im, item, 7) != -1)
        ;
}

void func_free_01F08190(Im *im)
{
    DebugItem item[] = {
        {"京都１泊２日の旅", func_free_01F08230}, {"アメリカ旅行", func_free_01F08268}, {"オーロラ見物", func_free_01F082A0},
        {"小笠原出張", func_free_01F082D8}, {"ドイツに行きたいか", func_free_01F08310},
    };

    while (func_free_01F068D8(im, item, 5) != -1)
        ;
}

void func_free_01F08230(Im *im)
{
    func_00161CF8(0, "京都１泊２日の旅");
    func_free_01F08348(im, 0x38);
}

void func_free_01F08268(Im *im)
{
    func_00161CF8(0, "アメリカ旅行");
    func_free_01F08348(im, 0x39);
}

void func_free_01F082A0(Im *im)
{
    func_00161CF8(0, "オーロラ見物");
    func_free_01F08348(im, 0x3A);
}

void func_free_01F082D8(Im *im)
{
    func_00161CF8(0, "小笠原出張");
    func_free_01F08348(im, 0x3B);
}

void func_free_01F08310(Im *im)
{
    func_00161CF8(0, "ドイツに行きたいか");
    func_free_01F08348(im, 0x3C);
}

/* Give an item to the person if there is room. */
void func_free_01F08348(Im *im, int ino)
{
    char buf[0x80];
    int cid = im->act;

    if (func_00166868(cid, ino))
        return;
    if (func_00165C68(cid) >= 16)
        return;
    func_001BE248(buf, "%sを入手しました。", func_001652F0(ino));
    func_00161CF8(0, buf);
    func_00165E08(cid, ino);
}

void func_free_01F083D0(Im *im)
{
    func_0015CB38();
    func_00161CF8(0, "暗殺系の条件を設定します");
    func_0015CB48(10);
    func_001655F0(0x3E);
    func_001655F0(6);
    func_001655F0(7);
    func_001655F0(8);
    func_001655F0(9);
    func_001655F0(10);
    func_001655F0(11);
    func_001655F0(12);
    func_001655F0(13);
    func_001655F0(14);
    func_001655F0(15);
    func_001655F0(16);
    func_001655F0(17);
    func_001655F0(18);
    func_001655F0(19);
    func_001655F0(20);
    func_001655F0(21);
    func_001655F0(22);
    func_00164C18(0xA04, 1);
    func_00164C18(0xA06, 1);
    func_00164C18(0xA02, 1);
    func_00167F00(2);
}

void func_free_01F084C0(Im *im)
{
    char buf[0x80];
    int i;

    func_00161CF8(0, "いろいろダメージを受けます");
    for (i = 1; i < 6; i++)
        if (func_0015CFF0(i)) {
            func_001BE248(buf, "%sはダメージを受けた。", func_0015D7F8(i));
            func_00161CF8(0, buf);
            func_0015CE70(i, 5);
        }
}

void func_free_01F08548(Im *im)
{
    DebugItem item[] = {
        {"ＩＭ準備", func_free_01F07C00},
        {"ＴＶ−ＥＤ準備", func_free_01F08078},
        {"パパらぶ", func_free_01F07F50},
        {"ドグマ出現", func_free_01F07F00},
        {"人物操作", func_free_01F080D0},
        {"ＡＴ操作", func_free_01F07CF8},
        {"レイ交換", func_free_01F070D8},
        {"技能アップ", func_free_01F07140},
        {"フラグ操作", func_free_01F07308},
        {"街破壊度", func_free_01F06F98},
        {"ゼーレ怒る", func_free_01F083D0},
        {"出張", func_free_01F08190},
        {"ダメージ処理", func_free_01F084C0},
    };

    while (func_free_01F068D8(im, item, 13) != -1)
        ;
}
