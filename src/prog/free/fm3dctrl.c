#include "common.h"
#include "fmmap.h"

/* Stick direction and the last eight frames of input. */
struct MoveStick {
    int angle, run_angle;
    int fast_walk;
    short radius, cursor;
    short history[8];
};

extern Vec4 D_free_01FD8790;
extern int D_free_01FD87A0;
extern int D_free_01FD87F0, D_free_01FD87F4, D_free_01FD87F8, D_free_01FD87FC, D_free_01FD8800, D_free_01FD8804;

int func_free_01F50B80(int cid)
{
    int map;

    func_free_01F53AC0();
    func_free_01F74780();
    map = fm3DManualMove_impl(cid);
    func_free_01F747A0();
    return map;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", fm3DManualMove_impl);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", fm_3dctrl_at_stop);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dctrl", D_free_01FB0040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dctrl", D_free_01FB0050);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", fm_3dctrl_at_walk);

void func_free_01F51B28(void)
{
    if (D_001D3910 & 0x20) {
        int angle = fmCharaRotGet(func_00159D20());
        if ((unsigned short)(D_00215808 & 1))
            fmCharaRotSet(func_00159D20(), angle + 182);
        if (D_00215808 & 2)
            fmCharaRotSet(func_00159D20(), angle - 182);
    }
}

int func_free_01F51BD8(void)
{
    int event;

    func_free_01F51B28();
    event = func_free_01F40AF8();
    hhTaskTrans();
    return event > 0;
}

unsigned int fm_3dctrl_motion(int cid, MoveStick *stick)
{
    unsigned int motion;

    if (stick->radius >= 115)
        motion = 0xC0;
    else
        motion = 0x80;
    func_free_01F4B708(cid, motion, __FUNCTION__);
    if (motion != 0xC0) {
        unsigned int id = motion;
        if (stick->fast_walk)
            id = 0x630;
        fmCharaMotionSpeedSet(cid, func_free_01F6D400(cid, id >> 4));
    }
    return motion;
}

void func_free_01F51CA0(void)
{
    func_free_01F5A480(&D_free_01FD8790);
    D_free_01FD87A0 = 0;
}

#ifdef NON_MATCHING /* The direction adjustment becomes a tail call. */
void func_free_01F51CC8(MoveStick *stick)
{
    int held, which, radius, left;

    stick->angle = 0;
    stick->radius = 0;
    held = func_0012A390(0);
    left = func_0012A3C8(0, 0);
    func_0012A3C8(0, 1);
    which = left < 50;
    radius = func_0012A3C8(0, which);
    if (radius >= 50) {
        stick->angle = func_0012A3F8(0, which);
        stick->radius = radius;
    }
    if (stick->radius >= 50 && (held & 2))
        stick->radius = 114;
    func_free_01F51F68(stick);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F51CC8);
#endif

void func_free_01F51D88(MoveStick *stick, int cid)
{
    int i, running;

    func_free_01F51E70(stick, cid);
    func_free_01F51F28(stick, cid);
    running = 0;
    for (i = 0; i < 8; i++) {
        if (stick->history[i] >= 115) {
            running = 1;
            break;
        }
    }
    if (stick->radius >= 115)
        stick->run_angle = stick->angle;
    stick->history[stick->cursor] = stick->radius;
    if (++stick->cursor >= 8)
        stick->cursor = 0;
    if (running && stick->radius < 115) {
        stick->radius = 115;
        stick->angle = stick->run_angle;
    }
}

void func_free_01F51E70(MoveStick *stick, int cid)
{
    stick->fast_walk = 0;
    switch (cid) {
    case CP_GENDO:
    case CP_FUYUTSUKI:
    case CP_KAWORU:
        if (stick->radius >= 115)
            stick->fast_walk = 1;
        stick->radius = 114;
        break;
    case CP_RITSUKO:
        if (func_free_01F62D00(cid, func_free_01F4D128(cid)) == 1) {
            if (stick->radius >= 115)
                stick->fast_walk = 1;
            stick->radius = 114;
        }
        break;
    }
}

void func_free_01F51F28(MoveStick *stick, int cid)
{
}

void func_free_01F51F30(MoveStick *stick)
{
    int i;

    stick->cursor = 0;
    for (i = 7; i >= 0; i--)
        stick->history[i] = 0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F51F68);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F520B8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", fm_3dctrl_out3dmap);

int func_free_01F52448(int cid)
{
    MoveStick stick;

    func_free_01F51CC8(&stick);
    if (stick.radius >= 115)
        return func_free_01F4D2A8(cid) ? D_free_01FD87F0 : D_free_01FD87F4;
    return func_free_01F4D2A8(cid) ? D_free_01FD87F8 : D_free_01FD87FC;
}

void func_free_01F524C8(void)
{
    func_free_01F52548(0xCCC);
    func_free_01F52568(0xC16);
    func_free_01F52508(0x888);
    func_free_01F52528(0x7D2);
    func_free_01F52588(0x2AA8);
    func_free_01F525A8(0x5B0);
}

void func_free_01F52508(int value)
{
    D_free_01FD87F8 = value;
}

int func_free_01F52518(void)
{
    return D_free_01FD87F8;
}

void func_free_01F52528(int value)
{
    D_free_01FD87FC = value;
}

int func_free_01F52538(void)
{
    return D_free_01FD87FC;
}

void func_free_01F52548(int value)
{
    D_free_01FD87F0 = value;
}

int func_free_01F52558(void)
{
    return D_free_01FD87F0;
}

void func_free_01F52568(int value)
{
    D_free_01FD87F4 = value;
}

int func_free_01F52578(void)
{
    return D_free_01FD87F4;
}

void func_free_01F52588(int value)
{
    D_free_01FD8800 = value;
}

int func_free_01F52598(void)
{
    return D_free_01FD8800;
}

void func_free_01F525A8(int value)
{
    D_free_01FD8804 = value;
}

int func_free_01F525B8(void)
{
    return D_free_01FD8804;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F525C8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F52820);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dctrl", D_free_01FB0124);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F52A90);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F52E08);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53130);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53208);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53378);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F534F8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53648);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53A50);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53AC0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53BE8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53CE8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53E00);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53E78);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53F00);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53F50);
