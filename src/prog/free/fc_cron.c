#include "common.h"
#include "free.h"
#include "shell.h"
#include "gmgame.h"

/* fc_cron.c: what happens by the clock, and the next angel. */
struct CronAngel {
    int uid;                        /* the angel that comes */
    int kind;
};

extern struct Cron {
    CronAngel angel;
    int state;                      /* 1: it has been announced */
} D_free_01FD2BB0;

/* Sets when the next angel comes: sooner the more people have nothing to do and the better
 * the player is known. */
void func_free_01F37D10(void)
{
    GmDate d;
    int i, n, rate, now, t;

    for (i = CP_SHINJI, n = 0; i < CP_MAX; i++) {
        if (func_00167FA0(i))
            n++;
    }
    rate = func_0014FBD0(func_00152BC8(func_00159D20()), 1, 96);
    now = func_0015ABD0();
    t = now + (int)((float)(n * 960) / sqrtf((float)rate));
    D_00333A30.body.angel_time = t;
    func_0015ACB0(&d, t);
    {
        int days = D_00333A30.body.angel_time / 1440 - now / 1440;

        D_00333A30.body.angel_min = d.min;
        D_00333A30.body.angel_hour = d.hour;
        D_00333A30.body.angel_days = days;
    }
    func_001433A8("使徒は %d 日後の %02d:%02d に出現する予定です。\n",
                  D_00333A30.body.angel_days, D_00333A30.body.angel_hour, D_00333A30.body.angel_min);
}

void func_free_01F37E80(void)
{
    int i, end;

    func_001BD148(&D_free_01FD2BB0, 0, sizeof(D_free_01FD2BB0));
    func_0015B198(func_free_01F38680, 60, 0, 0x1000);
    func_0015B198(func_free_01F38500, 10, 0, 0x1000);
    func_0015B198(func_free_01F38550, 20, 0, 0x1000);
    func_0015B198(func_free_01F38A18, 1440, 0, 0x4000);
    func_0015B198(func_free_01F38668, 60, 0, 0x1000);
    func_0015B198(func_0015D018, 60, 0, 0x1000);
    func_0015B198(func_free_01F38CA0, 10, 0, 0x1000);
    func_0015B198(func_free_01F389C8, 480, 0, 0x1000);
    fc_cron_oneminute_update();
    if (!D_00333A30.body.started) {
        func_00164C18(0xB23, 1);
        func_00164C18(0xB25, 1);
        func_0015CB08(func_0015CAD8());
        D_00333A30.body.event_min = 0;
        D_00333A30.body.next_angel = 0;
        D_00333A30.body.started = 1;
        func_free_01F37D10();
        func_001BD148(D_00333A30.body.imscene, 0, sizeof(D_00333A30.body.imscene));
        func_001BD148(D_00333A30.body.imtoday, 0, sizeof(D_00333A30.body.imtoday));
        func_free_01F3DA10();
        func_free_01F3DA50();
        func_free_01F38130();
        for (i = CP_SHINJI; i < CP_MAX; i++) {
            if (func_00166B80(i) == 2 && func_00166BC8(i) == 2) {
                func_00166BA0(i, 1);
                func_00166BE8(i, 0);
            }
        }
    }
    func_0015B198(fc_cron_oneminute_update, 1, 0, 0x1000);
    func_0015B198(func_free_01F38728, 1, 0, 0x1000);
    func_0015B198(func_free_01F38BF0, 1440, 480, 0x1000);
    func_0015B198(func_free_01F40158, 1, 0, 0x1000);
    GM_NO_SIBCALL(end);
}

void func_free_01F380F8(void)
{
    func_0015B2B0(0x1000);
    func_0015B2B0(0x4000);
    func_001BD148(&D_free_01FD2BB0, 0, sizeof(D_free_01FD2BB0));
}

/* The player wakes up in hospital: the days until they may leave go by. */
void func_free_01F38130(void)
{
    CronAngel angel;
    int rest;

    if (!func_00166C40(func_00159D20()))
        return;
    rest = func_free_01F38BC0();
    while (rest > 1440) {
        rest -= 1440;
        func_0015AB40(1440);
        if (!func_00166C40(func_00159D20())) {
            fc_cron_on_init_hospital_leave();
            func_free_01F43E50(func_00159D20(), func_00152E90(func_00159D20()));
            return;
        }
    }
    while (func_00166C40(func_00159D20())) {
        if (func_free_01F388C8(&angel)) {
            func_free_01F1E5D8(angel.uid, angel.kind);
            func_free_01F1E580(3);
            func_0017AD10();
            func_free_01F75EF8();
            func_free_01F1FBE0();
            return;
        }
        func_0015AB40(1440);
    }
    fc_cron_on_init_hospital_leave();
    func_free_01F43E50(func_00159D20(), func_00152E90(func_00159D20()));
    func_free_01F37D10();
}

void fc_cron_on_init_hospital_leave(void)
{
    char buf[32];
    int sprite;

    func_001BE248(buf, "%sが退院できました。", func_001697A8(func_00159D20()));
    func_001433A8("%s\n", buf);
    sprite = func_0014B898("im/im066000.zpt", 0, 0, 0x34);
    func_0014B410(sprite);
    func_00169BE0(__FUNCTION__, 4, 48);
    func_00161CF8(0, buf);
    func_00169C48(4, 48);
    func_0014B988(sprite);
    func_00166BA0(func_00159D20(), 1);
    func_00166BE8(func_00159D20(), 0);
    func_00166F48(func_00159D20());
}

void fc_cron_oneminute_update(void)
{
    AIEnv *aienv;
    int i, rate, rest776, rest777, end;

    if (fcAIStateActionGet(func_00159D20()) == 1)
        func_00152ED8(func_00159D20());
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        aienv = func_free_01F301E8(i, __FUNCTION__);
        if (aienv->ignore > 0)
            aienv->ignore--;
        if (aienv->nearmiss > 0 && fcAIStateActionGet(i) == 1)
            aienv->nearmiss--;
        if (aienv->reentry > 0)
            aienv->reentry--;
        rate = func_00152BC8(i);
        aienv->x11E++;
        if (rate < func_free_01F401F8())
            aienv->x11E = 0;
        rest776 = fcAIStateIM0776IntervalGet(i);
        if (rest776 > 0)
            fcAIStateIM0776IntervalSet(i, rest776 - 1);
        rest777 = fcAIStateIM0777IntervalGet(i);
        if (rest777 > 0)
            fcAIStateIM0777IntervalSet(i, rest777 - 1);
    }
    if (func_00152BC8(CP_RITSUKO) >= 75 - func_0015C948())
        func_00164C18(0xB22, 1);
    fc_cron_satis_update(1);
    fc_cron_satis_update(2);
    fc_cron_satis_update(3);
    fc_cron_satis_update(4);
    fc_cron_satis_update(5);
    GM_NO_SIBCALL(end);
}

void func_free_01F38500(void)
{
    int i;

    if (D_001D3914 == 5)
        return;
    for (i = CP_SHINJI; i < CP_MAX; i++)
        func_001581A0(i);
}

void func_free_01F38550(void)
{
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (func_00166B80(i) == 1)
            func_00157B68(i);
    }
}

/* Desire k of everybody grows by one each time its own interval has passed. */
void fc_cron_satis_update(int k)
{
    AIEnv *aienv;
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        aienv = func_free_01F301E8(i, __FUNCTION__);
        if (aienv->interval[k]) {
            aienv->elapsed[k]++;
            if (aienv->elapsed[k] >= aienv->interval[k]) {
                func_001803D8(i, k, 1);
                aienv->elapsed[k] = 0;
            }
        }
    }
}

void func_free_01F38668(void)
{
    func_free_01F1F4F8();
}

void func_free_01F38680(void)
{
    func_free_01F38698();
}

int func_free_01F38698(void)
{
    if (func_0015AFE0() == 8)
        func_free_01F413F0();
}

/* Half of the people are away: the day is over early. */
int func_free_01F386C8(void)
{
    int i, n;

    if (func_00164CA0(0xB21))
        return 0;
    for (n = 0, i = CP_SHINJI; i < CP_MAX; i++) {
        if (func_00167FB8(i))
            n++;
    }
    return n >= 8;
}

void func_free_01F38728(void)
{
    if (D_free_01FD2BB0.state == 0 && func_0015ABD0() >= D_00333A30.body.angel_time
        && !func_00164CA0(0xA17) && func_00167EE0() != 10) {
        if (func_free_01F386C8()) {
            func_free_01F1F4D0(10);
            return;
        }
        func_free_01F387B0();
    }
}

/* Announces the next angel; without one the game ends. */
int func_free_01F387B0(void)
{
    if (D_free_01FD2BB0.state)
        return 1;
    if (func_free_01F388C8(&D_free_01FD2BB0.angel)) {
        D_free_01FD2BB0.state = 1;
        func_free_01F40A40(func_free_01F38820, 0);
        return 1;
    }
    func_free_01F1F4D0(10);
    return 0;
}

void func_free_01F38820(void)
{
    int uid;

    if (func_00164CA0(0xA17))
        return;
    uid = func_free_01F3EB58();
    if (uid) {
        D_free_01FD2BB0.angel.uid = uid;
        D_free_01FD2BB0.angel.kind = 0;
    }
    func_free_01F3D808();
    func_free_01F747F0();
    fcIMFlowExecWithScriptBackup(func_00159D20(), 0, 0xFD);
    func_free_01F40BC0();
    func_free_01F1E5D8(D_free_01FD2BB0.angel.uid, D_free_01FD2BB0.angel.kind);
    func_free_01F1E580(3);
    hhTaskTrans();
}

int func_free_01F38948(CronAngel *angel);
int func_free_01F38988(CronAngel *angel);

static int (*D_free_01F81D58[])(CronAngel *angel) = {func_free_01F38948, func_free_01F38988};

/* Which angel comes next. */
int func_free_01F388C8(CronAngel *angel)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (D_free_01F81D58[i](angel)) {
            func_001433A8("使徒 %d がエントリーされました。\n", angel->uid);
            return 1;
        }
    }
    return 0;
}

int func_free_01F38948(CronAngel *angel)
{
    int uid = func_0017AD40();

    if (!uid)
        return 0;
    angel->uid = uid;
    angel->kind = func_0017AD88();
    return 1;
}

int func_free_01F38988(CronAngel *angel)
{
    int uid = func_free_01F3EA50();

    if (!uid)
        return 0;
    angel->uid = uid;
    angel->kind = 0;
    return 1;
}

void func_free_01F389C8(void)
{
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (func_00166B80(i) == 1)
            func_00157B18(i);
    }
}

/* Midnight. */
void func_free_01F38A18(void)
{
    int i, days, end;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (func_00166B80(i) == 1)
            func_00157B90(i);
        func_001675F8(i);
        func_free_01F408D0(i);
        if (func_00166C40(i)) {
            days = func_00166DF0(i) - 1;
            if (days < 0)
                days = 0;
            func_00166E10(i, days);
            if (days == 0) {
                func_00166BA0(i, 1);
                func_00166BE8(i, 0);
                func_00166F48(i);
                func_00180330(i, 1, 100);
                func_00180330(i, 2, 100);
                func_00180330(i, 3, 100);
                func_00180330(i, 4, 100);
                func_00180330(i, 5, 100);
            }
        }
        if (i != CP_PENPEN && func_00166B80(i) == 2 && func_00166BC8(i) == 2) {
            func_00166BA0(i, 1);
            func_00166BE8(i, 0);
        }
    }
    func_001BD148(D_00333A30.body.imtoday, 0, sizeof(D_00333A30.body.imtoday));
    func_00164C18(0xA19, 0);
    GM_NO_SIBCALL(end);
}

int func_free_01F38B90(void)
{
    return D_00333A30.body.angel_days;
}

int func_free_01F38BA0(void)
{
    return D_00333A30.body.angel_hour;
}

int func_free_01F38BB0(void)
{
    return D_00333A30.body.angel_time;
}

/* The minutes left. */
int func_free_01F38BC0(void)
{
    return func_free_01F38BB0() - func_0015ABD0();
}

void func_free_01F38BF0(void)
{
    int end;

    func_free_01F40A40(fc_cron_school_delay, 1);
    GM_NO_SIBCALL(end);
}

/* The player is taken to school late. */
int fc_cron_school_delay(void)
{
    unsigned int min = func_0015AF80();

    if (min >= 480 && min < 900) {
        if (func_free_01F4D128(func_00159D20()) == 21) {
            func_00169C48(0x5F, 20);
            func_free_01F749A0();
            func_free_01F401D8(func_00159D20());
            func_free_01F74968();
            func_00169BE0(__FUNCTION__, 0x5F, 20);
        }
    }
}

/* What people have been given sinks in, a little at a time. */
void func_free_01F38CA0(void)
{
    static int limit[6] = {0, 100, 100, 20, 5, 100};
    int i, k, rest, n;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        for (k = 1; k < 6; k++) {
            n = func_00180428(i, k);
            if (n > 0) {
                rest = n;
                if (limit[k] < n)
                    n = limit[k];
                func_001803D8(i, k, n);
                func_00180458(i, k, rest - n);
            }
        }
    }
}

int func_free_01F38D60(void)
{
    return D_free_01FD2BB0.state;
}

/* Which of the two last angels it is. */
int func_free_01F38D70(void)
{
    switch (D_free_01FD2BB0.angel.kind) {
    case 5:
        return 1;
    case 6:
        return 2;
    default:
        return 0;
    }
}
