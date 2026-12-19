#include "common.h"
#include "fmmap.h"

void fmCharaWalkNormalSpeedSet(int cid, float speed)
{
    func_free_01F30240(cid, __FUNCTION__)->walk = speed;
}

float fmCharaWalkNormalSpeedGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->walk;
}

void fmCharaWalkHekomiSpeedSet(int cid, float speed)
{
    func_free_01F30240(cid, __FUNCTION__)->hekomi = speed;
}

float fmCharaWalkHekomiSpeedGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->hekomi;
}

void fmCharaRunspeedSet(int cid, float speed)
{
    func_free_01F30240(cid, __FUNCTION__)->run = speed;
}

float fmCharaRunspeedGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->run;
}

void fmCharaBackspeedSet(int cid, float speed)
{
    func_free_01F30240(cid, __FUNCTION__)->back = speed;
}

float fmCharaBackspeedGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->back;
}

void fmCharaSidespeedSet(int cid, float speed)
{
    func_free_01F30240(cid, __FUNCTION__)->side = speed;
}

float fmCharaSidespeedGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->side;
}

static inline void model_speed(int cid, float speed)
{
    func_free_01F66848(cid, speed);
}

void fmCharaMotionSpeedSet(int cid, float speed)
{
    func_free_01F30240(cid, __FUNCTION__)->speed = speed;
    if (func_free_01F62730(cid))
        model_speed(cid, speed);
    return;
}

float fmCharaMotionSpeedGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->speed;
}

/* Pause the models without losing the speeds needed on resume. */
int func_free_01F4D088(void)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++)
        func_free_01F66848(cid, 0.0f);
    return 0;
}

int fmCharaMotionPauseEnd(void)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++)
        func_free_01F66848(cid, func_free_01F30240(cid, __FUNCTION__)->speed);
    return 0;
}

int func_free_01F4D128(int cid)
{
    return func_00152E90(cid);
}

int fmCharaPrevMap(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->map;
}

/* A null list just counts the people on this map. */
int func_free_01F4D168(int map, int *list)
{
    int cid, count = 0;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        if (func_free_01F4D128(cid) == map) {
            if (list)
                list[count] = cid;
            count++;
        }
    }
    return count;
}

void fmCharaPosGet(int cid, void *pos)
{
    *(Vec4 *)pos = func_free_01F30240(cid, __FUNCTION__)->pos;
}

int fmCharaRotGet(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    if (func_free_01F62730(cid))
        env->rot = func_free_01F65E18(cid);
    return env->rot;
}

int fmCharaMotionGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->motion;
}

int func_free_01F4D2A8(int cid)
{
    return func_00152BC8(cid) < 31;
}

int fmCharaDoorOpenIDGet(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    return env->atdoor ? env->doorid : -1;
}

void fmCharaAlphaSet(int cid, int alpha)
{
    func_free_01F30240(cid, __FUNCTION__)->alpha = alpha;
}

int fmCharaAlphaGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->alpha;
}

void fmCharaLookSettingDiscard(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int i;
    env->look[2].active = 0;
    for (i = 1; i >= 0; i--)
        env->look[i].active = 0;
}

void fmCharaMotionNotetrackSEONIgnoreSet(int cid, int ignore)
{
    func_free_01F30240(cid, __FUNCTION__)->ignoreSE = ignore;
}

unsigned char fmCharaMotionNotetrackSEONIgnoreGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->ignoreSE;
}

static inline void extend_zone(Zone *zone)
{
    func_free_01F50AD0(zone);
}

void fmCharaHitcheckExtentionSet(int cid, Zone *zone)
{
    func_free_01F30240(cid, __FUNCTION__)->extension = zone;
    extend_zone(zone);
    return;
}

void fmCharaHitcheckExtentionReset(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    func_free_01F50B40(env->extension);
    env->extension = NULL;
}
