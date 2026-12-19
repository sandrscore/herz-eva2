#include "common.h"
#include "free.h"
#include "shell.h"

/* fcyroul.c: 使徒来襲. The angel comes: warnings every few minutes, then the battle. */
extern struct {
    int on;
    int start;                      /* minutes */
} D_free_01FD2168;

typedef struct Warning {
    void (*func)(void);
    int at;                         /* minutes after the start */
} Warning;

static Warning D_free_01F81350[5] = {
    { func_free_01F30540, 60 }, { func_free_01F30578, 90 }, { func_free_01F305B0, 120 }, { func_free_01F305E8, 150 }, { func_free_01F30620, 180 }
};
static int D_free_01F81378[2] = { 2, 4 };   /* the mode after */

#define FAIL(line) func_001051D0("fcyroul.c", line, "0")

void func_free_01F302C8(void)
{
    func_001BD148(&D_free_01FD2168, 0, sizeof(D_free_01FD2168));
}

void func_free_01F302F0(void)
{
}

void func_free_01F302F8(void)
{
    int i, cid;

    if (!func_00164CA0(0xA17)) {
        FAIL(81);
        return;
    }
    if (D_free_01FD2168.on) {
        FAIL(87);
        return;
    }
    D_free_01FD2168.start = func_0015ABD0();
    for (i = 0; i < 5; i++)
        func_0015B208(D_free_01F81350[i].func, D_free_01FD2168.start + D_free_01F81350[i].at, 0x2000);
    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        fcAIStateModeSet(cid, 0);
        if (cid != func_00159D20())
            fcAIStateAbort(cid);
    }
    D_free_01FD2168.on = 1;
}

void func_free_01F30438(void)
{
}

#ifdef NON_MATCHING /* the constant 4 shared by the test and the call, block order */
void func_free_01F30440(int how, EvEnd *end, EvResult *res)
{
    if (!D_free_01FD2168.on) {
        FAIL(154);
        return;
    }
    func_free_01F58178(0);
    D_free_01FD2168.on = 0;
    func_00164C18(0xA17, 0);
    if (D_free_01F81378[how] == 4)
        func_00180038(end, res);
    else if (D_free_01F81378[how] == 2)
        func_free_01F410F8(4);
    func_free_01F1E580(D_free_01F81378[how]);
    do { hhTaskTrans(); } while (0);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fcyroul", func_free_01F30440);
#endif

void func_free_01F30540(void)
{
    func_free_01F40A40(func_free_01F30560, 0);
}

void func_free_01F30560(void)
{
    func_free_01F30658(0x4D);
}

void func_free_01F30578(void)
{
    func_free_01F40A40(func_free_01F30598, 0);
}

void func_free_01F30598(void)
{
    func_free_01F30658(0x4E);
}

void func_free_01F305B0(void)
{
    func_free_01F40A40(func_free_01F305D0, 0);
}

void func_free_01F305D0(void)
{
    func_free_01F30658(0x4F);
}

void func_free_01F305E8(void)
{
    func_free_01F40A40(func_free_01F30608, 0);
}

void func_free_01F30608(void)
{
    func_free_01F30658(0x50);
}

void func_free_01F30620(void)
{
    func_free_01F40A40(func_free_01F30640, 0);
}

void func_free_01F30640(void)
{
    func_free_01F30658(0x51);
}

/* Everybody stops for the event. */
void func_free_01F30658(int event)
{
    int locked = func_0015AAE0();

    func_free_01F755E0();
    func_free_01F74AF8();
    func_free_01F755D0(0);
    func_free_01F74AE8(0);
    func_0015AAD0(1);
    fcAIStateNPCPauseStart();
    func_free_01F748D0();
    if (func_free_01F62730(func_00159D20()))
        fvCharaDisperse(func_00159D20());
    func_free_01F3E098(event);
    func_free_01F31218();
    func_0015AAD0(locked);
    GM_NO_SIBCALL(event);
}

/* When it started, or 0. */
int func_free_01F30700(void)
{
    int start = 0;

    if (D_free_01FD2168.on)
        start = D_free_01FD2168.start;
    return start;
}
