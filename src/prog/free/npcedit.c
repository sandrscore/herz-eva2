/* Debug: look into the scripts of fcnpc.c and change their numbers. */
#include "common.h"
#include "prog.h"
#include "im.h"
#include "npc.h"

typedef void (*OpNameFunc)();
typedef unsigned short (*OpEditFunc)(unsigned short op);

static void func_free_01F36220(NpcScript *script);
static void func_free_01F36360(unsigned short op, char *buf);
static void func_free_01F36388(unsigned short op, char *buf);
static void func_free_01F363D8(unsigned short op, char *buf);
static void func_free_01F36410(unsigned short op, char *buf);
static unsigned short func_free_01F36448(unsigned short op);

void func_free_01F36098(void)
{
    static const char *desirename[] = {
        "＜設定終わり＞", "体力を回復したい", "喉が渇いた", "睡眠欲",
        "嫌いな奴から遠ざかりたい", "色欲", "物欲", "金欲",
        "名誉欲", "力欲", "みんなに好かれたい", "正義をなしたい",
        "恋に生きたい", "何もしたくない", "トイレに行きたい", "友情に生きよう",
        "親愛に生きよう", NULL
    };
    static int desire = 0;
    static int line = 0;
    NpcTable *table;
    NpcScript *list, *script;
    int i, n, win;

    while ((n = func_0015B628(desirename, 100, 100, desire)) > 0) {
        if (desire != n)
            line = 0;
        desire = n;
        while (1) {
            table = func_free_01F6D7E8();
            list = table->script;
            script = &list[table->desire[desire].first];
            win = func_0014DAB0(0x4000, 50, 20, 8, -1);
            i = 0;
            while (i < table->desire[desire].count) {
                NpcScript *p = &script[i++];

                func_0014DD50(win, "%04d：%s\n", p->number, func_free_01F3AC18(p->number));
            }
            n = func_0014DDF8(win, line);
            func_0014DC50(win);
            if (n < 0)
                break;
            line = n;
            func_free_01F36220(&script[n]);
        }
    }
}

static OpNameFunc namefunclist[] = {
    NULL, func_free_01F36360, func_free_01F36388, func_free_01F36410, func_free_01F363D8
};
static OpEditFunc editfunclist[] = {
    NULL, func_free_01F36448, NULL, NULL, NULL
};

#ifdef NON_MATCHING /* the op is loaded into v1 and copied (diff 3) */
static void func_free_01F36220(NpcScript *script)
{
    char buf[64];
    int win, i, op;
    unsigned short (*func)(unsigned short op);
    int line = 0;

    while (1) {
        win = func_0014DAB0(0x4000, 50, 20, 12, -1);
        for (i = 0; script->code[i]; i++) {
            namefunclist[script->code[i] >> 12](script->code[i] & 0xFFF, buf);
            func_0014DD50(win, "%2d：%s\n", i, buf);
        }
        line = func_0014DDF8(win, line);
        func_0014DC50(win);
        if (line < 0)
            break;
        op = script->code[line];
        func = editfunclist[(op & 0xF000) >> 12];
        if (func)
            script->code[line] = func(op);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/npcedit", func_free_01F36220);
#endif

static void func_free_01F36360(unsigned short op, char *buf)
{
    func_001BE248(buf, "%d", op);
}

static void func_free_01F36388(unsigned short op, char *buf)
{
    static const char *whoname[] = {
        "自分", "対象者", "能動者", "受動者", "見ているキャラ", "見られているキャラ"
    };
    static const char *valuename[] = {
        "ＡＴ", "AT", "人物", "友情", "性愛", "親愛",
        "体力", "睡眠", "水分", "清潔", "生理", "普通",
        "爽快", "悲しみ", "悲哀", "怒り", "苦痛", "緊張",
        "発情", "家事", "事務", "情報", "戦闘", "世界の謎"
    };

    int end;

    func_001BE248(buf, "%sの%s", whoname[(op & 0xF00) >> 8], valuename[op & 0xFF]);
    GM_NO_SIBCALL(end);
}

static void func_free_01F363D8(unsigned short op, char *buf)
{
    static const char *name[] = {
        "＋", "−", "×", "÷"
    };

    int end;

    func_001BE248(buf, "%s", name[op]);
    GM_NO_SIBCALL(end);
}

static void func_free_01F36410(unsigned short op, char *buf)
{
    static const char *name[] = {
        "（絶対値）", "（１番目に高い）",
        "（２番目に高い）", "（３番目に高い）"
    };

    int end;

    func_001BE248(buf, "%s", name[op]);
    GM_NO_SIBCALL(end);
}

static unsigned short func_free_01F36448(unsigned short op)
{
    int win = func_0014F398(100, 100);
    int n;

    func_0014F5E8(win, 1);
    func_0014F610(win, 4000);
    func_0014F638(win, op & 0xFFF);
    n = func_0014F758(win);
    func_0014F500(win);
    if (n >= 0)
        op = n | 0x1000;
    return op;
}
