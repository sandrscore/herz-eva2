/* What the others choose to do (fcnpc.c). */
/* Declared before everything else: where gcc keeps the name decides how
 * fc_ai_npc_actsel_rewrite_by_leave_on_guest addresses the table. */
extern unsigned char D_free_01F817C8[];
static int idle[4];
#include "common.h"
#include "prog.h"
#include "im.h"
#include "npc.h"

#define NPC_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fcnpc.c", line, #e))

extern int D_free_01FD2BAC;         /* stopped by the debug menu */
static int npc_desire;              /* for all, when set */

#ifdef NON_MATCHING /* the first entry's address is kept in another register (diff 5) */
/* Check the tables. */
void func_free_01F349F8(void)
{
    int i, j;
    NpcTable *table;
    NpcScript *list, *first, *script;
    unsigned short *code;

    D_free_01FD2BAC = 0;
    table = func_free_01F6D7E8();
    list = table->script;
    for (i = 0; i < 22; i++) {
        first = &list[table->desire[i].first];
        for (j = 0; j < table->desire[i].count; j++) {
            script = &first[j];
            code = script->code;
            func_free_01F35918(code, CP_SHINJI, CP_MISATO);
            do {
                code++;
            } while (*code);
            if (!func_free_01F36520(script))
                NPC_ASSERT(90, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fcnpc", func_free_01F349F8);
#endif

void func_free_01F34B28(void)
{
}

int func_free_01F34B30(int cid)
{
    if (D_free_01FD2BAC) {
        while (1)
            hhTaskTrans();
    }
    return fc_ai_npc_actsel_drive(cid);
}

int fc_ai_npc_actsel_drive(int cid)
{
    AIEnv *aienv;
    int map;

    while (func_00166B80(cid) != 1)
        hhTaskTrans();
    aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_drive");
    map = func_free_01F4D128(cid);
    switch (map) {
    case 33:
    case 34:
        fc_ai_npc_actsel_by_virtualhomemap(cid);
        break;
    default:
        fc_ai_npc_actsel_by_desire(cid);
        break;
    }
    func_free_01F356A8(cid);
    fc_ai_npc_actsel_logging(cid);
    fcAIStateNearmissFlagSet(cid, 0);
    if (D_free_01FD2BAC) {
        aienv->own.act = cid;
        aienv->own.number = 1;
        aienv->own.pas = 0;
        IM_GO(&aienv->own).map = func_free_01F4D128(cid);
        aienv->arg = 0;
    }
    return 0;
}

void fc_ai_npc_actsel_by_desire(int cid)
{
    static const char *desirename[] = {
        "", "体力を回復したい", "喉が渇いた", "睡眠欲",
        "嫌いな奴から遠ざかりたい", "色欲", "物欲", "金欲",
        "名誉欲", "力欲", "みんなに好かれたい", "正義をなしたい",
        "恋に生きたい", "何もしたくない", "トイレに行きたい", "友情に生きよう",
        "親愛に生きよう", NULL
    };
    int rel[20];
    unsigned char order[32];
    NpcSel sel;
    int flags, fresh, desire, row, i;
    NpcTable *table;
    NpcScript *list;
    AIEnv *aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_by_desire");

    desire = aienv->desire;
    if (!desire) {
        func_00155B40(cid);
        func_00152D08(cid, rel);
        func_0015F840(rel, order, 100, 1);
        desire = order[1];
    }
    flags = 0;
    fresh = 1;
    if (npc_desire)
        desire = npc_desire;
    aienv->desire = desire;
    row = desire - 1;
    table = func_free_01F6D7E8();
    list = table->script;
    func_001BD148(&sel, 0, sizeof(sel));
    sel.script = &list[table->desire[row].first];
    sel.count = table->desire[row].count;
    sel.map = func_free_01F4D128(cid);
    sel.satisfy = 0;
    if (aienv->reserves > 0) {
        AIReserve *next;

        aienv->x1AB = 0;
        next = &aienv->reserve[--aienv->reserves];
        fresh = 0;
        func_free_01F320B8(next->number, cid, next->who);
        sel.number = next->number;
        sel.pas = next->who;
        sel.map = next->map;
        sel.arg = next->arg;
        flags = next->arg != 0;
        if (sel.pas) {
            while (fcAIStateTrapIgnoreCheck(sel.pas))
                hhTaskTrans();
        }
    }
    if (fresh) {
        sel.number = -1;
        func_free_01F321A0(fc_ai_npc_actsel, cid, &sel);
        aienv->x1AB = desire;
        if (sel.number < 0) {
            int nearmiss = fcAIStateNearmissFlagGet(cid);
            int reentry = fcAIStateReentryforbiddenStateGet(cid);

            if (!nearmiss && reentry) {
                func_free_01F321A0(fc_ai_npc_actsel, cid, &sel);
                fcAIStateReentryforbiddenStateSet(cid, reentry);
            }
            if (sel.number < 0) {
                sel.number = func_free_01F35660(cid);
                sel.pas = 0;
                sel.map = func_free_01F4D128(cid);
                sel.arg = 0;
                if (!sel.number)
                    sel.number = 1;
                if (fcAIStateNearmissFlagGet(cid))
                    flags |= 2;
            }
        }
        if (fcAIStateNearmissFlagGet(cid) && sel.number == 1 && aienv->numberlog[0] == 1) {
            sel.map = aienv->map;
            sel.arg = aienv->arg;
            flags = aienv->flags;
        }
    }
    if (func_00166B80(cid) != 1) {
        sel.number = 0;
        sel.pas = 0;
        sel.map = 0;
        sel.arg = 0;
    }
    aienv->own.number = sel.number;
    aienv->own.act = cid;
    aienv->own.pas = sel.pas;
    if (sel.number == 1) {
        IM_GO(&aienv->own).map = sel.map;
        IM_GO(&aienv->own).arg = sel.arg;
        IM_GO(&aienv->own).flags = flags;
        aienv->map = sel.map;
        aienv->arg = sel.arg;
        aienv->flags = flags;
    }
    for (i = 0; i < 3; i++) {
        if (aienv->numberlog[i] != 1 || aienv->desirelog[i] != desire)
            break;
    }
    if (i == 3)
        aienv->desire = 0;
    if (sel.satisfy)
        fc_ai_npc_actsel_desire_satisfy(cid, desire);
}

/* At home: by the hour. */
void fc_ai_npc_actsel_by_virtualhomemap(int cid)
{
    AIEnv *aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_by_virtualhomemap");
    int row = func_free_01F351E0(cid);
    NpcTable *table = func_free_01F6D7E8();
    NpcScript *list = table->script;
    NpcScript *first = &list[table->desire[row].first];
    NpcScript *script;
    int count = table->desire[row].count;
    int bit = 1 << (16 - cid);
    int i, weight;

    for (i = 0; i < count; i++) {
        script = &first[i];
        if (!(script->who & bit))
            continue;
        func_0015B4E8(1);
        weight = func_free_01F35918(script->code, cid, 0);
        func_0015B4E8(0);
        if (weight > 0 && func_0010CC00(1000) < weight) {
            aienv->own.number = script->number;
            aienv->own.act = cid;
            aienv->own.pas = 0;
            if (aienv->own.number == 1) {
                IM_GO(&aienv->own).map = 31;
                IM_GO(&aienv->own).arg = 0;
            }
            if (script->flags & 1)
                fc_ai_npc_actsel_desire_satisfy(cid, aienv->desire);
            return;
        }
    }
    aienv->own.act = cid;
    aienv->own.number = 0xE0;
    aienv->own.pas = 0;
}

/* The part of the day. */
int func_free_01F351E0(int cid)
{
    int time = func_0015AF80();

    if (time < 4 * 60)
        return 16;
    if (time < 7 * 60)
        return 17;
    if (time < 12 * 60)
        return 18;
    if (time < 16 * 60)
        return 19;
    if (time < 20 * 60)
        return 20;
    return 21;
}

void fc_ai_npc_actsel_logging(int cid)
{
    AIEnv *aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_logging");
    int i;

    for (i = 2; i > 0; i--) {
        aienv->desirelog[i] = aienv->desirelog[i - 1];
        aienv->numberlog[i] = aienv->numberlog[i - 1];
    }
    aienv->desirelog[0] = aienv->desire;
    aienv->numberlog[0] = aienv->own.number;
    aienv->first = aienv->own.number;
    aienv->partner = aienv->own.pas;
    aienv->prevmap = func_free_01F4D128(cid);
}

/* One event that may happen: take it or leave it. */
void fc_ai_npc_actsel(SpIm *spim, int act, int pas, NpcSel *sel)
{
    AIEnv *aienv = func_free_01F301E8(act, "fc_ai_npc_actsel");
    NpcScript *script;
    int i, map, word, weight, arg, area;
    int goal, x18, bit, mapbit, no;

    if (aienv->first != 1 && aienv->first == spim->number && aienv->partner == pas)
        return;
    bit = 1 << (16 - act);
    goal = sel->map;
    x18 = sel->x18;
    map = func_free_01F4D128(act);
    no = 0;
    word = map / 16;
    mapbit = 1 << (map - word * 16);
    if (fcAIStateNearmissFlagGet(act) || fcAIStateReentryforbiddenStateGet(act))
        no = 2;
    for (i = 0; i < sel->count; i++) {
        script = &sel->script[i];
        if (script->number != spim->number)
            continue;
        if (!(script->who & bit))
            continue;
        if (script->nomap[word] & mapbit)
            continue;
        if (script->flags & no)
            continue;
        if (script->number == 1 && sel->number >= 2)
            continue;
        weight = func_free_01F35918(script->code, act, pas);
        if (weight <= 0)
            continue;
        arg = script->number;
        if (arg == 1)
            arg = script->arg;
        if (!func_free_01F364D0(act, sel, script->condition, arg))
            continue;
        if (aienv->first == 1 && sel->number == 1 && script->number >= 2)
            sel->total = 0;
        if (sel->map) {
            area = func_free_01F42CC0(sel->map, act);
            if (area != 1)
                continue;
            if (map == 31) {
                int prev = func_free_01F42B60(fmCharaPrevMap(act));

                if (prev == area && func_free_01F42B60(sel->map) == prev)
                    continue;
            }
        }
        sel->total += weight;
        if (func_0010CC00(sel->total) < weight) {
            sel->number = script->number;
            sel->arg = script->arg;
            sel->pas = pas;
            goal = sel->map;
            x18 = sel->x18;
            sel->satisfy = script->flags & 1;
        }
    }
    sel->map = goal;
    sel->x18 = x18;
}

void fc_ai_npc_actsel_desire_satisfy(int cid, int desire)
{
    AIEnv *aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_desire_satisfy");

    func_00155BC0(cid, desire);
    aienv->desire = 0;
}

void fcAINPCActselDesireSatisfy(int cid)
{
    AIEnv *aienv = func_free_01F301E8(cid, "fcAINPCActselDesireSatisfy");

    fc_ai_npc_actsel_desire_satisfy(cid, aienv->desire);
    GM_NO_SIBCALL(aienv);
}

/* What to do for want of anything better. */
static int idle[4] = { 0, 0xD0, 0xD6, 0xF0 };

int func_free_01F35660(int cid)
{
    unsigned int mode = fcAIStateModeGet(cid);

    if (mode >= 4)
        mode = 0;
    return idle[mode];
}

void func_free_01F35698(int stop)
{
    D_free_01FD2BAC = stop;
}

void func_free_01F356A8(int cid)
{
    int end;

    fc_ai_npc_actsel_rewrite_by_leave_on_guest(cid);
    fc_ai_npc_actsel_rewrite_by_im0353(cid);
    fc_ai_npc_actsel_rewrite_by_im0354(cid);
    GM_NO_SIBCALL(end);
}

/* Areas that are nobody's home. */
unsigned char D_free_01F817C8[] = { 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 0, 0 };

/* Nobody who lives here is at home: leave. */
void fc_ai_npc_actsel_rewrite_by_leave_on_guest(int cid)
{
    AIEnv *aienv;
    int i;
    int area = func_free_01F42B60(func_free_01F4D128(cid));

    if (D_free_01F817C8[area])
        return;
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (i == CP_PENPEN)
            continue;
        if (func_free_01F42B60(func_001586E0(i)) == area && func_free_01F42B60(func_free_01F4D128(i)) == area)
            return;
    }
    func_001433A8("思考矯正の対象になりました。%d\n", cid);
    aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_rewrite_by_leave_on_guest");
    aienv->own.number = 1;
    aienv->own.act = cid;
    aienv->own.pas = 0;
    IM_GO(&aienv->own).map = func_free_01F37028(cid);
    IM_GO(&aienv->own).arg = 0;
    IM_GO(&aienv->own).flags = 0;
}

static int npc_desire = 0;

void fc_ai_npc_actsel_rewrite_by_im0353(int cid)
{
    AIEnv *aienv;

    if (func_00164CA0(0xA4C) && cid == CP_MISATO) {
        aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_rewrite_by_im0353");
        if (aienv->own.pas == CP_SHINJI && fcAIStateActionGet(CP_SHINJI) == 1)
            aienv->own.number = 353;
    }
}

void fc_ai_npc_actsel_rewrite_by_im0354(int cid)
{
    AIEnv *aienv;

    if (func_00164CA0(0xA4D) && cid == CP_MISATO) {
        aienv = func_free_01F301E8(cid, "fc_ai_npc_actsel_rewrite_by_im0354");
        if (aienv->own.pas == CP_SHINJI && fcAIStateActionGet(CP_SHINJI) == 1)
            aienv->own.number = 354;
    }
}
