#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 223: a day at school. */

typedef struct ImScript {
    ImCode code;
    ImText text;
} ImScript;

struct NeedRange {
    char need;
    char min;
    char max;
    char pad;
};

/* Places at school. */
float D_free_01F7CFE0[4] = {0.2f, 0.0f, 0.39f, 1.0f};
float D_free_01F7CFF0[4] = {-1.14f, 0.0f, -0.66f, 1.0f};
float D_free_01F7D000[4] = {2.23f, 0.0f, -1.88f, 1.0f};
float D_free_01F7D010[4] = {-1.23f, 0.0f, 1.39f, 1.0f};
float D_free_01F7D020[4] = {1.57f, 0.0f, -2.7f, 1.0f};
float D_free_01F7D030[4] = {-1.18f, 0.0f, -1.74f, 1.0f};
float D_free_01F7D040[4] = {2.4f, 0.0f, 0.42f, 1.0f};

/* Move the actor to school; the script tables outlive the reset. */
void func_free_01F0CE10(Im *im)
{
    int act = im->act;
    ImScript *script = (ImScript *)&im->code;
    ImScript save = *script;
    float *pos;

    func_00168950(im);
    pos = func_free_01F0D200(act);
    func_free_01F43E50(act, 0x1F);
    func_free_01F4C130(act, 0x15, pos, 0);
    *script = save;
}

/* 0: in time, 2: too late. */
int func_free_01F0CED8(void)
{
    int t = func_0015AF80();

    if (t >= 480 && t < 900)
        return 0;
    return 2;
}

void func_free_01F0CF08(int cid)
{
    func_free_01F40530(cid, 1, 0);
    func_free_01F40530(cid, 2, 0);
    func_free_01F40530(cid, 4, 0);
    func_free_01F40530(cid, 3, 0);
    func_free_01F40530(cid, 5, 0);
}

void func_free_01F0CF70(int cid)
{
    func_free_01F40580(cid);
}

void func_free_01F0CF88(int cid, NeedRange *r)
{
    int v = func_00180300(cid, r->need);
    int d = func_0010CC00(abs(r->max - r->min)) + r->min;

    func_00180330(cid, r->need, v + d);
}

void func_free_01F0CFF8(int cid, int kind)
{
    NeedRange tbl[5] = {{1, -30, -20}, {2, -30, 30}, {4, -30, 30}, {3, -20, -10}, {5, -20, -10}};
    int i;

    for (i = 0; i < 5; i++)
        func_free_01F0CF88(cid, &tbl[i]);
}

/* Learn from a classmate; returns the gain of clerical skill. */
int func_free_01F0D088(Im *im, int cid)
{
    int list[20];

    func_0015F598(cid, list, func_free_01F4D168(0x15, list));
    if (func_0010CC00(func_001801A0(cid)) < 8)
        func_00180210(cid);
    return func_free_01F03158(im, cid);
}

void func_free_01F0D100(Im *im)
{
    int act = im->act;

    if (act != func_00159D20())
        func_free_01F4C820(act);
    func_free_01F0D158(act);
    if (act == func_00159D20())
        func_free_01F5A4D8();
}

void func_free_01F0D158(int cid)
{
    float *pos = func_free_01F0D200(cid);

    if (pos) {
    func_001433A8("imSchoolPosAuto(%d)\n", cid);
    func_free_01F4BB70(cid, pos);
    func_free_01F4C430(cid);
    if (cid == CP_REI || cid == CP_KAWORU)
        func_free_01F4BBF0(cid, 0xC000);
    else
        func_free_01F4BBF0(cid, 0);
    }
}

float *func_free_01F0D200(int cid)
{
    switch (cid) {
    case CP_SHINJI:
        return D_free_01F7CFE0;
    case CP_ASUKA:
        return D_free_01F7CFF0;
    case CP_REI:
        return D_free_01F7D000;
    case CP_HIKARI:
        return D_free_01F7D010;
    case CP_TOJI:
        return D_free_01F7D020;
    case CP_KENSUKE:
        return D_free_01F7D030;
    case CP_KAWORU:
        return D_free_01F7D040;
    }
    return NULL;
}

const char *D_free_01F7D050 = "学校で学校生活を行い\nそして放課後になった。";

#ifdef NON_MATCHING /* s1 and s2 swapped */
void func_free_01F0D2A0(Im *im)
{
    int act = im->act;
    int late = func_free_01F0CED8();
    int min, n;

    if (late == 2)
        return;
    func_free_01F0CF08(act);
    if (act != func_00159D20())
        func_free_01F4C820(act);
    func_free_01F4B708(act, 0x30, "im0223");
    if (im->kind) {
        func_free_01F06640(im, 0, "im/im022301.zpt", 0x4000, 0x4000, 0x30);
        func_free_01F06740(im, 0);
        func_free_01F06780(im, 0);
        func_free_01F74830();
        func_0010FBB0(0x4000);
    }
    min = (late == 1 ? 750 : 900) - func_0015AF80();
    func_free_01F0CFF8(act, late);
    func_free_01F03AD8(im, min);
    n = func_free_01F0D088(im, act);
    func_00152ED8(act);
    func_free_01F0D100(im);
    if (im->kind) {
        func_free_01F311E0();
        func_00161CF8(0, D_free_01F7D050);
        if (n > 0)
            func_free_01F031B8(im, act, n);
        func_free_01F748D0();
        func_free_01F067A8(im, 0);
        func_free_01F06760(im, 0);
        func_free_01F066D8(im, 0);
        func_free_01F31218();
    }
    func_free_01F35628(act);
    func_free_01F0CF70(act);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im0223", func_free_01F0D2A0);
#endif
