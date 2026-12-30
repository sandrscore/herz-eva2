#include "common.h"
#include "im.h"
#include "gmgame.h"
#include "fcevent.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* Runs the scripted events (*.EVS). */

/* What the event player is told (main game, evseq.c). */
struct Event {
    int type;
    int id;
    int unk8;
    void (**func)();                /* +0x0C what a script may call */
    int unk10[7];
    int room;                       /* +0x2C */
    int unk30[17];
};

/* What a script asks for when it ends. */
struct EvResult {
    int kind;
    short id;
    short sub;
    int unk8[5];
};

/* The flags that conditions name by number. */
int D_free_01F85D08[] = {
    0, 0xA00, 0xA02, 0xA03, 0xA04, 0xA05, 0xA06, 0xA07, 0xA08, 0, 0xA0D
};

static void (*functions[20])() = {
    0, 0, 0, 0, 0, 0, 0,
    (void (*)())func_free_01F710B8, (void (*)())func_free_01F3E7B0, (void (*)())func_free_01F3EB48, (void (*)())func_free_01F42CC0, 0,
    (void (*)())func_free_01F40530, (void (*)())func_free_01F40580
};

static int func_free_01F3DE10(EventEntry *entry);
static int func_free_01F3DE18(EventEntry *entry);
static int func_free_01F3DEA0(EventEntry *entry);

static int (*conditions[])(EventEntry *) = { func_free_01F3DE10, func_free_01F3DE18, func_free_01F3DEA0 };

extern EventEntry *D_free_01FD3440;         /* the table */
extern int D_free_01FD3444;                 /* an event is running */

#define GAME D_00333A30.free

void func_free_01F3D9A0(void)
{
    EventEntry *entry;

    D_free_01FD3440 = func_free_01F6D7F8();
    for (entry = D_free_01FD3440; entry->number; entry++)
        ;
    D_free_01FD3444 = 0;
}

void func_free_01F3DA08(void)
{
}

void func_free_01F3DA10(void)
{
    int i;

    for (i = 0; i < 3; i++)
        GAME.entry[i] = 0;
}

void func_free_01F3DA50(void)
{
    func_0017AF98(GAME.entry);
    func_free_01F3DA70();
}

int func_free_01F3DA70(void)
{
    if (!func_0017AE18(1))
        func_free_01F3DAA0();
}

/* Picks up to three events for the day, all with the same chance. */
void func_free_01F3DAA0(void)
{
    EventEntry *entry;
    int i;
    int n = 0;

    for (i = 0; i < 3; i++) {
        if (GAME.entry[i])
            GAME.entry[n++] = GAME.entry[i];
    }
    for (entry = D_free_01FD3440; entry->number; entry++) {
        if (func_free_01F3DBC0(entry)) {
            n++;
            if (n <= 3)
                GAME.entry[n - 1] = entry->number;
            else if (func_0010CC00(n) >= n - 3)
                GAME.entry[func_0010CC00(3)] = entry->number;
        }
    }
}

/* Is it an event for today? */
int func_free_01F3DBC0(EventEntry *entry)
{
    int angels;

    if (entry->day == 0)
        return 0;
    angels = func_00167EE0();
    if (entry->day != angels)
        return 0;
    return func_free_01F3DC18(entry);
}

/* Can it happen? */
int func_free_01F3DC18(EventEntry *entry)
{
    int i;
    int need, n;

    if (func_001655D8(entry->number))
        return 0;
    for (i = 0; i < 2; i++) {
        if (entry->need[i] && !func_001655D8(entry->need[i]))
            return 0;
    }
    if (func_0015CB38() < entry->hour)
        return 0;
    if (entry->ino && !func_00166868(func_00159D20(), entry->ino))
        return 0;
    need = 0;
    n = 0;
    for (i = 0; i < 2; i++) {
        if (D_free_01F85D08[entry->flag[i]]) {
            need++;
            if (func_00164CA0(D_free_01F85D08[entry->flag[i]]))
                n++;
        }
    }
    if (entry->any & 1)
        need = 1;
    if (n < need)
        return 0;
    for (i = 0; i < 2; i++) {
        int cid = entry->alive[i];

        if (cid && func_00166B80(cid) != 1)
            return 0;
    }
    if (entry->unit && !func_0015CFF0(entry->unit))
        return 0;
    if (entry->angel && !func_00165630(entry->angel))
        return 0;
    if (entry->cond < 3 && !conditions[entry->cond](entry))
        return 0;
    return 1;
}

static int func_free_01F3DE10(EventEntry *entry)
{
    return 1;
}

/* A pilot is here. */
static int func_free_01F3DE18(EventEntry *entry)
{
    static int pilots[4] = { CP_SHINJI, CP_ASUKA, CP_REI, CP_TOJI };
    int i;

    for (i = 0; i < 4; i++) {
        int cid = pilots[i];

        if (func_00167FF0(cid) && func_001680F8(cid))
            return 1;
    }
    return 0;
}

/* A pilot is here, with a usable unit. */
static int func_free_01F3DEA0(EventEntry *entry)
{
    static int pilots[4] = { CP_SHINJI, CP_ASUKA, CP_REI, CP_KAWORU };
    int i;

    for (i = 0; i < 4; i++) {
        int cid = pilots[i];

        if (func_00167FF0(cid) && func_001680F8(cid) && func_0015CFF0(func_0015CD38(cid)))
            return 1;
    }
    return 0;
}

int func_free_01F3DF40(int number)
{
    return func_free_01F3DBC0(func_free_01F3E768(number));
}

int func_free_01F3DF60(int number)
{
    return func_free_01F3DC18(func_free_01F3E768(number));
}

/* Today's events. */
int func_free_01F3DF80(int *list, int max)
{
    int i;
    int n = 0;

    for (i = 0; i < 3; i++) {
        if (GAME.entry[i]) {
            list[n++] = GAME.entry[i];
            if (n >= max)
                break;
        }
    }
    return n;
}

int func_free_01F3E010(int place)
{
    EventCall call;

    call.place = place;
    call.fade = 0;
    call.follow = 0;
    return func_free_01F3E038(&call);
}

/* Runs an event of a place, if there is one. */
int func_free_01F3E038(EventCall *call)
{
    int r = 0;
    EventEntry *entry;

    D_free_01FD3444 = 1;
    entry = func_free_01F3E110(call);
    if (entry) {
        func_free_01F3E248(call, entry);
        r = 1;
    }
    D_free_01FD3444 = 0;
    return r;
}

void func_free_01F3E098(int number)
{
    EventCall call;
    EventEntry *entry = func_free_01F3E768(number);

    if (entry == 0) {
        func_001433A8("%d なるイベントはエントリーにはございません。\n", number);
        return;
    }
    D_free_01FD3444 = 1;
    call.place = 0;
    call.fade = 0;
    call.follow = 1;
    func_free_01F3E248(&call, entry);
    D_free_01FD3444 = 0;
}

EventEntry *func_free_01F3E110(EventCall *call)
{
    EventEntry *found = 0;
    EventEntry *entry;
    int i;

    func_0015ABD0();
    for (entry = D_free_01FD3440; entry->number; entry++) {
        if (entry->day == 0 && entry->place == call->place && func_free_01F3DC18(entry)) {
            found = entry;
            break;
        }
    }
    if (!found) {
        int pick = -1;
        int n = 0;

        for (i = 0; i < 3; i++) {
            if (GAME.entry[i] && call->place == func_free_01F3E768(GAME.entry[i])->place) {
                n++;
                if (func_0010CC00(n) == 0)
                    pick = i;
            }
        }
        if (pick >= 0) {
            found = func_free_01F3E768(GAME.entry[pick]);
            GAME.entry[pick] = 0;
        }
    }
    return found;
}

int func_free_01F3E248(EventCall *call, EventEntry *entry)
{
    if (func_free_01F3DC18(entry)) {
        int start, min;

        func_free_01F58178(0);
        if (call->fade)
            func_00138648(0x5F, 20);
        func_001655F0(entry->number);
        if (entry->ino) {
            int sno = func_001668D0(func_00159D20(), entry->ino);

            if (sno != -1)
                func_00165EC8(func_00159D20(), sno);
        }
        start = func_0015ABD0();
        func_free_01F3E398(0, entry->number, call->follow);
        min = func_0015ABD0() - start;
        GAME.event_min += min;
        func_001433A8("イベントで経過した %d 分を、フリーモード経過分数から控除します。(合計 %d 分)\n",
                      min, GAME.event_min);
        func_free_01F3E948(call, entry);
#ifdef EVA2_DESKTOP
        notice_trip(entry->ino);
#endif
        func_free_01F58178(1);
    }
}

int func_free_01F3E370(int number)
{
    int end;

    func_free_01F3E398(7, number, 0);
    GM_NO_SIBCALL(end);
}

int func_free_01F3E398(int type, int number, int follow)
{
    Event ev;
    EvResult res;
    int moved = 0;
    int pause = func_0015AAE0();
    int bgm, map;

    func_0015AAD0(1);
    func_001BD148(&ev, 0, sizeof(ev));
    func_001BD148(&res, 0, sizeof(res));
    ev.type = type;
    ev.id = number;
    ev.func = functions;
    ev.room = func_0017AE78() + 3;
    bgm = func_free_01F410A8();
    func_free_01F58178(0);
    map = func_free_01F4D128(func_00159D20());
    hhTaskTrans();
    func_0016FDE8(&ev, &res);
    if (follow && map != func_free_01F4D128(func_00159D20())) {
        moved = 1;
        func_free_01F43598(func_free_01F4D128(func_00159D20()));
    }
    func_free_01F58178(1);
    switch (res.kind) {
    case 2:
        if (res.id == 0x1A) {
            func_free_01F302F8();
        } else if (res.id == 0x1E) {
            func_free_01F1E6F8();
            func_free_01F1E580(5);
        } else {
            func_free_01F1E5D8(res.id, res.sub);
            func_free_01F1E580(3);
        }
        break;
    case 14:
        if (func_00164CA0(0xA17))
            func_free_01F30440(0, (EvEnd *)&ev, &res);
        break;
    case 3:
        if (func_00164CA0(0xA17))
            func_free_01F30438();
        break;
    case 13:
        if (func_00164CA0(0xA17))
            func_free_01F30440(1, (EvEnd *)&ev, &res);
        else if (func_00180038((EvEnd *)&ev, &res))
            func_free_01F1E580(4);
        break;
    case 12:
        if (func_00180038((EvEnd *)&ev, &res))
            func_free_01F1E580(4);
        break;
    }
    hhTaskTrans();
    if (!moved)
        func_free_01F40D00(bgm);
    func_0015AAD0(pause);
}

int func_free_01F3E5F8(void)
{
    return D_free_01FD3444;
}

int func_free_01F3E608(int number)
{
    EventEntry *entry = func_free_01F3E768(number);

    if (entry == 0)
        return 0;
    return entry->talk;
}

/* Number of events for a day (-1: any). */
int func_free_01F3E630(int day)
{
    EventEntry *entry;
    int n = 0;

    for (entry = D_free_01FD3440; entry->number; entry++) {
        if (day < 0 || entry->day == day)
            n++;
    }
    return n;
}

/* Those that have not been. */
int func_free_01F3E680(int day)
{
    EventEntry *entry;
    int n = 0;

    for (entry = D_free_01FD3440; entry->number; entry++) {
        if (day < 0 || entry->day == day) {
            if (!func_001655D8(entry->number))
                n++;
        }
    }
    return n;
}

int func_free_01F3E708(int *list, int max)
{
    EventEntry *entry;
    int n = 0;

    for (entry = D_free_01FD3440; entry->number; entry++) {
        list[n++] = entry->number;
        if (n >= max)
            break;
    }
    return n;
}

EventEntry *func_free_01F3E768(int number)
{
    EventEntry *entry;

    for (entry = D_free_01FD3440; entry->number; entry++) {
        if (entry->number == number)
            return entry;
    }
    return 0;
}

/* Called by a script: takes a person to another map. */
int func_free_01F3E7B0(int cid, int map)
{
    void (*change)(int cid, int map) = func_free_01F4F098;
    Vec4 pos;

    func_001433A8("fcEventCharaMapChange(%d,%d)\n", cid, map);
    func_free_01F3C5F8(cid);
    fcAIStateModeSet(cid, 0);
    fmCharaDisp(cid, 1);
    fmCharaMoveAbort(cid);
    if (cid != func_00159D20())
        fcAIStateAbort(cid);
    fmCharaHitcheckExtentionReset(cid);
    if (func_free_01F4D128(cid) != map) {
        switch (func_free_01F4D128(cid)) {
        case 2:
            func_free_01F4F098(cid, 1);
            break;
        case 0x13:
            func_free_01F4F098(cid, 0x14);
            break;
        }
        if (func_free_01F4D128(cid) != map)
            change(cid, map);
    }
    if (map == 0x15) {
        func_free_01F0D158(cid);
    } else {
        static ZoneFilter player = { { 1, 1, 1, 0 }, 0 };
        static ZoneFilter others = { { 0, 1, 1, 0 }, 0 };
        ZoneFilter *filter = cid == func_00159D20() ? &player : &others;

        func_free_01F415E8(func_free_01F4D128(cid), &pos, filter);
        fmCharaPosSet(cid, &pos);
        fmCharaRotSet(cid, 0);
    }
    if (cid == func_00159D20())
        func_free_01F5A4D8();
}

/* After an event. */
void func_free_01F3E948(EventCall *call, EventEntry *entry)
{
    switch (entry->number) {
    case 3:
        func_free_01F3E988();
        break;
    case 0x1D:
        func_free_01F3E9D0();
        break;
    }
}

void func_free_01F3E988(void)
{
    if (func_0015C928() == 1) {
        func_001677E8(CP_SHINJI, CP_ASUKA, 1);
        func_001677E8(CP_ASUKA, CP_SHINJI, 1);
    }
    func_free_01F3DA10();
}

void func_free_01F3E9D0(void)
{
    func_free_01F3DA10();
}
