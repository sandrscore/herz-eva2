#include "common.h"
#include "fmmap.h"
#include "gmgame.h"
#include "fcevent.h"

/* One set of character operations for each map mode, including the two
 * implementations for ordinary maps with and without a model. */
struct CharaOps {
    int (*manual)(int);
    int (*move)(int);
    int (*update)(int);
    int (*jump)(int, int);
    int (*motion)(int, int, int);
    int (*play)(int, int);
    int (*wait)(int);
    int (*check)(int);
    int (*end)(int);
    int (*busy)(int);
    int (*reset)(int);
    int (*current)(int);
    int (*turn)(int, int);
    int (*turn_check)(int);
    int (*turn_wait)(int);
    int (*position)(int, void *);
    int (*rotation)(int, int);
    void (*display)(int, int);
    int (*visible)(int, int, int);
    int (*distance)(int, int);
    int (*angle)(int, int);
    void (*look)(int, int, int, int);
    int (*look_set)(int, int);
    int (*look_check)(int, int);
    int (*look_wait)(int, int);
    int (*clear)(int);
    void (*show)(int, int);
    int (*node)(int, int, int, int);
};

typedef struct MapEvent {
    unsigned char from, to, place, fade;
} MapEvent;

extern CharaOps D_free_01F88E40[7];
extern MapEvent D_free_01F89150[4];
extern int D_free_01F89160[];
extern HHObject *D_free_01FD877C;
extern void fm_chara_move_update(HHObject *, void *);

#define VALID(cid) ((cid) >= 1 && (cid) < CP_MAX)

static inline void init_models(void)
{
    func_free_01F50A90();
    func_free_01F4D468();
}

void func_free_01F4B0C0(void)
{
    func_free_01F668F0(fmCharaMotionControl);
    func_free_01F66900(func_free_01F47120);
    func_free_01F524C8();
    D_free_01FD877C = func_001171F8(fm_chara_move_update, NULL, NULL);
    init_models();
    return;
}

static inline void stop_models(void)
{
    func_free_01F668F0(NULL);
    func_free_01F50AC8();
}

void func_free_01F4B120(void)
{
    if (D_free_01FD877C) {
        func_001172A0(D_free_01FD877C);
        D_free_01FD877C = NULL;
    }
    stop_models();
    return;
}

static inline void refresh_characters(const char *who)
{
    int cid;
    for (cid = 1; cid < CP_MAX; cid++) {
        GeomEnv *env = func_free_01F30240(cid, who);
        if (func_free_01F58F50(func_free_01F4D128(cid))) {
            func_free_01F61D18(cid, cid, 0);
            fmCharaViewReflection(cid);
            fmCharaDisp(cid, env->x44);
            _fmCharaMotionJump(cid, env->motion, who);
            fmCharaRotSet(cid, fmCharaRotGet(cid));
        }
    }
    hhTaskTrans();
}

void fmCharaOnMapSwitch(int map)
{
    refresh_characters(__FUNCTION__);
    return;
}

#ifdef NON_MATCHING /* The loop back edge branches directly after comparing maps. */
int fmCharaManualMove(int cid)
{
    int from, to, ignore;
    if (!VALID(cid))
        return 1;
    func_free_01F30240(cid, __FUNCTION__);
    ignore = 2;
    from = func_free_01F4D128(cid);
    func_free_01F51CA0();
    for (;;) {
        CharaOps *ops = func_free_01F4C308(cid);
        fcAIStateTrapIgnore(cid, ignore);
        ignore = 0;
        to = ops->manual(cid);
        fcAIStateTrapIgnore(cid, -1);
        if (to && to != func_free_01F4D128(cid)) {
            fm_chara_player_map_switch(cid, to, from, 1);
            from = func_free_01F4D128(cid);
        }
        if (!to)
            break;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fmchara", fmCharaManualMove);
#endif

int func_free_01F4B320(int map)
{
    GmDate date;
    func_0015AE90(&date);
    if (map == 21)
        return date.hour >= 8 && date.hour < 15;
    return date.hour >= 8 && date.hour < 18;
}

#ifdef NON_MATCHING /* The event result and character ID use swapped registers. */
void fm_chara_player_map_switch(int cid, int map, int from, int reset)
{
    EventCall call;
    int dest = map;
    int last = func_0015AAE0();
    int enter, leave, event, i;

    func_0015AAD0(1);
    if (func_free_01F43E30(cid, map) || func_free_01F3E5F8())
        return;
    leave = func_free_01F58ED8(map);
    enter = func_free_01F58E58(map);
    if (leave) {
        if (!enter)
            func_free_01F748D0();
        func_free_01F40DF8(30);
        func_00169C48(95, 20);
    }
    fcAIStateNPCPauseStart();
    if (enter && !leave)
        func_00169C48(95, 20);
    if (leave)
        func_free_01F40E30();
    event = 0;
    if (func_free_01F4B320(map)) {
        for (i = 0; i < 4; i++) {
            MapEvent *e = &D_free_01F89150[i];
            if (e->from == from && e->to == map) {
                func_free_01F4B708(cid, 0x30, __FUNCTION__);
                call.place = e->place;
                call.fade = e->fade;
                call.follow = 0;
                event = func_free_01F3E038(&call);
                map = func_free_01F4D128(cid);
                if (event) {
                    func_free_01F435D8(39, 1, 0);
                    if (map != dest)
                        enter = func_free_01F58E58(map);
                    if (enter | leave)
                        func_00169C48(95, 20);
                }
            }
        }
    }
    if (event && map == 21)
        reset = 0;
    if (map != dest)
        enter = func_free_01F58E58(map);
    func_free_01F435D8(map, 1, reset);
    func_free_01F4D7E0(cid, map, from);
    if (map == 21 && event)
        func_free_01F0D158(func_00159D20());
    if (!event && map == 21)
        func_free_01F401D8(func_00159D20());
    if ((unsigned)func_free_01F4D128(cid) - 31 >= 2 && enter) {
        func_free_01F74830();
        func_free_01F74AE8(1);
        func_free_01F51CA0();
        _fmCharaMotionJump(cid, 0x30, __FUNCTION__);
    }
    if (enter | leave)
        func_00169BE0(__FUNCTION__, 95, 20);
    func_free_01F31218();
    func_0015AAD0(last);
    hhTaskTrans();
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fmchara", fm_chara_player_map_switch);
#endif

void func_free_01F4B648(int cid, int map, int from)
{
    Vec4 pos;
    int model = func_free_01F62730(cid);
    int visible = func_free_01F58F50(map);
    if (model) {
        if (!visible)
            fvCharaDisperse(cid);
    } else if (visible) {
        func_free_01F61D18(cid, cid, 0);
        if (func_free_01F6D008(from, map, &pos))
            fmCharaPosSet(cid, &pos);
        func_free_01F66158(cid, fmCharaDispGet(cid));
    }
}

int func_free_01F4B708(int cid, int motion, const char *who)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4B748(cid, motion, 0, NULL);
}

int func_free_01F4B748(int cid, int motion, int blend, const char *who)
{
    _fmCharaMotionDelayIP(cid, motion, blend, NULL);
    return func_free_01F4C308(cid)->motion(cid, motion, 0);
}

int func_free_01F4B798(int cid, int motion, const char *who)
{
    return _fmCharaMotionDelayIP(cid, motion, 0, NULL);
}

int _fmCharaMotionDelayIP(int cid, int motion, int blend, const char *who)
{
    if (!VALID(cid))
        return 1;
    if (func_free_01F30240(cid, __FUNCTION__)->motion == motion)
        return 0;
    {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        env->motion = motion;
        env->blend = blend;
        env->loops = 0;
        env->x70 = 0;
        env->x6C = 0;
    }
    return 0;
}

int _fmCharaMotionJump(int cid, int motion, const char *who)
{
    _fmCharaMotionDelayIP(cid, motion, 0, NULL);
    func_free_01F30240(cid, __FUNCTION__)->x6C = 1;
    func_free_01F4C308(cid)->jump(cid, motion);
    return 0;
}

int func_free_01F4B8C0(int cid, int motion)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->play(cid, motion);
}

int func_free_01F4B918(int cid)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->end(cid);
}

int func_free_01F4B960(int cid)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->busy(cid);
}

int func_free_01F4B9A8(void)
{
    return 0;
}

int func_free_01F4B9B0(int cid)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->wait(cid);
}

int func_free_01F4B9F8(int cid)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->check(cid);
}

int func_free_01F4BA40(int cid)
{
    if (!VALID(cid))
        return 0;
    return func_free_01F4C308(cid)->current(cid);
}

int func_free_01F4BA88(int cid, int rot)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->turn(cid, rot);
}

int func_free_01F4BAE0(int cid)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->turn_wait(cid);
}

int func_free_01F4BB28(int cid)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->turn_check(cid);
}

int fmCharaPosSet(int cid, void *pos)
{
    if (!VALID(cid))
        return 1;
    *(GimmickPos *)&func_free_01F30240(cid, __FUNCTION__)->pos = *(GimmickPos *)pos;
    return func_free_01F4C308(cid)->position(cid, pos);
}

int fmCharaRotSet(int cid, int rot)
{
    if (!VALID(cid))
        return 1;
    func_free_01F30240(cid, __FUNCTION__)->rot = rot;
    fmCharaLookSettingDiscard(cid);
    return func_free_01F4C308(cid)->rotation(cid, rot);
}

int func_free_01F4BC60(int cid, int other, int ignore_angle)
{
    if (!VALID(cid))
        return 0;
    if (!VALID(other))
        return 0;
    if (cid == other)
        return 0;
    return func_free_01F4C308(cid)->visible(cid, other, ignore_angle);
}

int func_free_01F4BCE0(int cid, int other)
{
    if (!VALID(cid))
        return -1;
    if (!VALID(other))
        return -1;
    if (cid == other)
        return 0;
    return func_free_01F4C308(cid)->distance(cid, other);
}

int func_free_01F4BD50(int cid, int other)
{
    if (!VALID(cid))
        return -1;
    if (!VALID(other))
        return -1;
    if (cid == other)
        return -1;
    return func_free_01F4C308(cid)->angle(cid, other);
}

int func_free_01F4BDC0(int cid, int part, int yaw, int pitch)
{
    if (!VALID(cid))
        return 1;
    func_free_01F4C308(cid)->look(cid, part, yaw * 65536 / 360, pitch * 65536 / 360);
    return 0;
}

int func_free_01F4BE58(int cid, int part)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->look_set(cid, part);
}

int func_free_01F4BEB0(int cid, int part)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->look_check(cid, part);
}

int func_free_01F4BF08(int cid, int part)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->look_wait(cid, part);
}

int func_free_01F4BF60(int cid, int other, const char *nodename, int offset)
{
    const unsigned char *p = (const unsigned char *)nodename;
    unsigned int node;
    if (!nodename)
        func_001051D0("fmchara.c", 1184, "nodename != NULL");
    if (!VALID(cid))
        return 1;
    node = p[0] | ((unsigned)p[3] << 24) | ((p[2] << 16) | (p[1] << 8));
    return func_free_01F4C308(cid)->node(cid, other, node, offset);
}

int func_free_01F4C018(int cid)
{
    if (!VALID(cid))
        return 1;
    return func_free_01F4C308(cid)->clear(cid);
}

void fmCharaDisp(int cid, int display)
{
    if (VALID(cid)) {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        env->x44 = display;
        env->display_action = fcAIStateActionGet(cid);
        func_free_01F4C308(cid)->display(cid, display);
    }
}

short fmCharaDispGet(int cid)
{
    if (!VALID(cid))
        func_001051D0("fmchara.c", 1256, "(myself >= PID_BEGIN) && (myself < PID_MAX)");
    return func_free_01F30240(cid, __FUNCTION__)->x44;
}

static inline void place_character(int cid, void *pos, int rot)
{
    fmCharaPosSet(cid, pos);
    fmCharaRotSet(cid, rot);
}

void fmCharaWarp(int cid, int map, void *pos, int rot)
{
    int from = func_free_01F4D128(cid);
    _fmCharaMotionJump(cid, 0x30, __FUNCTION__);
    if (cid == func_00159D20()) {
        fm_chara_player_map_switch(cid, map, from, 0);
    } else {
        func_free_01F43E30(cid, map);
        func_free_01F4B648(cid, map, from);
    }
    if (map == func_free_01F4D128(cid)) {
        place_character(cid, pos, rot);
    }
    return;
}

void func_free_01F4C208(int cid, int visible)
{
    if (VALID(cid))
        func_free_01F4C308(cid)->show(cid, visible);
}

int fmCharaMotionRelax(int cid)
{
    int i;
    func_free_01F4B708(cid, 0x650, __FUNCTION__);
    for (i = 0; i < 2; i++)
        func_free_01F4ECE0(cid, i);
    return 0;
}

int func_free_01F4C2B8(int cid)
{
    int type = func_free_01F42B48(func_free_01F4D128(cid));
    int mode = D_free_01F89160[type];
    if (!mode)
        mode = func_free_01F4EFA0(cid) != 0;
    return mode;
}

CharaOps *func_free_01F4C308(int cid)
{
    return &D_free_01F88E40[func_free_01F4C2B8(cid)];
}
