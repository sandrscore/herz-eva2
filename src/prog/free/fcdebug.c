#include "common.h"
#include "im.h"
#include "gmgame.h"

/* The menu of tests of the free part. */
#define CENTER 0x4000
#define TRACE() func_001433A8("%s:(%d)\n", "fcdebug.c", __LINE__)

/* main game: evseq.c, restore.c */
extern char *func_0016DA78(void);                               /* message buffer */
extern void func_0016DA90(char *buf);                           /* release it */
extern void func_0016D850(void);                                /* repair all */

void func_free_01F3EF10(void)
{
    char buf[64];
    int cid;
    int win = func_0014C5D0(CENTER, CENTER, 8, 4, -1);

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        if (func_00166C40(cid)) {
            func_001507C8(buf, "%-8s：%D日", func_001697A8(cid), func_00166DF0(cid));
            func_0014C670(win, buf);
        }
    }
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F3EFD0(void)
{
    int cid;

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        func_00180330(cid, 1, 100);
        func_00180330(cid, 2, 100);
        func_00180330(cid, 3, 100);
        func_00180330(cid, 4, 100);
        func_00180330(cid, 5, 100);
    }
    func_0014FC38("充足度が回復しました。");
}

void func_free_01F3F060(void)
{
    func_0014FC38("始末書を１０枚追加しました。");
    func_0015C8C0(10);
}

void func_free_01F3F088(void)
{
    func_0014FC38("意見書を１枚、作成しました。");
    func_00167900(func_00159D20(), 1);
}

void func_free_01F3F0B8(void)
{
    func_0014FC38("意見書を１枚、受理しました。");
    func_00167998(func_00159D20(), 1);
}

/* To another place. */
void func_free_01F3F0E8(void)
{
    static struct {
        const char *name;
        int map;
    } places[16] = {
        { "ミサトのマンション", 0x2 },
        { "総司令公務室", 0x8 },
        { "第１発令所", 0x9 },
        { "ミサトの執務室", 0xA },
        { "ネルフ食堂", 0xB },
        { "リツコの研究室", 0xC },
        { "加持の個室", 0xD },
        { "自販機コーナーＡ", 0xE },
        { "自販機コーナーＢ", 0xF },
        { "カヲルの宿舎", 0x10 },
        { "ネルフ大浴場", 0x11 },
        { "セントラルドグマ", 0x12 },
        { "レイの部屋", 0x13 },
        { "２−Ａ教室", 0x14 },
        { "コンビニ", 0x16 },
        { "廃墟", 0x17 },
    };
    int i;
    int menu = func_0014DAB0(CENTER, CENTER, 10, 8, -1);

    for (i = 0; i < 16; i++)
        func_0014DCB0(menu, places[i].name);
    i = func_0014DDF8(0, 0);        /* sic */
    func_0014DC50(menu);
    if (i >= 0) {
        Vec4 pos;
        int map = places[i].map;

        func_free_01F43E30(func_00159D20(), map);
        func_free_01F415C8(map, &pos);
        fmCharaPosSet(func_00159D20(), &pos);
        func_00138580(100, 10);
        func_free_01F435B8(map, 0);
        func_00138648(100, 10);
    }
}

void func_free_01F3F1E8(void)
{
    func_001433A8("前回の業者：(%d)\n", func_0015CA88());
    func_0015CAA8();
    func_001433A8("今回の業者：(%d)\n", func_0015CA88());
}

void func_free_01F3F238(void)
{
    char buf[48];
    int cid;
    int win = func_0014C5D0(CENTER, CENTER, 22, 16, -1);

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        int im = fcAIStateLastIMGet(cid);
        int pas = fcAIStateLastTargetGet(cid);

        buf[0] = 0;
        if (im >= 0) {
            func_free_01F3AAF0(im, pas, buf);
            buf[28] = 0;
        }
        func_free_01F3AC30(im, pas, buf);
        buf[24] = 0;
        func_0014C6B0(win, "%8s：%04d %s：%s\n", func_0015C110(cid), fcAIStateActionGet(cid),
                      fcAIStateTrapIgnoreCheck(cid) ? "×" : "○", buf);
    }
    func_0014C7A0(win);
    func_0014C760(win);
    for (cid = CP_SHINJI; cid < CP_MAX; cid++)
        func_0014C6B0(win, "%8s：%s\n", func_0015C110(cid), func_0015C128(func_free_01F4D128(cid)));
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F3F3B8(void)
{
    int i;

    for (i = 0; i < 1000; i++)
        func_001433A8("IM-%04d,%d,%d,%d,\n", i, D_00333A30.free.imcount[i * IMCOUNT_KINDS + IMCOUNT_ACT],
                      D_00333A30.free.imcount[i * IMCOUNT_KINDS + IMCOUNT_PAS], D_00333A30.free.imcount[i * IMCOUNT_KINDS + IMCOUNT_NPC]);
}

void func_free_01F3F430(void)
{
    func_free_01F406A8();
}

void func_free_01F3F448(void)
{
    char buf[64];

    while (1) {
        if (func_00165C68(func_00159D20()) < 16) {
            int i;
            int menu = func_0014DAB0(CENTER, CENTER, 10, 10, -1);
            int n = func_001653F0();

            for (i = 1; i < n; i++)
                func_0014DCE0(menu, i, (char *)func_001652F0(i));
            i = func_0014DDF8(menu, 0);
            func_0014DC50(menu);
            if (i <= 0)
                return;
            func_00165E08(func_00159D20(), i);
            func_001507C8(buf, "%sを取得しました。", func_001652F0(i));
            func_0014FC38(buf);
        } else {
            func_0014FC38("持ち物がいっぱいです。");
            break;
        }
    }
}

void func_free_01F3F570(void)
{
    static const char *states[] = {
        "待機",
        "登場",
        "休止",
        "退場",
        "死亡",
    };
    static const char *marks[] = { "×", "○" };
    int i;
    char *buf = func_0016DA78();
    int win = func_0014C5D0(CENTER, CENTER, 17, 8, -1);

    for (i = 0; i < 8; i++) {
        func_001507C8(buf, "%s%-8s：%s　%s%-8s：%s",
                      marks[func_001682D0(func_00159D20(), i + 1)], func_001697A8(i + 1), states[func_00166B80(i + 1)],
                      marks[func_001682D0(func_00159D20(), i + 9)], func_001697A8(i + 9), states[func_00166B80(i + 9)]);
        func_0014C6B0(win, "%s\n", buf);
    }
    func_0014C7A0(win);
    func_0014C610(win);
    func_0016DA90(buf);
}

void func_free_01F3F6E8(void)
{
    func_free_01F73FD8();
}

void func_free_01F3F700(void)
{
    static const char *modes[] = {
        "無効ＩＤ",
        "ラブコメ",
        "ミステリアス",
        "アダルト",
        "学園",
        "親子鷹",
        "落ち込み",
        "キャラ掘り起こし",
        "盛り上げる",
        "心理描写",
        "強引終らせ",
    };
    int i;
    int win = func_0014C5D0(CENTER, CENTER, 13, 11, -1);

    func_0014C6B0(win, "＜%sモード＞\n", modes[func_00167EE0()]);
    func_0014C6B0(win, "モード名　　　　　[ 得点 ]\n");
    for (i = 1; i < 8; i++)
        func_0014C6B0(win, "%-16s　[%6d]\n", modes[i], func_00167F28(i));
    func_0014C6B0(win, "−−−−−−−−−−−−−\n");
    func_0014C6B0(win, "イベント予約 [%3d,%3d,%3d]\n", D_00333A30.free.entry[0], D_00333A30.free.entry[1],
                  D_00333A30.free.entry[2]);
#line 717
    TRACE();
    do {
        hhTaskTrans();
    } while (!(D_00215804 & 0xFF));
    func_0014C610(win);
}

void func_free_01F3F848(void)
{
    static const char *options[] = {
        "ＩＭ手動選択　　",
        "会話リピート　　",
        "オートプレイ　　",
        "自動会話進行　　",
        "特殊ＩＭ追加　　",
    };
    int menu = func_0014DAB0(CENTER, CENTER, 12, 5, -1);
    int cur = 0;
    int count = sizeof(options) / sizeof(options[0]);

    while (1) {
        int i;

        func_0014E3C0(menu);
        for (i = 0; i < count; i++) {
            if (func_00181C08(i))
                func_0014DD50(menu, "%s　ＯＮ", options[i]);
            else
                func_0014DD50(menu, "%s　ＯＦＦ", options[i]);
        }
        cur = func_0014DDF8(menu, cur);
        if (cur < 0)
            break;
        if (func_00181C08(cur))
            func_00181C20(cur, 0);
        else
            func_00181C20(cur, 1);
        if (cur == 0)
            func_free_01F38DA0();
    }
    func_0014DC50(menu);
}

void func_free_01F3F970(void)
{
    int n = 0;
    int max;

    func_00110848();
    max = func_00141F68();
    while ((n = func_0014F9D8(CENTER, CENTER, n, 0, max, 10, 0, 0)) >= 0) {
        func_00141AD0(n);
        func_00141E40();
    }
    func_00110780();
}

void func_free_01F3F9F0(void)
{
    D_00333A30.free.angel_time = func_0015ABD0();
}

static void func_free_01F3FA18(int number, void *arg)
{
    char buf[48];
    int win = *(int *)arg;

    func_free_01F3AB68(number, buf);
    func_0014C760(win);
    func_0014C6B0(win, "%s\n\nＰＣ能動者：%6d\nＰＣ受動者：%6d\nＮＰＣ同士：%6d\n", buf,
                  D_00333A30.free.imcount[number * IMCOUNT_KINDS + IMCOUNT_ACT], D_00333A30.free.imcount[number * IMCOUNT_KINDS + IMCOUNT_PAS],
                  D_00333A30.free.imcount[number * IMCOUNT_KINDS + IMCOUNT_NPC]);
}

void func_free_01F3FAA8(void)
{
    int number = 2;
    int win = func_0014C5D0(40, 90, 16, 5, -1);

    while (1) {
        number = func_0014F9D8(40, 40, number, 2, 956, 8, func_free_01F3FA18, &win);
        if (number < 0)
            break;
    }
    func_0014C610(win);
}

void func_free_01F3FB28(void)
{
    func_00181C20(2, 1);
    func_00164C18(0xAB6, 1);
    func_00164C18(0xAB7, 1);
    func_00164C18(0xAB8, 1);
    func_00164C18(0xAB9, 1);
    func_00164C18(0xABA, 1);
    fcAIStateTrapIgnore(func_00159D20(), -1);
    func_0014FC38("放置プレイを開始します。\n後戻りはできません、あしからず。");
}

void func_free_01F3FBA0(void)
{
    D_00333A30.free.x58688 = 3;
    func_free_01F1F4D0(10);
    func_00165670(10);
}

/* What the player knows of each secret. */
void func_free_01F3FBD0(void)
{
    int menu[2];
    int sel[2];
    char buf[256];
    int i;

    sel[0] = 0;
    menu[0] = func_0014DAB0(CENTER, CENTER, 18, 10, -1);
    while (1) {
        func_0014EC08(menu[0]);
        func_0014E3C0(menu[0]);
        for (i = 1; i < 25; i++) {
            int lev = func_00167140(func_00159D20(), i);

            func_001507C8(buf, "%-20s：%12s", func_00169A08(i), func_00169A38(lev));
            func_0014DCB0(menu[0], buf);
        }
        func_0014EC38(menu[0]);
        sel[0] = func_0014DDF8(menu[0], -1);
        if (sel[0] < 0)
            break;
        menu[1] = func_0014DAB0(CENTER, CENTER, 6, 4, -1);
        for (i = 0; i < 4; i++)
            func_0014DCE0(menu[1], i, func_00169A38(i));
        sel[1] = func_0014DDF8(menu[1], func_00167140(func_00159D20(), sel[0] + 1));
        func_0014DC50(menu[1]);
        if (sel[1] < 0)
            continue;
        func_00167170(func_00159D20(), sel[0] + 1, sel[1]);
    }
    func_0014DC50(menu[0]);
}

/* What the battles have cost. */
void func_free_01F3FD70(void)
{
    static int units[5] = { 1, 2, 3, 4, 5 };
    int hp[5];
    int max[5];
    int i;
    int lost = 0;
    int *budget;
    char *buf;

    for (i = 0; i < 5; i++) {
        hp[i] = func_0015D170(units[i]);
        max[i] = func_0015D150(units[i]);
        if (func_0015CFF0(units[i]))
            lost += max[i] - hp[i];
    }
    budget = func_0015CA08();
    buf = func_00150308();
    func_001507C8(buf, "■　第三新東京市\n被害総額：%-5D億円\n復興予算：%-5D億円\n復旧本数：%-5D％／本\n",
                  func_0017F890() * 100, budget[3], func_0016D580());
    func_0014FC38(buf);
    func_001507C8(buf, "■　エヴァンゲリオン\n被害総額：%-5D億円\n修復予算：%-5D億円\n修復効率：%-5D％／ＨＰ\n"
                  "零号機：%3D／%3D\n初号機：%3D／%3D\n弐号機：%3D／%3D\n参号機：%3D／%3D\n四号機：%3D／%3D\n",
                  lost * 100, budget[0], func_0016D518(), hp[0], max[0], hp[1], max[1], hp[2], max[2], hp[3], max[3],
                  hp[4], max[4]);
    func_0014FC38(buf);
    func_00150350(buf);
}

void func_free_01F3FF10(void)
{
    func_00181C20(0, 1);
    func_00181C20(4, 1);
    func_0014FC38("抱き付き放題になりました。");
}

void func_free_01F3FF48(void)
{
    func_free_01F41048();
    func_00100F30();
    func_free_01F40F80();
}

void func_free_01F3FF70(void)
{
    static struct {
        const char *name;
        void (*func)(void);
    } tests[27] = {
        { "日替りデバッグ", (void (*)(void))func_free_01F3EF10 },
        { "キャラクター情報", (void (*)(void))func_free_01F3F238 },
        { "ナレーションテスト", (void (*)(void))func_free_01F3F970 },
        { "使徒出現", (void (*)(void))func_free_01F3F9F0 },
        { "始末書追加", (void (*)(void))func_free_01F3F060 },
        { "意見書作成", (void (*)(void))func_free_01F3F088 },
        { "意見書受理", (void (*)(void))func_free_01F3F0B8 },
        { "エヴァの修復作業", (void (*)(void))func_0016D850 },
        { "どこでもドア", (void (*)(void))func_free_01F3F0E8 },
        { "自販機の新台入替", (void (*)(void))func_free_01F3F1E8 },
        { "出張自動販売機", (void (*)(void))func_free_01F01D00 },
        { "アイテム作成", (void (*)(void))func_free_01F3F448 },
        { "登場状態", (void (*)(void))func_free_01F3F570 },
        { "ＩＭ使用状況出力", (void (*)(void))func_free_01F3F3B8 },
        { "充足度：減衰値間隔", (void (*)(void))func_free_01F3F430 },
        { "充足度：現在値設定", (void (*)(void))func_free_01F3F6E8 },
        { "充足度：主人公回復", (void (*)(void))func_free_01F3EFD0 },
        { "ゲームモード確認", (void (*)(void))func_free_01F3F700 },
        { "デバッグ機能設定", (void (*)(void))func_free_01F3F848 },
        { "ＩＭ使用状況確認", (void (*)(void))func_free_01F3FAA8 },
        { "放置プレイモード", (void (*)(void))func_free_01F3FB28 },
        { "ハルマゲドン", (void (*)(void))func_free_01F3FBA0 },
        { "機密情報", (void (*)(void))func_free_01F3FBD0 },
        { "各種情報", (void (*)(void))func_free_01F3FD70 },
        { "会話テスト", (void (*)(void))func_free_01F3FF48 },
        { "フェードＯＦＦ", (void (*)(void))func_00169D78 },
        { "抱き付きテスト", (void (*)(void))func_free_01F3FF10 },
    };

    while (1) {
        int i, n;
        int menu = func_0014DAB0(CENTER, CENTER, 10, 8, -1);

        for (i = 0; i < 27; i++)
            func_0014DCB0(menu, tests[i].name);
        n = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (n < 0)
            break;
        tests[n].func();
    }
}
