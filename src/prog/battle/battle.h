#ifndef BATTLE_H
#define BATTLE_H
/* Battle mode (PROG/BATTLE.BIN). Include after common.h. */
#include "hahig/hhobject.h"
typedef __builtin_va_list hh_va_list;
typedef unsigned long u_long;
#include "types.h"
#include "globals.h"
#include "protos.h"

#ifndef NULL
#define NULL 0
#endif

#define PI 3.1415926f

extern float sqrtf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);
extern float func_001B5378(float y, float x);
extern float func_001B5390(float x);
extern float func_001B51E8(float x);

/* The last call was not a tail call: some address of a local was taken. */
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }

/* Flag arrays: bit n of an array of bytes. */
static inline int btFlagGet(char *flag, int n) { return flag[n >> 3] & (1 << (n & 7)); }
static inline int btFlagMask(char *flag, int m) { return *flag & m; }
static inline void btFlagOn(char *flag, int n) { flag[n >> 3] |= 1 << (n & 7); }
static inline void btFlagOff(char *flag, int n) { flag[n >> 3] &= ~(1 << (n & 7)); }
static inline void btFlagSet(char *flag, int n, int on)
{
    if (on) {
        flag[n >> 3] |= 1 << (n & 7);
    } else {
        flag[n >> 3] &= ~(1 << (n & 7));
    }
}
static inline int btBit(int v, int m) { return v & m; }

/* Appends to a fixed list, ignoring what does not fit. */
static inline void btUlistAdd(BtUlist *list, int id)
{
    if (list->x0 < 16) {
        list->x4[list->x0++] = id;
    }
}
/* Signed difference of two angles (0x10000 is a full turn). */
static inline int btAngleDiff(int a, int b)
{
    int d = (a - b) & 0xFFFF;

    if (d > 0x7FFF) {
        d -= 0x10000;
    }
    return d;
}

#ifndef EVA2_NO_HEADER_STRINGS
/* Debug trace of the script calls: name(arguments). */
static inline void btTrace(int on, const char *name, const char *fmt, ...)
{
    hh_va_list ap;

    if (on) {
        func_001433A8("%s(", name);
        __builtin_stdarg_start(ap, fmt);
        func_001C0FA0(fmt, ap);
        func_001433A8(")\n");
    }
}
#endif

#endif
static inline void btObjPosSet(HHObject *o, float x, float y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
static inline void btObjPosXyz(HHObject *o, float x, float y, float z)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
    o->flags |= 0x440000;
}
static inline void btObjPosVec(HHObject *o, BtPos *p)
{
    *(BtPos *) o->pos = *p;
    o->flags |= 0x440000;
}
/* Bit 21 is set when any axis has a scale other than one. */
static inline void btObjScaleSet(HHObject *o, float x, float y, float z)
{
    o->scale[2] = z;
    o->scale[1] = y;
    o->scale[0] = x;
    o->flags |= 0x440000;
    o->flags = (o->flags & ~0x200000) | ((x != 1.0f || y != 1.0f || z != 1.0f) << 21);
}
