/* What the player chooses to do: up to three events that may happen. */
#include "common.h"
#include "prog.h"
#include "im.h"
#include "shell.h"
#include "spim.h"
#include "desktop_pointer.h"

typedef struct PlayerChoice {
    int number;                     /* the event, -1 when none */
    Pid pas;                        /* with whom */
    int rank;                       /* the smaller the sooner */
} PlayerChoice;

typedef struct PlayerSel {
    int sel;
    int count;
    PlayerChoice choice[4];         /* the last one: nothing */
} PlayerSel;

static void func_free_01F37728(int cid, PlayerSel *sel);
static void func_free_01F377A0(int cid, PlayerSel *sel);
static int func_free_01F37880(int cid, PlayerSel *sel);
static void func_free_01F37A00(int cid, PlayerSel *sel);
static void func_free_01F37A20(int cid, PlayerSel *sel);
static void func_free_01F37AB0(SpIm *spim, int act, int pas, PlayerSel *sel);
static int func_free_01F37BA0(int cid, char *buf);

int fcAIPlayerActsel(int cid)
{
    PlayerSel sel;
    AIEnv *aienv;
    int again;

    fcAIStateNPCPauseStart();
    func_free_01F31688(0);
    func_free_01F3B300();
    func_free_01F37728(cid, &sel);
    func_free_01F377A0(cid, &sel);
    again = func_free_01F37880(cid, &sel);
    func_free_01F37A00(cid, &sel);
    aienv = func_free_01F301E8(cid, "fcAIPlayerActsel");
    aienv->own.number = sel.choice[sel.sel].number;
    aienv->own.act = cid;
    aienv->first = aienv->own.number;
    aienv->own.pas = sel.choice[sel.sel].pas;
    aienv->partner = aienv->own.pas;
    aienv->prevmap = func_free_01F4D128(cid);
    func_free_01F3B318();
    func_free_01F31218();
    return again;
}

static void func_free_01F37728(int cid, PlayerSel *sel)
{
    int i, end;

    sel->count = 0;
    for (i = 0; i < 4; i++) {
        sel->choice[i].rank = 0x7FFFFFFF;
        sel->choice[i].number = -1;
        sel->choice[i].pas = 0;
    }
    func_free_01F321A0(func_free_01F37AB0, cid, sel);
    GM_NO_SIBCALL(end);
}

static void func_free_01F377A0(int cid, PlayerSel *sel)
{
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (sel->choice[j].rank < sel->choice[i].rank) {
                PlayerChoice t = sel->choice[i];

                sel->choice[i] = sel->choice[j];
                sel->choice[j] = t;
            }
        }
    }
}

/* The menu. */
static int func_free_01F37880(int cid, PlayerSel *sel)
{
    static int slot[3] = { 0, 3, 2 };
    char buf[64];
    int i;

    sel->choice[3].number = func_free_01F37BA0(cid, buf);
    func_00161070();
    func_00161198(1, 3, buf);
    DESKTOP_BACK(1);
    for (i = 0; i < 3; i++) {
        if (sel->choice[i].number < 0)
            continue;
        func_free_01F3AE30(sel->choice[i].number, sel->choice[i].pas, buf);
        if (!func_001BE7EC(buf))
            func_001BE248(buf, "%04d：タイトルがありません", sel->choice[i].number);
        func_00161198(slot[i], i, buf);
    }
    sel->sel = func_00161348();
    func_001614C8();
    if (sel->choice[sel->sel].number < 2)
        return 1;
    if (!func_free_01F31EE0(cid, sel->choice[sel->sel].number)) {
        sel->choice[sel->sel].number = 0xD8;
        sel->choice[sel->sel].pas = 0;
    }
    return 0;
}

static void func_free_01F37A00(int cid, PlayerSel *sel)
{
    int end;

    func_free_01F37A20(cid, sel);
    GM_NO_SIBCALL(end);
}

/* To talk to Misato at home. */
static void func_free_01F37A20(int cid, PlayerSel *sel)
{
    int area, end;

    if (sel->choice[sel->sel].pas == CP_MISATO) {
        area = func_free_01F42B60(func_free_01F4D128(cid));
        if (area == 2 && func_free_01F42B60(func_free_01F4D128(CP_MISATO)) == area) {
            func_00164C18(0xA4B, 0);
            func_00164C18(0xAB7, 1);
        }
    }
    GM_NO_SIBCALL(end);
}

/* An event that may happen: keep it when it is among the first three. */
static void func_free_01F37AB0(SpIm *spim, int act, int pas, PlayerSel *sel)
{
    PlayerChoice *choice;
    int i, n, max;

    if (act == pas)
        return;
    if (spim->number < 2)
        return;
    choice = NULL;
    n = sel->count;
    if (n < 3) {
        sel->count = n + 1;
        choice = &sel->choice[n];
    } else {
        max = 0x80000000;
        for (i = 0; i < 3; i++) {
            if (sel->choice[i].rank > max) {
                max = sel->choice[i].rank;
                choice = &sel->choice[i];
            }
        }
        if (max < spim->x5)
            choice = NULL;
    }
    if (choice) {
        choice->pas = pas;
        choice->number = spim->number;
        choice->rank = spim->x5;
    }
}

int func_free_01F37B68(int cid)
{
    static int idle[4] = { 1, 0xD0, 0xD6, 0xF0 };
    unsigned int mode = fcAIStateModeGet(cid);

    if (mode >= 4)
        mode = 0;
    return idle[mode];
}

/* The last choice. */
static int func_free_01F37BA0(int cid, char *buf)
{
    int mode = fcAIStateModeGet(cid);

    if (mode == 0) {
        switch (func_free_01F4D128(cid)) {
        case 8:
            __builtin_strcpy(buf, "司令公務室を出る");
            break;
        case 17:
            __builtin_strcpy(buf, "入浴しない");
            break;
        default:
            __builtin_strcpy(buf, "キャンセル");
        }
        return 1;
    } else if (mode == 1) {
        func_free_01F3AAF0(0x2E2, 0, buf);
        return 0x2E2;
    } else if (mode == 2) {
        func_free_01F3AAF0(0xD7, 0, buf);
        return 0xD7;
    } else if (mode == 3) {
        func_free_01F3AAF0(0xF1, 0, buf);
        return 0xF1;
    }
    return 1;
}
