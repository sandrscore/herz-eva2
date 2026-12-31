/* Game side: what the Extras page does (cheats.h). Nearly all of it is in the developers' own debug menus, and done the same way here. */
#include "cheats.h"
#include "common.h"
#include "desktop_notice.h"
#include "../../src/prog/free/shell.h"
#include "../../src/prog/free/gmgame.h"
#include "../../src/prog/free/spim.h"

enum { FREE_ROAM = 2, BATTLE = 3, CHEATED = 0x1FFF, NEEDS = 5 };        /* CHEATED: the last of the story's switches, which the game never uses */

struct Chara { char pad[0x23C]; Mem *mem; };

extern int D_001DC368;                                          /* the battle's debug switches */
extern int D_00317BE8;                                          /* mode */
extern int D_free_01F7EE3C;                                     /* free roam has begun */
extern int D_free_01FB6210;                                     /* and goes on */
extern int func_00165FE8(int cid, int skill);                   /* what the items add */
extern void func_0015D338(int uid);
extern void func_0017C3F8(void);                                /* the player's settings */
extern void func_0017B058(int t);                               /* when the next Angel comes */
extern int func_0017B048(void);
extern void func_00112F48(HHCamera *self, float dist);           /* its zoom */
extern int func_00166C90(int cid);                              /* dead, or gone for good */
extern int func_0017F700(void);                                 /* a bit for each unlocked scenario */
extern int func_001595B0(unsigned int bits);                    /* the first of them */

static int showing;                                             /* this game is only there to show something */
static struct { Deed deed; int a, b, waits; } next;

static void cheated(void)
{
    if (!showing)
        func_00164C18(CHEATED, 1);
}

int cheat_used(void) { return func_00164CA0(CHEATED); }
int cheat_player(void) { return func_00159D20(); }
int cheat_bag(int who) { return func_00165C68(who); }

/* A.T. and opinions follow from what somebody remembers, so a cheat is one memory more, just strong enough. It is like those
 * the game itself makes in battles, without an event it belongs to. */
static const struct { unsigned char more, less; } kinds[] = {
    [CHEAT_AT] = {58, 59}, [CHEAT_FRIENDSHIP] = {19, 37}, [CHEAT_LOVE] = {3, 30}, [CHEAT_AFFECTION] = {32, 38},
};

static int felt(Cheat what, int who, int which)
{
    switch (what) {
    case CHEAT_AT: return func_00152BC8(who);
    case CHEAT_FRIENDSHIP: return func_00152C08(who, which) / 10;
    case CHEAT_LOVE: return func_00152C40(who, which) / 10;
    default: return func_00152C78(who, which) / 10;
    }
}

static int felt_with(Cheat what, int who, int which, Mem *m, int power)
{
    if (m)
        m->power = power;
    func_00152ED8(who), func_00153D80(who);
    return felt(what, who, which);
}

static Mem *cheat_memory(int who, int other, int kind)
{
    Mem *m = func_001596F8(who)->mem;
    int i, n = func_00158108(who);

    for (i = 0; i < n; i++)
        if (m[i].type && !m[i].tag && m[i].kind == kind && m[i].who == 1 << who && m[i].what == other)
            return &m[i];
    return NULL;
}

static void feel(Cheat what, int who, int which, int value)
{
    const int other = what == CHEAT_AT ? 0 : 1 << which, up = kinds[what].more, down = kinds[what].less;
    Mem *more = cheat_memory(who, other, up), *less = cheat_memory(who, other, down), *m;
    int now, low = 1, high = 65535;

    if (more)
        more->power = 1;
    now = felt_with(what, who, which, less, 1);
    if (now == value)
        return;
    m = value > now ? more : less;
    if (!m && !(m = func_001579A8(who, -1, 0, 1 << who, other, 0, value > now ? up : down, 1000)))
        return;
    while (low < high) {                        /* the weakest that is enough */
        const int half = (low + high) / 2, at = felt_with(what, who, which, m, half);

        if (value > now ? at >= value : at <= value)
            high = half;
        else
            low = half + 1;
    }
    felt_with(what, who, which, m, low);
}

int cheat_get(Cheat what, int who, int which)
{
    switch (what) {
    case CHEAT_MONEY: return func_001657F0(who);
    case CHEAT_SKILL: return func_00165A38(who, which);
    case CHEAT_SECRET: return func_00167140(who, which);
    case CHEAT_EVA:
        if (func_0015CFC8(who))
            return EVA_LOST;
        return func_0015CFF0(who) ? func_0015D170(who) * 100 / func_0015D150(who) : EVA_AWAY;
    case CHEAT_ANGEL: return func_00165630(who) != 0;
    case CHEAT_NEXT_ANGEL: return D_00333A30.free.next_angel;
    case CHEAT_ANGEL_HOURS: return func_0017B048() > func_0015ABD0() ? (func_0017B048() - func_0015ABD0()) / 60 : 0;
    case CHEAT_EPISODE: return func_0015C948();
    default: return felt(what, who, which);
    }
}

void cheat_set(Cheat what, int who, int which, int value)
{
    int at;

    cheated();
    switch (what) {
    case CHEAT_MONEY: func_00165810(who, value); break;
    case CHEAT_SECRET: func_00167170(who, which, value); break;
    case CHEAT_SKILL:
        value -= func_00165FE8(who, which);
        func_00165A88(who, which, value < 0 ? 0 : value > 99 ? 99 : value);
        break;
    case CHEAT_EVA:
        if (value == EVA_AWAY) {
            func_0015D338(who);
        } else if (value == EVA_LOST) {
            func_0015CF78(who);
        } else {
            func_0015CFA0(who);
            func_0015D190(who, (func_0015D150(who) * value + 99) / 100);
        }
        break;
    case CHEAT_ANGEL:
        if (value)
            func_00165670(who);
        else
            func_001656A8(who);
        break;
    case CHEAT_NEXT_ANGEL: D_00333A30.free.next_angel = value; break;
    case CHEAT_ANGEL_HOURS: func_0017B058(func_0015ABD0() + value * 60); break;
    case CHEAT_EPISODE: func_0015C958(value); break;
    default:
        at = func_00152BC8(who);
        feel(what, who, which, value);
        if (what != CHEAT_AT)
            feel(CHEAT_AT, who, 0, at);                         /* it follows from feelings, too */
        if (D_00317BE8 == FREE_ROAM)
            func_free_01F72F20(who, func_00152BC8(who));        /* the bar at the lower left */
        break;
    }
}

static char text[256];

static int look_text(Look what, int who, const Mem *m)
{
    int number;

    text[0] = 0;
    if (D_00317BE8 != FREE_ROAM || !D_free_01F7EE3C)
        return 0;
    if (what == LOOK_WHAT) {
        if (m->tag < 1000)
            func_free_01F3AAF0(m->tag, func_001595B0(m->what), text);
    } else {
        number = fcAIStateLastIMGet(who);
        if (number >= 0)
            func_free_01F3AC30(number, fcAIStateLastTargetGet(who), text);
    }
    return func_001BE7EC(text);
}

int cheat_letter(int at) { return (unsigned char)text[at]; }
int cheat_roams(void) { return D_00317BE8 == FREE_ROAM && D_free_01F7EE3C; }

int cheat_now(Now what)
{
    switch (what) {
    case NOW_SCENARIO: return func_0015C928();
    case NOW_SCENE: return notice_in_scene();
    case NOW_ANGEL: return D_00317BE8 == BATTLE ? notice_opponent() : 0;
    case NOW_EVA: return D_00317BE8 == BATTLE ? notice_eva() : 0;
    }
    return 0;
}

int cheat_look(Look what, int who, int which)
{
    int wishes[20];
    const Mem *m = &func_001596F8(who)->mem[which];

    switch (what) {
    case LOOK_PLACE: return func_00166C40(who) ? PLACE_HOSPITAL : func_00166C90(who) ? PLACE_GONE : func_00166B80(who) == 1 ? func_00152E90(who) : PLACE_AWAY;
    case LOOK_NEED: return func_00180300(who, which);
    case LOOK_WISH: func_00152D08(who, wishes); return wishes[which];
    case LOOK_MOOD: return func_00158250(who, which);
    case LOOK_KNOWS: return func_001682D0(who, which);
    case LOOK_NOW: return func_0015ABD0();
    case LOOK_MEMORIES: return func_00158108(who);
    case LOOK_WHEN: return m->type ? (int)m->time : -1;
    case LOOK_FROM: return m->who;
    case LOOK_TO: return m->what;
    case LOOK_WHERE: return m->sub;
    case LOOK_TAG: return m->tag;
    case LOOK_AT: return func_00159650(m->kind);
    case LOOK_FRIENDSHIP: return func_00159668(m->kind);
    case LOOK_LOVE: return func_00159680(m->kind);
    case LOOK_AFFECTION: return func_00159698(m->kind);
    default: return look_text(what, who, m);
    }
}

int cheat_can(Deed deed, int a)
{
    if (deed == DEED_ITEM || deed == DEED_FILL)
        return func_00165C68(a) < CHEAT_BAG;
    if (deed < DEED_WAITS)
        return 1;
    if (D_00317BE8 != FREE_ROAM || !D_free_01F7EE3C || !D_free_01FB6210 || showing || !func_free_01F4AEA0() || func_free_01F318B8())
        return 0;
    if (deed == DEED_SWITCH)
        return a != func_00159D20() && func_00166B80(a) == 1;
    return deed != DEED_GO || func_free_01F42CC0(a, func_00159D20());
}

void cheat_do(Deed deed, int a, int b)
{
    int i;

    if (deed >= DEED_WAITS) {
        next.deed = deed, next.a = a, next.b = b, next.waits = 1;
        return;
    }
    cheated();
    switch (deed) {
    case DEED_REST:
        for (i = 1; i <= NEEDS; i++) {
            func_00180330(a, i, 100);
            if (D_00317BE8 == FREE_ROAM && a == func_00159D20())
                func_free_01F73DC8(i, 100);
        }
        break;
    case DEED_ITEM: func_00165E08(a, b); break;
    case DEED_FILL:
        for (; func_00165C68(a) < CHEAT_BAG; b = b % CHEAT_ITEMS + 1)
            func_00165E08(a, b);
        break;
    case DEED_SECRETS:
        for (i = 1; i <= CHEAT_SECRETS; i++)
            func_00167170(a, i, 3);
        break;
    case DEED_NEW_EVAS: func_0015D5F8(); break;
    case DEED_NEW_WEAPONS: func_0015D5D0(); break;
    case DEED_DOGMA:
        for (i = 1; i <= CHEAT_PEOPLE; i++)
            func_001674D8(i, 1);
        break;
    case DEED_SCENARIOS:
        for (i = 1; i <= 11; i++)
            func_0017F710(i);
        break;
    default: break;
    }
}

static void go(int map)
{
    Vec4 pos;
    const int who = func_00159D20();

    if (func_free_01F43E30(who, map))           /* the room is full */
        return;
    func_free_01F415C8(map, &pos);
    fmCharaPosSet(who, &pos);
    func_00138580(100, 10);
    func_free_01F43598(map);
    func_00138648(100, 10);
}

static void open_places(void)
{
    SpIm *im;
    ThingKind *thing;

    for (im = func_free_01F6D818(); im->number; im++)
        im->act = im->psv = 0xFFFF;
    for (thing = func_free_01F6F3A8(); thing->map; thing++)
        thing->mask = 0xFFFF;
}

static int angle(float a) { return (int)(a * 32768.0f / 3.1415927f) & 0xFFFF; }

/* The developers' free camera, without its figures and with other controls (input.c) */
static void look_around(void)
{
    enum { STEEP = 0x3E00, FAR = 60 };
    const int icons = func_free_01F74AF8(), notes = func_free_01F755E0(), visible = func_free_01F597B0();
    HHObject *camera = func_free_01F5A680();
    float at[4], zoom, own_zoom, go[FLY_COUNT];
    int turn[4], i;
    Vec4 pos, start;

    if (!camera)
        return;
    func_free_01F5A480(&pos), start = pos;
    zoom = func_00112FF8((HHCamera *)camera);
    if (func_free_01F5A850(at, NULL))           /* as far as this camera can turn towards the player */
        turn[0] = angle(at[0]), turn[1] = angle(at[1]);
    else
        func_001218B0(camera, turn);
    turn[0] = (short)turn[0], turn[2] = turn[3] = 0;
    func_free_01F749A0();
    func_free_01F5A6B8(&pos, turn);
    camera = func_free_01F5A680();
    func_00112DA0((HHCamera *)camera, NULL);
    own_zoom = func_00112FF8((HHCamera *)camera), func_00112F48((HHCamera *)camera, zoom);
    while (!desktop_fly(go)) {
        const float s = func_001B51E8(turn[1] * 3.1415927f / 32768.0f), c = cosf(turn[1] * 3.1415927f / 32768.0f);
        float *const p = &pos.x, *const from = &start.x;

        turn[1] = (turn[1] - (int)go[FLY_TURN]) & 0xFFFF;
        turn[0] += (int)go[FLY_TILT];
        turn[0] = turn[0] < -STEEP ? -STEEP : turn[0] > STEEP ? STEEP : turn[0];
        pos.x += s * go[FLY_AHEAD] - c * go[FLY_ASIDE];
        pos.y += go[FLY_UP];
        pos.z += c * go[FLY_AHEAD] + s * go[FLY_ASIDE];
        for (i = 0; i < 3; i++)
            p[i] = p[i] < from[i] - FAR ? from[i] - FAR : p[i] > from[i] + FAR ? from[i] + FAR : p[i];
        func_free_01F5A428((GimmickPos *)&pos);
        hhObjectEulerSet(camera, turn[0], turn[1], 0);
        hhTaskTrans();
    }
    func_00112F48((HHCamera *)camera, own_zoom);
    func_free_01F59718(visible);
    func_free_01F74968();
    func_free_01F74AE8(icons), func_free_01F755D0(notes);
}

/* In the loop of the free roam, where the developers opened their menu */
int desktop_cheats_wait(void)
{
    int on = 1, flags = D_001D3910;

    if (!next.waits)
        return 1;
    next.waits = 0;
    if (!cheat_can(next.deed, next.a))
        return 1;
    if (next.deed != DEED_CAMERA)
        cheated();
    if (next.deed == DEED_MENU) {
        D_001D3910 |= 0x1000;
        on = func_free_01F202B0();
        D_001D3910 = flags;
        return on;
    }
    fcAIStateDebugPauseStart();
    hhTaskTrans();
    switch (next.deed) {
    case DEED_GO: go(next.a); break;
    case DEED_TIME: func_0015AB40(next.a); break;
    case DEED_CAMERA: look_around(); break;
    default: open_places(); break;
    }
    hhTaskTrans();
    func_free_01F316F0();
    return D_free_01FB6210;
}

/* In every step of the game */
void desktop_cheats_frame(void)
{
    static int fixed;
    const int on = desktop_cheats_on(), speed = desktop_clock_speed();

    D_001DC368 = (D_001DC368 & ~HOLD_ALL) | on;
    if (D_00317BE8 == BATTLE && on & ~HOLD_SCENES)
        cheated();
    if (D_00317BE8 == FREE_ROAM && speed) {
        if (func_0015AB90() != speed)
            func_0015ABA0(speed);
        cheated(), fixed = 1;
    } else if (fixed) {
        func_0017C3F8(), fixed = 0;
    }
}

/* What the title screen's program shows instead of the title (START_SHOW), as the developers' event menus did */
typedef struct Event {                          /* evseq.c */
    int type, id, x8;
    void *work;
    int partner, pilot, uid, x1C, x20, x24[2], place, x30, area, spot, x3C[3];
    int (*check)(int id);
    void (*after)(void);
    int x50[2], day_time, x5C[6];
} Event;
enum { STORY = 0, ARRIVAL = 6, OPENING = 7, ENDING = 8 };       /* its types */

extern void func_title_01F03580(int complete);                  /* start a scenario */
extern int D_00317BF0[0x68 / 4];                                /* what one mode hands to the next */
extern int func_0016FE28(Event *ev, int *result, int flags);
extern void func_0017F9E8(int map, int percent);
extern int func_0015CCC0(int uid);                              /* its pilot */

static void ready_for_battle(const Show *s)
{
    int uid;

    for (uid = 1; uid <= CHEAT_EVAS; uid++) {
        const int pilot = func_0015CCC0(uid), on = s->evas >> uid & 1 || pilot == s->who;

        func_00166BA0(pilot, on);
        if (uid >= 4)
            func_00164C18(uid == 4 ? 0xA09 : 0xA0A, on);
        if (on) {
            func_0015D218(uid), func_0015CFA0(uid);
            func_0015D190(uid, func_0015D150(uid));
        } else {
            func_0015D338(uid);
        }
    }
    func_0017F9E8(0, s->city), func_0017F9E8(1, s->city);
    D_00317BF0[0x44 / 4] = s->id;
    D_00317BF0[0x48 / 4] = s->more;
    D_00317BF0[0x4C / 4] = s->episode;
}

/* Somebody else becomes the player, as in the developers' list of scenarios. */
static void play_as(int who)
{
    static const unsigned char homes[] = {0, 4, 5, 19, 6, 8, 8, 12, 9, 9, 9, 13, 21, 21, 21, 16, 2};
    const int old = func_00159D20(), map = func_00152E90(who);

    if (who == old)
        return;
    func_00159D30(who, "extras");
    func_00166BA0(who, 1), func_00166BE8(who, 0);
    if (map < 1 || map > 26)                    /* they were on their way */
        func_00152EB0(who, homes[who]);
    cheated();
}

static int another_game(const Show *s)
{
    if (s->kind == SHOW_SCENARIO) {
        const int unlocked = s->id == 1 || func_0017F700() >> s->id & 1;

        func_title_01F03580(s->id);
        func_0017F710(1), func_0017F710(s->id);         /* or the load screen would not look for its saves */
        if (!unlocked)
            cheated();
        if (s->who && s->who != func_00159D20()) {
            play_as(s->who);
            if (func_0015C928() == 1 || func_0015C928() == 5)
                func_00164C18(0xA1A, 1);        /* without the opening, which is about somebody else */
        }
    } else {
        play_as(s->who);
        func_0017F698(1);                       /* like a save from free roam */
    }
    func_0017C3F8();
    return FREE_ROAM;
}

int cheat_show(void)
{
    static const char times[4][2] = {{4, 0}, {16, 2}, {19, 1}, {24, 1}};        /* until which hour: 0 day, 1 night, 2 evening */
    Show s;
    Event ev;
    int work[19], result[7], clock[2], i;

    desktop_show(&s, &D_00333A30);
    if (s.kind >= SHOW_SWITCH)
        return another_game(&s);
    showing = 1;
    func_0017C3F8();
    func_00159D30(s.who, "extras");
    if (s.kind == SHOW_BATTLE) {
        ready_for_battle(&s);
        return BATTLE;
    }
    func_001BD148(&ev, 0, sizeof(ev)), func_001BD148(work, 0, sizeof(work)), func_001BD148(result, 0, sizeof(result));
    func_0015ABE8(clock);
    for (i = 0; i < 3 && clock[0] >= times[i][0]; i++) {}
    ev.work = work;
    ev.id = s.id;
    ev.day_time = clock[0] < 4 ? 1 : times[i][1];
    ev.pilot = s.who;
    ev.place = s.more;
    switch (s.kind) {
    case SHOW_EVENT: ev.type = STORY; break;
    case SHOW_OPENING: ev.type = OPENING; break;
    case SHOW_ARRIVAL: ev.type = ARRIVAL; break;
    case SHOW_ENDING:
        ev.type = ENDING;
        ev.uid = s.id == 1 ? s.more : 0;
        ev.partner = s.id == 1 ? 0 : s.more;
        ev.place = 0;
        break;
    }
    func_00169BE0("extras", 4, 1);
    func_00110848(), func_00110708();
    func_0014A910();
    func_0016FE28(&ev, result, 0);
    func_0014A910();
    return 0;
}
