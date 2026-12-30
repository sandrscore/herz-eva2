#include "common.h"
#include "im.h"
#include "shell.h"
#include "gmgame.h"
#include "desktop_pointer.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* fcim.c: plays events one after the other. */
#define FCSTATE_SCRIPT_BACKUP 8

extern HHTask *D_001D838C;

/* What was decided from memory (memfind.c). */
struct PersonPick {
    int pid;
    int rank;
    unsigned char order[16];
};

void func_free_01F395B8(Im *im);
void func_free_01F39F30(Im *im);
void func_free_01F3A0B8(Im *im);
void fc_im_pre(Im *im);

/* What to do after each event. */
#define END func_free_01F395B8
#define END10 END, END, END, END, END, END, END, END, END, END
#define END100 END10, END10, END10, END10, END10, END10, END10, END10, END10, END10
void (*D_free_01F81D78[992])(Im *im) = {
    func_free_01F39F30, func_free_01F3A0B8,
    END100, END100, END100, END100, END100, END100, END100, END100, END100,
    END10, END10, END10, END10, END10, END10, END10, END10, END10
};
int D_free_01F82CF8 = 0;                    /* the player chooses */
/* Events the other one comes to, instead of going on: by ImInfo.kind. */
unsigned char D_free_01F82D00[8] = {0, 0, 0, 0, 0, 0, 1};

void func_free_01F38DA0(void)
{
    D_free_01F81D78[911] = func_free_01F395D0;
    D_free_01F81D78[912] = func_free_01F395D0;
    D_free_01F81D78[913] = func_free_01F395D0;
    D_free_01F81D78[914] = func_free_01F395D0;
    D_free_01F81D78[915] = func_free_01F395D0;
    D_free_01F81D78[208] = func_free_01F3A940;
    D_free_01F81D78[214] = func_free_01F3A940;
    D_free_01F81D78[240] = func_free_01F3A940;
    D_free_01F81D78[783] = func_free_01F395E8;
    D_free_01F81D78[784] = func_free_01F395E8;
    D_free_01F81D78[785] = func_free_01F395E8;
    D_free_01F81D78[793] = func_free_01F395E8;
    D_free_01F81D78[794] = func_free_01F395E8;
    if (func_00181C08(0))
        D_free_01F81D78[0] = func_free_01F39D88;
    D_free_01F82CF8 = 1;
}

void func_free_01F38E38(void)
{
}

void fcIMFlow(void)
{
    int cid = func_00137600(D_001D838C);
    Im *im = _fcAIStateIMArgGet(cid, __FUNCTION__);
    AIEnv *aienv;
    int number, next;

    func_001BD148(im, 0, sizeof(Im));
    func_00168950(im);
    aienv = func_free_01F301E8(cid, __FUNCTION__);
    aienv->playing = 1;
    while (1) {
        if (D_free_01F82CF8 && cid == func_00159D20())
            number = func_free_01F37B68(cid);
        else
            number = func_free_01F35660(cid);
        next = aienv->next;
        aienv->next = 0;
        fcIMFlowExec(cid, 0, next ? next : number);
    }
}

int fcIMFlowExecWithScriptBackup(int cid, int pas, int number)
{
    Im *im = _fcAIStateIMArgGet(cid, __FUNCTION__);
    AIEnv *aienv = func_free_01F301E8(cid, __FUNCTION__);
    int ret;

    if (aienv->script_backup_index < FCSTATE_SCRIPT_BACKUP) {
        aienv->backup[aienv->script_backup_index] = *(ImBackup *)&im->code;
        aienv->script_backup_index++;
        ASSERT_AT("fcim.c", 186, aienv->script_backup_index < FCSTATE_SCRIPT_BACKUP);
    }
    func_00168950(im);
    ret = fcIMFlowExec(cid, pas, number);
    aienv->script_backup_index--;
    ASSERT_AT("fcim.c", 195, aienv->script_backup_index >= 0);
    if (aienv->script_backup_index >= 0)
        *(ImBackup *)&im->code = aienv->backup[aienv->script_backup_index];
    return ret;
}

/* Plays event number and those that follow from it. */
int fcIMFlowExec(int cid, int pas, int number)
{
    Im *im = _fcAIStateIMArgGet(cid, __FUNCTION__);
    Im save = *im;
    int ret, face;
    long begun;

    im->number = number;
    im->act = cid;
    im->pas = pas;
    im->xC4 = 0;
    im->kind = 0;
    im->pad2 = save.number;
    im->x52 = -1;
    if (D_free_01F82CF8) {
        if (cid == func_00159D20())
            im->kind |= 1;
        if (pas == func_00159D20())
            im->kind |= 2;
    }
    begun = 0;
    face = func_00169000(im->number, 0) != 0;
    func_00168B88(im);
    if (face && !im->busy) {
        begun = 1;
        func_free_01F3AEC8(im);
        im->busy = 1;
    }
    do {
        fc_im_pre(im);
        func_free_01F39408(im);
        func_free_01F39600(im);
        if (im->number != -1) {
            func_free_01F39738(im);
            if (im->x52 != -1) {
                func_free_01F39968(im);
            } else {
                func_00168B88(im);
                func_free_01F3B080(im);
            }
        }
    } while (im->number > 0);
    if (begun) {
        func_free_01F39738(im);
        func_free_01F3AF18(im);
        im->busy = 0;
    }
    ret = im->xC4;
    *im = save;
    return ret;
}

void fc_im_pre(Im *im)
{
    AIEnv *aienv;
    int end;

    fcAIStateTrapIgnore(im->act, -1);
    fcAIStateTrapIgnore(im->pas, -1);
    fcAIStateTrapIgnore(im->trd, -1);
    aienv = func_free_01F301E8(im->act, __FUNCTION__);
    if (aienv) {
        aienv->last = im->number;
        aienv->target = im->pas;
    }
    func_free_01F041D0(im);
    GM_NO_SIBCALL(end);
}

void func_free_01F39408(Im *im)
{
    int who;

    im->list[im->count & 31] = im->number;
    im->count++;
    if (im->pas && func_00169000(im->number, 5)) {
        func_001677E8(im->act, im->pas, 1);
        func_001677E8(im->pas, im->act, 1);
    }
    who = ((1 << im->act) | (1 << im->pas) | (1 << im->trd)) >> 1;
    D_00333A30.free.imtoday[im->number] |= who;
    D_00333A30.free.imscene[im->number] |= who;
    D_00333A30.free.imever[im->number] |= who;
    if (im->act == func_00159D20() && im->pas)
        func_00168F50(im->pas, im->number);
    if (im->number >= 2 && im->number != 595 && im->number != 601)
        func_00169070(im);
    if (im->number != -1 && D_free_01F81D78[im->number])
        D_free_01F81D78[im->number](im);
}

void func_free_01F395B8(Im *im)
{
    func_001689A8(im);
}

void func_free_01F395D0(Im *im)
{
    func_001689A8(im);
}

void func_free_01F395E8(Im *im)
{
    func_001689A8(im);
}

/* Chooses what follows. The one who chooses is the one who acts next. */
void func_free_01F39600(Im *im)
{
    ImNext next[4];
    int n, same, act, pas, t;

    if (im->number == -1 || im->x52 != -1)
        return;
    n = func_free_01F04228(im, next);
    same = func_00169000(im->number, 2);
    if (same) {
        act = im->act;
        pas = im->pas;
    } else {
        act = im->pas;
        pas = im->act;
    }
    func_001433A8("☆ flag:(%d) num:(%d) [%2d,%2d] -> [%2d,%2d]\n", same, im->number, im->act, im->pas,
                  act, pas);
    if (n == 0) {
        im->number = -1;
        return;
    }
    im->pad2 = im->number;
    if (func_00181C08(0) && im->kind)
        im->number = func_free_01F39CB8(act, pas, next);
    else
        im->number = func_free_01F39770(act, pas, next, n);
    if (!same) {
        t = im->act;
        im->act = im->pas;
        im->pas = t;
    }
}

void func_free_01F39738(Im *im)
{
    if (im->number >= 2)
        func_free_01F3B170(im, 2);
}

int func_free_01F39770(int cid, int other, ImNext *next, int n)
{
    int number;

    if (D_free_01F82CF8 && cid == func_00159D20())
        number = func_free_01F39800(cid, other, next, n);
    else
        number = fc_im_itemsel_npc(cid, other, next, n);
    return number;
}

/* The player chooses. */
int func_free_01F39800(int cid, int other, ImNext *next, int n)
{
    char buf[48];
    int i, sel;

    func_00161070();
    for (i = 0; i < 4; i++) {
        if (next[i].number) {
            func_free_01F3AE30(next[i].number, other, buf);
            func_00161178(i, buf);
        }
    }
    sel = func_00161348();
    func_001614C8();
    if (sel < 0)
        return -1;
    return next[sel].number;
}

int fc_im_itemsel_npc(int cid, int other, ImNext *next, int n)
{
    unsigned int rate[4];
    PersonPick pick;
    AIEnv *aienv;
    int i, sel, number;

    if (n == 1)
        return next[0].number;
    for (i = 0; i < n; i++)
        rate[i] = next[i].arg * 2;
    number = -1;
    sel = func_0015F6B8(cid, other, rate, n, &pick);
    if (sel >= 0)
        number = next[sel].number;
    aienv = func_free_01F301E8(cid, __FUNCTION__);
    if (aienv)
        aienv->x1AB = pick.pid;
    return number;
}

/* Another event breaks in. */
void func_free_01F39968(Im *im)
{
    int t, kind, end;

    fcAIStateInterruptAccept(im->trd, im);
    if (im->pas) {
        kind = func_00168FD0(im->number)->kind;
        if (D_free_01F82D00[kind] && !fcAIStateTrapped(im->pas)) {
            t = im->pas;
            im->pas = im->act;
            im->act = t;
        }
    }
    im->number = im->x52;
    im->x52 = -1;
    if (im->trd == func_00159D20()) {
        func_free_01F3B300();
        im->kind |= 4;
#ifdef EVA2_DESKTOP
        if (im->number == 912)
            notice_deed(im->trd, DEED_INTERRUPTED);
#endif
    }
    func_00168B88(im);
    func_free_01F3B150(im);
    GM_NO_SIBCALL(end);
}

/* Whether anybody was in event number: since the last angel, ever and today. */
int func_free_01F39A30(int cid, unsigned int number)
{
    return number < 0x400 && D_00333A30.free.imscene[number] != 0;
}

int func_free_01F39A58(int cid, unsigned int number)
{
    return number < 0x400 && D_00333A30.free.imever[number] != 0;
}

int func_free_01F39A80(int cid, unsigned int number)
{
    return number < 0x400 && D_00333A30.free.imtoday[number] != 0;
}

void func_free_01F39AA8(int on)
{
    D_free_01F82CF8 = on;
}

int func_free_01F39AB8(void)
{
    return D_free_01F82CF8;
}

int func_free_01F39AC8(int other, ImNext *next, int n)
{
    return fc_im_itemsel_npc(other, 0, next, n);
}

/* The debug menus for person, part and event. */
int fcDebugChoose(int cid)
{
    AIEnv *aienv;
    int step = 1;
    int number = 1;
    int part = 0;
    int pas = 0;
    int cancel = 0;

    fcAIStateNPCPauseStart();
    func_free_01F31688(0);
    do {
        switch (step) {
        case 1:
            pas = func_free_01F00E68();
            step = pas >= 0 ? 2 : 0;
            break;
        case 2:
            part = func_free_01F00F58();
            step = part >= 0 ? 3 : 1;
            break;
        case 3:
            number = func_free_01F00CA0();
            step = number >= 0 ? 4 : 2;
            break;
        case 4:
            step = -1;
            break;
        }
    } while (step > 0);
    if (step == 0) {
        number = 1;
        pas = 0;
        cancel = 1;
    }
    aienv = func_free_01F301E8(cid, __FUNCTION__);
    aienv->own.number = number;
    aienv->own.act = cid;
    aienv->own.pas = pas;
    if (part == 0)
        aienv->own.kind = 1;
    if (part == 1)
        aienv->own.kind = 2;
    if (part == 2)
        aienv->own.kind = 4;
    func_free_01F31218();
    return cancel;
}

void func_free_01F39C80(void *arg)
{
    if (D_00215804 & 0x400)
        func_00161558();
}

int func_free_01F39CB8(int cid, int other, ImNext *next)
{
    char buf[48];
    int i, sel, task, number;

    task = func_00145498(func_free_01F39C80, NULL);
    func_00161070();
    for (i = 0; i < 4; i++) {
        number = next[i].number;
        if (number) {
            func_free_01F3AAF0(number, other, buf);
            func_00161178(i, buf);
        }
    }
#ifdef EVA2_DESKTOP
    DESKTOP_BACK(CHOICE_LEAVE);
#endif
    sel = func_00161348();
    func_001614C8();
    func_00145530(task);
    if (sel >= 0)
        number = next[sel].number;
    else
        number = -1;
    return number;
}

/* Event 0 with the debug menus: choose and play the next one. */
void func_free_01F39D88(Im *im)
{
    int (*choose)(int cid);
    int cid = im->act;
    int ret, act, pas, number, kind;

    if (D_00215804 & 0x80) {
        if (cid == func_00159D20())
            choose = fcDebugChoose;
        else
            choose = func_free_01F34B30;
    } else {
        choose = func_free_01F34B30;
        if (D_free_01F82CF8 && cid == func_00159D20())
            choose = fcAIPlayerActsel;
    }
    ret = choose(cid);
    hhTaskTrans();
    if (ret) {
        im->number = -1;
        return;
    }
    if (im->number == -1)
        return;
    if (func_free_01F31E88(im->number)) {
        fcAIStateInterrupt(cid, im->pas, im->number);
        im->number = -1;
        return;
    }
    pas = im->pas;
    act = im->act;
    number = im->number;
    kind = im->kind;
    if (pas) {
        func_001433A8("%d に対してトラップをしかけます。\n", pas);
        ret = fcAIStateTrap(im->pas, im);
        if (ret)
            func_001433A8("%d に対してのトラップが失敗しました。\n", im->pas);
    }
    if (!ret) {
        func_001433A8("fcIMFlowExec(%d,%d,%d)\n", act, pas, number);
        switch (kind) {
        case 0:
            fcIMFlowExec(act, pas, number);
            break;
        case 1:
            fcIMFlowExec(act, pas, number);
            break;
        default:
            fcIMFlowExec(pas, act, number);
            break;
        }
    }
    im->number = -1;
}
