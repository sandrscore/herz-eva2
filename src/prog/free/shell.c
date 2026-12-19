#include "common.h"
#include "free.h"
#include "shell.h"

/* freedb.c: the people as the free mode sees them. */
#define ASSERT_PID(line) (PID_OK(cid) ? (void)0 : func_001051D0("freedb.c", line, "0"))

/* Metres a frame. */
typedef struct Speeds {
    float walk, run, back, side;
    float hekomi;                   /* walking when down */
} Speeds;

static Speeds D_free_01F81190[CP_MAX] = {
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.003f },
    { 0.0113f, 0.0132f, 0.045f, 0.0054f, 0.003f },
    { 0.0107f, 0.0125f, 0.047f, 0.0054f, 0.003f },
    { 0.0077f, 0.012f, 0.044f, 0.0054f, 0.003f },
    { 0.0105f, 0.0113f, 0.05f, 0.0054f, 0.003f },
    { 0.0117f, 0.0119f, 0.048f, 0.0054f, 0.003f },
    { 0.0117f, 0.0119f, 0.044f, 0.0054f, 0.003f },
    { 0.0105f, 0.0113f, 0.048f, 0.0054f, 0.003f },
    { 0.0107f, 0.0125f, 0.045f, 0.0054f, 0.003f },
    { 0.0117f, 0.0119f, 0.048f, 0.0054f, 0.003f },
    { 0.0117f, 0.0119f, 0.049f, 0.0054f, 0.003f },
    { 0.0117f, 0.0119f, 0.052f, 0.0054f, 0.003f },
    { 0.0077f, 0.012f, 0.045f, 0.0054f, 0.003f },
    { 0.0113f, 0.0132f, 0.05f, 0.0054f, 0.003f },
    { 0.0113f, 0.0132f, 0.045f, 0.0054f, 0.003f },
    { 0.0113f, 0.0132f, 0.042f, 0.0054f, 0.003f },
    { 0.0035f, 0.0042f, 0.012f, 0.003f, 0.0015f }
};

/* The maps a person may start the day on. */
static int D_free_01F812E8[25] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 17, 18, 19, 20, 21, 22, 23, 26, 31, 32, 33, 34
};

void func_free_01F2FF90(void)
{
    ShellEnv *env;
    AIEnv *ai;
    GeomEnv *geom;
    int cid, map, to, start, i;

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        env = &D_free_01FB6430[cid];
        func_001BD148(env, 0, sizeof(ShellEnv));
        ai = &env->ai;
        ai->npc = cid != func_00159D20();
        map = func_00152E90(cid);
        if (func_00166C40(cid))
            start = 0;
        else
            start = map;
        for (i = 0; i < 25; i++) {
            if (D_free_01F812E8[i] == start)
                break;
        }
        if (i == 25)
            start = 0;
        if (!start) {
            map = func_001586E0(cid);
            to = map;
            if (func_00166B80(cid) != 1) {
                if (func_0015C830() >= 4) {
                    map = 32;
                    to = 32;
                } else {
                    map = 31;
                    to = 31;
                }
            }
            if (to == 34) {
                map = 34;
                to = 32;
            }
            if (to == 33) {
                map = 33;
                to = 31;
            }
            if (func_00166C40(cid)) {
                if (func_0015C830() >= 4) {
                    map = 32;
                    to = 32;
                } else {
                    map = 31;
                    to = 31;
                }
            }
            func_001433A8("MAPNO %d gmPlayerID %d/%d\n", to, func_00159D20(), cid);
            func_free_01F43E50(cid, to);
        }
        geom = &env->geom;
        geom->map = map;
        geom->run = D_free_01F81190[cid].run;
        geom->walk = D_free_01F81190[cid].walk;
        geom->back = D_free_01F81190[cid].back;
        geom->side = D_free_01F81190[cid].side;
        geom->hekomi = D_free_01F81190[cid].hekomi;
        geom->speed = 1.0f;
        geom->x44 = 1;
        geom->blend = 0;
        geom->x70 = 0;
        geom->motion = 0;
    }
}

AIEnv *func_free_01F301E8(int cid, const char *who)
{
    ASSERT_PID(220);
    return &D_free_01FB6430[cid].ai;
}

GeomEnv *func_free_01F30240(int cid, const char *who)
{
    ASSERT_PID(237);
    return &D_free_01FB6430[cid].geom;
}

void *frShellGeomPathenvGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->path;
}
