#include "common.h"
#include "hahig/hhobject.h"

/* Declared first: gcc 2.96's cse hashes a symbol by the address of its name, so where the name is
 * first seen decides whether func_0012A340's store keeps the assembler's address macro. */
extern int D_002BFEE0[2];   /* enabled button mask per port */
extern struct HHPadWork D_002C0230;  /* pad work (the type is below) */

extern void func_00122910(HHObject *self, int flags);
extern const char D_00201258[], D_00201320[], D_00201350[];

#define HHMOT_ASSERT_SELF()                                                                      \
    ((self != 0) ? 0 : (D_00215848 = D_00201320, D_00215844 = __FUNCTION__,                         \
                        D_0021583C = D_00201258, D_00215840 = __LINE__, func_00134B58(D_00201350)))
#define HHMOT_TRACK_MARKER 0x13

extern int func_00114680(const char *name); /* file open by name */
extern int func_00114700(int id);           /* file open by ID */
extern void hhFileClose(int fh);
extern const char D_00201238[], D_00201240[], D_00201270[];
int func_001264E8(HHObject *self, int fh);

/* sceVu0 helpers, called through the engine's static inline wrappers. */
extern void func_00198BF0(sceVu0FMATRIX m);                         /* sceVu0UnitMatrix */
extern void func_001988F8(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern void func_001988C8(float *v0, sceVu0FMATRIX m, float *v1);  /* sceVu0ApplyMatrix */
extern void func_00198B48(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *tv); /* sceVu0TransMatrix */
extern void func_00198A10(sceVu0FMATRIX m0, sceVu0FMATRIX m1);          /* sceVu0InversMatrix */
extern void func_00198B30(float *v0, float *v1, float s);               /* sceVu0ScaleVector */
extern void func_00198B88(sceVu0FMATRIX m0, sceVu0FMATRIX m1);          /* sceVu0CopyMatrix */
extern void func_00133068(sceVu0FMATRIX m, float *quat);              /* quaternion -> matrix */
static inline void hhVu0UnitMatrix(sceVu0FMATRIX m) { func_00198BF0(m); }
static inline void hhVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) { func_001988F8(m0, m1, m2); }
static inline void hhVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *tv) { func_00198B48(m0, m1, tv); }
static inline void hhVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { func_00198A10(m0, m1); }
static inline void hhVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1) { func_001988C8(v0, m, v1); }
static inline void hhQuatToMatrix(sceVu0FMATRIX m, float *q) { func_00133068(m, q); }
static inline void hhVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) { func_00198B88(m0, m1); }
static inline void hhVu0ScaleVector(float *v0, float *v1, float s) { func_00198B30(v0, v1, s); }
extern void func_00198B78(float *v0, float *v1);                       /* sceVu0CopyVector */
static inline void hhVu0CopyVector(float *v0, float *v1) { func_00198B78(v0, v1); }

/* Track handler: (object, track type, &key pointer). */
typedef void (*HHMotTrackFunc)(HHObject *self, int type, void *key);


#ifndef NULL
#define NULL 0
#endif
#define HHOB_OBJTYPE_LM 0x4C4D /* 'ML' */
#define HHOB_OBJTYPE_SP 0x5053 /* 'SP' */

/* hhobject.c */
HHObject *func_001234C8(HHObject *self);                        /* parent (NULL at the root) */
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
HHObject *func_001214A8(HHObject *self, int id);                /* find a hierarchy member by ID */
void func_00123280(HHObject *self, int on);                     /* visibility */
extern void func_00135BB0(HHObject *self, int on);
extern void hhModelAlphaSet(HHObject *obj, int slot, int alpha);
extern void func_00134020(HHObject *obj, int alpha);
void func_00122C40(HHObject *self, int mask, int arg);           /* send a message to the user callback */

/* Motion track handlers (the built-in table D_001D8150). */
void func_00124120(void) {
}

/* A track's key cursor. The seek-back store goes through a union (alias set 0); the forward
 * store is plain, so loop.c hoists the frame and clip loads (the original's copies). */
typedef union HHKeyCursor { short *s; void *v; } HHKeyCursor;

/* Move the cached cursor to the active key, stopping at the next end marker. */
static inline short *hh_object_motion_seek(HHMotionData *motion, short **cur, int stride)
{
    HHKeyCursor *cursor = (HHKeyCursor *)cur;
    short *key = cursor->s;
    int frame = motion->frame.part.whole;
    short *p, *q;
    int next, f;
    short nx;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - stride;
            q = p;
        } while (motion->frame.part.whole < p[0]);
        cursor->s = p;
        key = p;
    }
    {
        short *s = key, *t;     /* the forward loop's own key copy, made before the tests */

        next = key[stride];
        f = ((short *)&motion->frame)[1];
        if (f >= next) {
            if (next != motion->clip->end) {
                do {
                    nx = s[stride * 2];
                    do {        /* the empty loop orders the key copy before the store */
                        next = nx;
                        t = s + stride;
                    } while (0);
                    s = t;
                    *cur = t;
                } while (((short *)&motion->frame)[1] >= next && next != motion->clip->end);
                key = t;
            }
        }
    }
    return key;
}

int func_00127708(); /* motion flags (one caller passes no argument) */
void *hhObjectNoteCurrentDataGet(HHObject *self, int index);

#ifdef NON_MATCHING /* the seek's f and motion registers are swapped against the original */
/* The note track's seek: the older forward loop (no short temporary, no empty do-while). */
static inline short *hh_object_motion_seek_n(HHMotionData *motion, short **cur, int stride)
{
    HHKeyCursor *cursor = (HHKeyCursor *)cur;
    short *key = cursor->s;
    int frame = motion->frame.part.whole;
    short *p, *q;
    int next, f;
    short nx;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - stride;
            q = p;
        } while (motion->frame.part.whole < p[0]);
        cursor->s = p;
        key = p;
    }
    {
        short *s = key, *t;     /* the forward loop's own key copy, made before the tests */

        next = key[stride];
        f = ((short *)&motion->frame)[1];
        if (f >= next) {
            if (next != motion->clip->end) {
                do {
                    next = s[stride * 2];
                    t = s + stride;
                    s = t;
                    *cur = t;
                } while (((short *)&motion->frame)[1] >= next && next != motion->clip->end);
                key = t;
            }
        }
    }
    return key;
}

void func_00124128(HHObject *self, int track, short **cursor)
{
    short *key;
    int current, frame, count, i;

    hh_object_motion_seek_n(self->motion, cursor, 2);
    if (!(func_00127708(self) & 1))
        return;

    frame = (*cursor)[0] * 65536;
    current = func_001272F0(self);
    if (current - self->motion->step * 16 >= frame)
        return;
    frame = (*cursor)[0] * 65536;
    if (func_001272F0(self) < frame)
        return;

    key = *cursor;
    count = key[key[1]];
    for (i = 0; i < count; i++)
        func_00122C40(self, 8, (int)hhObjectNoteCurrentDataGet(self, i));
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00124128);
#endif

#ifdef NON_MATCHING /* the original reloads motion->clip after the seek but keeps motion; ours reloads both (as func_00124518) */
/* Position track: linear keys {frame, x, y, z}; the result is scaled by the clip's scale
 * (+0xC) and offset by its origin (+0x0). */
void func_00124298(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 4);
    float *base;
    float t;

    if (key[0] == key[4])
        t = key[0];
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[4] - key[0]);
    base = (float *)self->motion->clip->initial_values;
    self->flags |= 0x440000;
    self->pos[0] = (t * (key[5] - key[1]) + key[1]) * base[3] + base[0];
    self->pos[1] = (t * (key[6] - key[2]) + key[2]) * base[3] + base[0];
    self->pos[2] = (t * (key[7] - key[3]) + key[3]) * base[3] + base[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00124298);
#endif

typedef struct HHMotionKeyData12 {
    short words[6];
} HHMotionKeyData12;

typedef struct HHMotionKeyData4 {
    short words[2];
} HHMotionKeyData4;

#ifdef NON_MATCHING /* the original reloads motion->clip after the seek but keeps motion; ours reloads both */
void func_00124458(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 7);

    *(HHMotionKeyData12 *)self->motion->clip = *(HHMotionKeyData12 *)(key + 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00124458);
#endif

#ifdef NON_MATCHING /* the original reloads motion->clip after the seek but keeps motion; ours reloads both */
void func_00124518(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 3);

    *(HHMotionKeyData4 *)(self->motion->clip->initial_values + 0xC) = *(HHMotionKeyData4 *)(key + 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00124518);
#endif

extern float func_001331F0(float *a, float *b);                /* 4-component dot product */
extern void func_001337F0(void *out, void *a, void *b, void *c); /* squad control point */

#define HHOB_MQ(self) ((float (*)[4])(self)->motion)               /* motion +0x00.. quaternions */

/* Rotation spline setup for a type-4 track: keys are {frame, x, y, z, w} with components
 * scaled by 32000. Loads the previous, current, next and following keys' quaternions,
 * flips each into its neighbour's hemisphere, and stores the squad control points at
 * motion +0x20 and +0x30. */
void func_001245C8(HHObject *self, short **cursor)
{
    float next2[4];
    float prev[4];

    prev[0] = (*cursor)[-4] / 32000.0f;
    prev[1] = (*cursor)[-3] / 32000.0f;
    prev[2] = (*cursor)[-2] / 32000.0f;
    prev[3] = (*cursor)[-1] / 32000.0f;
    HHOB_MQ(self)[0][0] = (*cursor)[1] / 32000.0f;
    HHOB_MQ(self)[0][1] = (*cursor)[2] / 32000.0f;
    HHOB_MQ(self)[0][2] = (*cursor)[3] / 32000.0f;
    HHOB_MQ(self)[0][3] = (*cursor)[4] / 32000.0f;
    if (func_001331F0(prev, HHOB_MQ(self)[0]) < 0.0f) {
        HHOB_MQ(self)[0][0] = -HHOB_MQ(self)[0][0];
        HHOB_MQ(self)[0][1] = -HHOB_MQ(self)[0][1];
        HHOB_MQ(self)[0][2] = -HHOB_MQ(self)[0][2];
        HHOB_MQ(self)[0][3] = -HHOB_MQ(self)[0][3];
    }
    HHOB_MQ(self)[1][0] = (*cursor)[6] / 32000.0f;
    HHOB_MQ(self)[1][1] = (*cursor)[7] / 32000.0f;
    HHOB_MQ(self)[1][2] = (*cursor)[8] / 32000.0f;
    HHOB_MQ(self)[1][3] = (*cursor)[9] / 32000.0f;
    if (func_001331F0(HHOB_MQ(self)[0], HHOB_MQ(self)[1]) < 0.0f) {
        HHOB_MQ(self)[1][0] = -HHOB_MQ(self)[1][0];
        HHOB_MQ(self)[1][1] = -HHOB_MQ(self)[1][1];
        HHOB_MQ(self)[1][2] = -HHOB_MQ(self)[1][2];
        HHOB_MQ(self)[1][3] = -HHOB_MQ(self)[1][3];
    }
    next2[0] = (*cursor)[11] / 32000.0f;
    next2[1] = (*cursor)[12] / 32000.0f;
    next2[2] = (*cursor)[13] / 32000.0f;
    next2[3] = (*cursor)[14] / 32000.0f;
    if (func_001331F0(HHOB_MQ(self)[1], next2) < 0.0f) {
        next2[0] = -next2[0];
        next2[1] = -next2[1];
        next2[2] = -next2[2];
        next2[3] = -next2[3];
    }
    func_001337F0(HHOB_MQ(self)[2], prev, HHOB_MQ(self)[0], HHOB_MQ(self)[1]);
    func_001337F0(HHOB_MQ(self)[3], HHOB_MQ(self)[0], HHOB_MQ(self)[1], next2);
}

extern void func_001331C8(float *out, float *q0, float *q1, float t); /* quaternion slerp */
extern void func_00133840(float *out, float *q0, float *q1, float *a, float *b, float t); /* squad */

#ifdef NON_MATCHING /* key seek registers: the original keeps the key in the register it was loaded into, and copies f for the forward loop */
/* Rotation track (type 4): keys {frame, x, y, z, w}, components scaled by 32000. When the
 * key changes the spline points are rebuilt; flag 4 selects squad, otherwise slerp. */
void func_001248F8(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    HHKeyCursor *cur = (HHKeyCursor *)cursor;
    short *key = cur->s;
    int frame = motion->frame.part.whole;
    int moved = 0;
    short *p, *q;
    int next, f;
    long five = 5;              /* the stride, kept in a register */
    short nx;
    float t;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - (int)five;
            q = p;
            moved = 1;
        } while (frame < p[0]);
        *cursor = p;
        key = p;
    }
    {
        short *s = key, *u;     /* the forward loop's own key copy, made before the tests */

        next = key[5];
        f = ((short *)&motion->frame)[1];
        if (f >= next) {
            if (next != motion->clip->end) {
                moved = 1;
                do {
                    u = s + (int)five;
                    next = u[(int)five];
                    s = u;
                    *cursor = u;
                } while (f >= next && next != motion->clip->end);
                key = u;
            }
        }
    }
    if (moved)
        func_001245C8(self, cursor);

    key = *cursor;
    if (key[0] == key[5])
        t = key[0];
    else
        t = (self->motion->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[5] - key[0]);

    if (self->flags & 4) {
        if (t == 0.0f)
            hhVu0CopyVector(self->quat, HHOB_MQ(self)[0]);
        else
            func_00133840(self->quat, HHOB_MQ(self)[0], HHOB_MQ(self)[1], HHOB_MQ(self)[2],
                          HHOB_MQ(self)[3], t);
    } else if (t == 0.0f) {
        self->quat[0] = key[1] / 32000.0f;
        self->quat[1] = key[2] / 32000.0f;
        self->quat[2] = key[3] / 32000.0f;
        self->quat[3] = key[4] / 32000.0f;
    } else {
        float q0[4];
        float q1[4];

        q0[0] = key[1] / 32000.0f;
        q0[1] = key[2] / 32000.0f;
        q0[2] = key[3] / 32000.0f;
        q0[3] = key[4] / 32000.0f;
        q1[0] = key[6] / 32000.0f;
        q1[1] = key[7] / 32000.0f;
        q1[2] = key[8] / 32000.0f;
        q1[3] = key[9] / 32000.0f;
        func_001331C8(self->quat, q0, q1, t);
    }
    self->flags |= 0x440000;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001248F8);
#endif

/* Scale track: linear keys {frame, x, y, z} in 1/4096 units; flag 0x200000 marks a scale
 * other than 1. */
void func_00124C20(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 4);
    float t;

    if (key[0] == key[4])
        t = key[0];
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[4] - key[0]);
    self->flags |= 0x440000;
    self->scale[0] = (t * (key[5] - key[1]) + key[1]) * (1.0f / 4096.0f);
    self->scale[1] = (t * (key[6] - key[2]) + key[2]) * (1.0f / 4096.0f);
    self->scale[2] = (t * (key[7] - key[3]) + key[3]) * (1.0f / 4096.0f);
    self->flags = (self->flags & ~0x200000)
                | ((self->scale[0] != 1.0f || self->scale[1] != 1.0f || self->scale[2] != 1.0f) << 21);
}

/* 2D position track: linear keys {frame, x, y}. */
void func_00124E00(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 3);
    float t;

    if (key[0] == key[3])
        t = key[0];
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[3] - key[0]);
    self->flags |= 0x440000;
    self->pos[0] = t * (key[4] - key[1]) + key[1];
    self->pos[1] = t * (key[5] - key[2]) + key[2];
}

extern float func_001B5010(float x);                            /* cosf */
extern float func_001B51E8(float x);                            /* sinf */

#ifdef NON_MATCHING /* the angle wrap: the original adds 0x8000 (an assembler-expanded immediate) where gcc folds ours to -32768 */
/* 2D rotation track: keys {frame, angle} (angle in pi/32768 units); slerps between the
 * Z-axis quaternions of the two keys. */
void func_00124F50(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 2);
    float q0[4];
    float q1[4];
    float t;

    if (key[0] == key[2])
        t = key[0];
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[2] - key[0]);
    q0[0] = 0.0f;
    q0[1] = 0.0f;
    q0[2] = func_001B51E8((((unsigned short)(((*cursor)[1] / 2) + 0x8000)) - 0x8000) * 3.1415926f * (1.0f / 32768.0f));
    q0[3] = func_001B5010((((unsigned short)(((*cursor)[1] / 2) + 0x8000)) - 0x8000) * 3.1415926f * (1.0f / 32768.0f));
    q1[0] = 0.0f;
    q1[1] = 0.0f;
    q1[2] = func_001B51E8((((unsigned short)(((*cursor)[3] / 2) + 0x8000)) - 0x8000) * 3.1415926f * (1.0f / 32768.0f));
    q1[3] = func_001B5010((((unsigned short)(((*cursor)[3] / 2) + 0x8000)) - 0x8000) * 3.1415926f * (1.0f / 32768.0f));
    func_001331C8(self->quat, q0, q1, t);
    self->flags |= 0x440000;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00124F50);
#endif

/* 2D scale track: linear keys {frame, x, y} in 1/4096 units. */
void func_001251D8(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 3);
    float t;

    if (key[0] == key[3])
        t = key[0];
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[3] - key[0]);
    self->flags |= 0x440000;
    self->scale[0] = (t * (key[4] - key[1]) + key[1]) * (1.0f / 4096.0f);
    self->scale[1] = (t * (key[5] - key[2]) + key[2]) * (1.0f / 4096.0f);
    self->flags = (self->flags & ~0x200000)
                | ((self->scale[0] != 1.0f || self->scale[1] != 1.0f || self->scale[2] != 1.0f) << 21);
}

/* Parent track: keys {frame, id low, id high}; id -1 detaches. */
void func_00125390(HHObject *self, int track, short **cursor)
{
    short *key = hh_object_motion_seek(self->motion, cursor, 3);
    int id = key[1] | (key[2] << 16);

    if (id == -1) {
        if (func_001234C8(self) == NULL)
            return;
        func_001214E0(self, NULL);
        return;
    }
    if (func_001234C8(self) != NULL && func_001234C8(self)->id == id)
        return;
    func_001214E0(self, func_001214A8(self, id));
}

/* Model-node parent track: keys {frame, id low, id high}; attaches to the node with that id
 * in the parent model (falling back to this object's own id). */
void func_001254D8(HHObject *self, int track, short **cursor)
{
    short *key = hh_object_motion_seek(self->motion, cursor, 3);
    int nodeid = key[1] | (key[2] << 16);
    HHObject *target;

    if (func_001234C8(self) != NULL &&
        func_001234C8(self)->objtype == HHOB_OBJTYPE_LM &&
        *(HHObject **)func_001234C8(self)->work != NULL) {
        target = func_001214A8(*(HHObject **)func_001234C8(self)->work, nodeid);
        if (target == NULL) {
            if (self->objtype == HHOB_OBJTYPE_LM && *(HHObject **)self->work != NULL)
                target = func_001214A8(*(HHObject **)func_001234C8(self)->work,
                                       (*(HHObject **)self->work)->id);
            else
                target = func_001214A8(*(HHObject **)func_001234C8(self)->work, self->id);
        }
        if (target != NULL)
            func_001214E0(self, target);
    }
}

void func_00125690(void) {
}

void func_00125698(HHObject *self, int track, short **cursor)
{
    short *key = hh_object_motion_seek(self->motion, cursor, 2);

    if (self->drawprio != key[1])
        hhObjectDrawPrioSet(self, key[1]);
}

typedef struct HHVec3P {
    float x, y, z;
} __attribute__((packed)) HHVec3P;

/* Float position key (14 bytes, unaligned vector). */
typedef struct HHPosKeyF {
    short frame;
    HHVec3P v;
} HHPosKeyF;

extern int D_001D8144;                                          /* spline position keys enabled */
extern void func_00133898(float *out, float *p1, float *p2, float *p0, float *p3, float t); /* Catmull-Rom */

#ifdef NON_MATCHING /* the forward seek loop: the original copies the key inside the loop (the exit branch's slot), ours after it */
/* Float position track: keys {frame, x, y, z}; Catmull-Rom through the neighbouring keys when
 * the object asks for it (flag 0x80000) and splines are enabled, linear otherwise. */
void func_00125760(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    HHPosKeyF *key = (HHPosKeyF *)hh_object_motion_seek(motion, cursor, 7);
    float t;

    if (key[0].frame == key[1].frame)
        t = key[0].frame;
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0].frame) / (key[1].frame - key[0].frame);

    if (t == 0.0f) {
        *(HHVec3P *)self->pos = key->v;
    } else if ((self->flags & 0x80000) && D_001D8144) {
        sceVu0FVECTOR p0, p1, p2, p3;

        *(HHVec3P *)p0 = key[-1].v;
        *(HHVec3P *)p1 = key[0].v;
        *(HHVec3P *)p2 = key[1].v;
        *(HHVec3P *)p3 = key[2].v;
        func_00133898(self->pos, p1, p2, p0, p3, t);
    } else {
        float ax, bx, ay, by, az, bz;

        __builtin_memcpy(&ax, &key[0].v.x, 4); __builtin_memcpy(&bx, &(*(HHPosKeyF **)cursor)[1].v.x, 4);
        self->pos[0] = t * (bx - ax) + ax;
        __builtin_memcpy(&ay, &(*(HHPosKeyF **)cursor)[0].v.y, 4); __builtin_memcpy(&by, &(*(HHPosKeyF **)cursor)[1].v.y, 4);
        self->pos[1] = t * (by - ay) + ay;
        __builtin_memcpy(&az, &(*(HHPosKeyF **)cursor)[0].v.z, 4); __builtin_memcpy(&bz, &(*(HHPosKeyF **)cursor)[1].v.z, 4);
        self->pos[2] = t * (bz - az) + az;
    }
    self->flags |= 0x440000;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00125760);
#endif

/* Bezier position key (38 bytes): frame, position, incoming and outgoing control points. */
typedef struct HHBezKey {
    short frame;
    HHVec3P pos;
    HHVec3P in;
    HHVec3P out;
} HHBezKey;

/* Bezier position track: cubic through key.pos, key.out, next.in and next.pos; linear when
 * the outgoing control point sits on the key. */
void func_00125A28(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    HHBezKey *key = (HHBezKey *)hh_object_motion_seek(motion, cursor, 19);
    sceVu0FVECTOR p0, p1, p2, p3;
    float t, s, b0, b1, b2, b3;
    HHVec3P *pa, *pb;

    if (key[0].frame == key[1].frame)
        t = key[0].frame;
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0].frame) / (key[1].frame - key[0].frame);
    pa = &key[0].pos;
    pb = &key[1].pos;
    *(HHVec3P *)p0 = *pa;
    *(HHVec3P *)p1 = key[0].out;
    *(HHVec3P *)p2 = key[1].in;
    *(HHVec3P *)p3 = *pb;
    if (p0[0] == p1[0] && p0[1] == p1[1] && p0[2] == p1[2]) {
        float ax, bx, ay, by, az, bz;

        __builtin_memcpy(&ax, &pa->x, 4); __builtin_memcpy(&bx, &pb->x, 4);
        self->pos[0] = t * (bx - ax) + ax;
        __builtin_memcpy(&ay, &(*(HHBezKey **)cursor)[0].pos.y, 4); __builtin_memcpy(&by, &(*(HHBezKey **)cursor)[1].pos.y, 4);
        self->pos[1] = t * (by - ay) + ay;
        __builtin_memcpy(&az, &(*(HHBezKey **)cursor)[0].pos.z, 4); __builtin_memcpy(&bz, &(*(HHBezKey **)cursor)[1].pos.z, 4);
        self->pos[2] = t * (bz - az) + az;
    } else if (p0[0] == p3[0] && p0[1] == p3[1] && p0[2] == p3[2]) {
        self->pos[0] = p0[0];
        self->pos[1] = p0[1];
        self->pos[2] = p0[2];
    } else {
        s = 1.0f - t;
        b0 = s * s * s;
        b1 = 3.0f * t * s * s;
        b2 = 3.0f * t * t * s;
        b3 = t * t * t;
        self->pos[0] = b0 * p0[0] + b1 * p1[0] + b2 * p2[0] + b3 * p3[0];
        self->pos[1] = b0 * p0[1] + b1 * p1[1] + b2 * p2[1] + b3 * p3[1];
        self->pos[2] = b0 * p0[2] + b1 * p1[2] + b2 * p2[2] + b3 * p3[2];
    }
    self->flags |= 0x440000;
}

typedef struct HHVec4P {
    float x, y, z, w;
} __attribute__((packed)) HHVec4P;

/* Float rotation key (18 bytes, unaligned quaternion). */
typedef struct HHRotKeyF {
    short frame;
    HHVec4P q;
} HHRotKeyF;

/* Float rotation track: slerp between the quaternions of the two keys. */
void func_00125D90(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    HHRotKeyF *key = (HHRotKeyF *)hh_object_motion_seek(motion, cursor, 9);
    sceVu0FVECTOR q0, q1;
    float t;

    if (key[0].frame == key[1].frame)
        t = key[0].frame;
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0].frame) / (key[1].frame - key[0].frame);
    *(HHVec4P *)q0 = key[0].q;
    *(HHVec4P *)q1 = key[1].q;
    func_001331C8(self->quat, q0, q1, t);
    self->flags |= 0x440000;
}

/* Float scale track: linear keys {frame, x, y, z} (14 bytes); flag 0x200000 marks a scale
 * other than 1. */
void func_00125F08(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    HHPosKeyF *key = (HHPosKeyF *)hh_object_motion_seek(motion, cursor, 7);
    float t;

    if (key[0].frame == key[1].frame)
        t = key[0].frame;
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0].frame) / (key[1].frame - key[0].frame);
    {
        float ax, bx, ay, by, az, bz;

        __builtin_memcpy(&ax, &key[0].v.x, 4); __builtin_memcpy(&bx, &(*(HHPosKeyF **)cursor)[1].v.x, 4);
        self->scale[0] = t * (bx - ax) + ax;
        __builtin_memcpy(&ay, &(*(HHPosKeyF **)cursor)[0].v.y, 4); __builtin_memcpy(&by, &(*(HHPosKeyF **)cursor)[1].v.y, 4);
        self->scale[1] = t * (by - ay) + ay;
        __builtin_memcpy(&az, &(*(HHPosKeyF **)cursor)[0].v.z, 4); __builtin_memcpy(&bz, &(*(HHPosKeyF **)cursor)[1].v.z, 4);
        self->scale[2] = t * (bz - az) + az;
        self->flags |= 0x440000;
    }
    self->flags = (self->flags & ~0x200000)
                | ((self->scale[0] != 1.0f || self->scale[1] != 1.0f || self->scale[2] != 1.0f) << 21);
}

#define HHOB_OBJTYPE_RP 0x5250 /* 'PR' */

/* Alpha track: linear keys {frame, alpha} (0..128); sets the sprite, particle or model
 * alpha and shows the object while alpha is non-zero. */
void func_00126110(HHObject *self, int track, short **cursor)
{
    HHMotionData *motion = self->motion;
    short *key = hh_object_motion_seek(motion, cursor, 2);
    float t;
    int alpha;

    if (key[0] == key[2])
        t = key[0];
    else
        t = (motion->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[2] - key[0]);
    alpha = t * (key[3] - key[1]) + key[1];
    if (self->objtype == HHOB_OBJTYPE_SP)
        func_00134020(*(HHObject **)self->work, 255 - alpha * 255 / 128);
    else if (self->objtype == HHOB_OBJTYPE_RP)
        func_00134020(*(HHObject **)self->work, 255 - alpha * 255 / 128);
    else if (self->objtype == HHMO_OBJTYPE)
        hhModelAlphaSet(self, -1, alpha);
    if (self->objtype == HHOB_OBJTYPE_LM)
        func_00135BB0(self, (*cursor)[1] != 0);
    else
        func_00123280(self, alpha != 0);
}

void func_00126350(HHObject *self, int track, short **cursor)
{
    short *key = hh_object_motion_seek(self->motion, cursor, 2);

    func_00123280(self, key[1] != 0);
}

void func_00126400(HHObject *self, int track, short **cursor)
{
    short *key = hh_object_motion_seek(self->motion, cursor, 3);
    int nodeid = key[1] | (key[2] * 65536);
    HHObject *node;

    if (self->ringCC->id != nodeid) {
        node = func_001214A8(self, nodeid);
        if (node != NULL)
            self->ringCC = node;
    }
}


#ifdef NON_MATCHING /* draft: the original spills most locals to the stack; register use differs throughout */
extern int hhFileSizeGet(int fh);
extern int func_001143F0(int fh, void *dst, int size);         /* read an open file */
extern int hhFileSeek(int fh, int offset, int whence);
extern void *func_001191C0(void **adi, int size);               /* hhMemAlloc (default heap) */
extern void hhMemFree(void *p);
void hhMemCommentSet(void *p, const char *comment);
extern void *func_001BD148(void *d, int c, int n);              /* memset */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern HHObject *func_001214A8(HHObject *self, int id);         /* find a hierarchy member by ID */
extern void func_00122960(HHObject *self, int f);
extern void func_001229B8(void *obj, int a, int b);
extern void func_00124120(void);                                /* no-op track handler */
void hh_object_update_chain_add(HHObject *self, int prio);
void hh_object_update_chain_del(HHObject *self);


/* User track-handler registry entry (see hhobject.c HHObjReg). */
typedef struct HHMotReg {
    unsigned short type;                /* object type the entry belongs to */
    void *message;
    HHMotTrackFunc (*lookup)(int track_type);
} HHMotReg;

extern HHMotTrackFunc D_001D8150[0x20];                         /* built-in track handlers */
extern HHMotReg D_00330BA0[];
extern int D_00215830;                                          /* registry entry count */
extern HHMotTrackFunc (*D_0021582C)(int track_type);            /* global track-handler hook */
extern int D_001D8140;
extern const char D_00201228[];

#define HHMOT_MAGIC 0x4E4D4748 /* "HGMN" */

/* Load an "HGMN" motion file from an open file: one chunk per animated hierarchy member.
 * Each chunk becomes that member's motion clip in one shared allocation (reference counted);
 * tracks get their handlers, and the extra "initial value" tracks run once immediately.
 * Returns 1 on success, 0 on a bad file. */
int func_001264E8(HHObject *self, int fh)
{
    sceVu0FVECTOR save_pos, save_quat;
    unsigned short offs[0x200];
    short kb[0x80];
    short *keyp;
    int magic;
    unsigned char count, flags;
    unsigned short extra;
    int size, base, i, maxend, step, len, j, n, k, id;
    int *mem;
    char *wp;
    unsigned char *data;
    HHMotionClip *clip;
    HHMotionData *m;
    HHObject *o;
    unsigned char *key;
    int type;
    HHMotTrackFunc h;

    maxend = 0;
    size = hhFileSizeGet(fh);
    step = 0x1000;
    if (size & 3)
        size = size / 4 * 4 + 4;
    func_001143F0(fh, &magic, 4);
    func_001143F0(fh, &count, 1);
    if (magic != HHMOT_MAGIC)
        return 0;
    if (count == 0)
        return 0;
    func_001143F0(fh, &flags, 1);
    if (flags & 1)
        func_00122910(self, 8);
    else
        func_00122960(self, 8);
    func_001143F0(fh, &extra, 2);
    base = 0;
    i = 0;
    func_001143F0(fh, offs, count * 2);
    mem = func_001191C0(0, size + count * 0xB0 - offs[0] + count * 16 + (extra - count) * 8 + 4);
    wp = (char *)(mem + 1);
    hhMemCommentSet(mem, D_00201228);
    *mem = 0;

    for (; i < count; i++) {
        if (!(flags & 0x80)) {
            if (i < count - 1)
                len = offs[i + 1] - offs[i];
            else
                len = size - offs[i];
        } else {
            /* relative offsets: each entry is the distance from the previous chunk */
            if (i < count - 1)
                len = offs[i + 1];
            else
                len = size - (base + offs[i]);
        }
        clip = (HHMotionClip *)wp;
        wp += len + 0x10;
        ((int *)clip)[0] = 0;
        ((int *)clip)[1] = 0;
        ((int *)clip)[2] = 0;
        ((float *)clip)[3] = 0.0001f;
        if (!(flags & 0x80)) {
            hhFileSeek(fh, offs[i], 0);
        } else {
            hhFileSeek(fh, offs[i] + base, 0);
            base += offs[i];
        }
        data = (unsigned char *)clip + 0x10;
        func_001143F0(fh, data, len);
        id = *(int *)data;
        o = func_001214A8(self, id);
        if (o == 0 || ((o->flags >> 15) & 1))
            continue;
        if (id == 0x4150454D)
            func_00122910(o, 8);
        if (o->motion != 0) {
            if (o->update_func == 0)
                hh_object_update_chain_del(o);
            hhVu0CopyVector(save_pos, o->motion->from_pos);
            hhVu0CopyVector(save_quat, o->motion->from_quat);
            if (--*o->motion->refcount == 0)
                hhMemFree(o->motion->refcount);
        }
        if ((int)wp & 0xF)
            wp += 0x10 - ((int)wp & 0xF);
        o->motion = (HHMotionData *)wp;
        if (o->update_func == 0)
            hh_object_update_chain_add(o, o->updateprio);
        m = o->motion;
        m->blend = 0;
        m->blend_step = 0;
        m->frame.fixed = 0;
        wp += clip->track_count * 8 + 0x98;
        m->clip = clip;
        m->refcount = mem;
        (*mem)++;
        m->step = clip->base_step;
        m->i86 = 0;
        hhVu0CopyVector(m->from_pos, save_pos);
        hhVu0CopyVector(o->motion->from_quat, save_quat);
        if (maxend < clip->end) {
            maxend = clip->end;
            step = clip->base_step;
        }

        /* animated tracks: pick each track's handler */
        data = (unsigned char *)o->motion->clip + 0x10;
        for (j = 0; j < clip->track_count; j++) {
            m = o->motion;
            key = data + m->clip->track_offset[j];
            m->tracks[j].key = key + 2;
            type = key[0];
            if (type < 0x20) {
                m->tracks[j].i0 = (int)D_001D8150[type];
                if (type == 4)
                    func_001245C8(o, (short **)&m->tracks[j].key);
                if (type == HHMOT_TRACK_MARKER)
                    o->motion->i86 = 1;
            } else if (type < 0x80) {
                for (n = 0; n < D_00215830; n++) {
                    if (D_00330BA0[n].type == o->objtype) {
                        h = D_00330BA0[n].lookup(type);
                        o->motion->tracks[j].i0 = (int)(h ? h : (HHMotTrackFunc)func_00124120);
                    }
                }
            } else if (D_0021582C != 0) {
                h = D_0021582C(type);
                o->motion->tracks[j].i0 = (int)(h ? h : (HHMotTrackFunc)func_00124120);
            }
        }

        /* initial-value tracks: build a one-shot key in kb and run the handler now */
        for (j = clip->track_count; j < clip->track_count + clip->i19; j++) {
            key = data + o->motion->clip->track_offset[j];
            n = key[1];
            type = key[0];
            for (k = 0; k <= n >> 1; k++)
                kb[k] = -1;
            k = n >> 1;
            kb[k + 1] = 0;
            func_001BCF94(&kb[k + 2], data + o->motion->clip->track_offset[j] + 2, n);
            kb[2 * k + 2] = clip->end;
            func_001BCF94((char *)kb + 0x26 + k * 4, data + o->motion->clip->track_offset[j] + 2, n);
            keyp = &kb[k + 1];
            if (type < 0x20) {
                if (type == 4)
                    func_001245C8(o, &keyp);
                D_001D8150[type](o, type, &keyp);
            } else if (type < 0x80) {
                for (n = 0; n < D_00215830; n++) {
                    if (D_00330BA0[n].type == o->objtype) {
                        h = D_00330BA0[n].lookup(type);
                        if (h)
                            h(o, type, &keyp);
                    }
                }
            } else if (D_0021582C != 0) {
                h = D_0021582C(type);
                if (h)
                    h(o, type, &keyp);
            }
        }
    }

    m = self->motion;
    if (m == 0) {
        /* no member was animated: give the root an empty motion */
        mem = func_001191C0(0, 0xD0);
        func_001BD148(mem, 0, 0xD0);
        hhMemCommentSet(mem, D_00201228);
        self->motion = (HHMotionData *)(mem + 4);
        self->motion->clip = (HHMotionClip *)(mem + 0x2C);
        self->motion->clip->track_count = 0;
        *mem = 1;
        m = self->motion;
        m->refcount = mem;
        if (self->update_func == 0) {
            hh_object_update_chain_add(self, self->updateprio);
            m = self->motion;
        }
    }
    m->clip->end = maxend;
    m->clip->base_step = step;
    m->step = step;
    self->notepend = 0;
    func_001229B8(self, 4, D_001D8140 ? 4 : 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001264E8);
#endif

typedef struct HHMotVec4 {
    float v[4];
} __attribute__((aligned(16))) HHMotVec4;

#define HHMOT_SAVEBUF ((HHMotVec4 *)0x70000000)

void func_00126F88(HHObject *self);
extern void hhObjectQuatGet(HHObject *self, float *quat);

/* Load a motion file and blend into it from the current pose over `frames` frames. */
int func_00126E28(HHObject *self, int fh, int frames)
{
    HHObject *o;
    HHMotionData *motion;
    HHMotVec4 *save;
    int n, r;
    int buf;
    float *tp;

    save = HHMOT_SAVEBUF;
    o = self;
    do {
        do {    /* a block that only changes scheduling (permuter) */
            save++;
            save[-1] = *(HHMotVec4 *)o->pos;
            hhObjectQuatGet(o, (save++)->v);
        } while (0);
        o = o->group;
    } while (o != self);

    r = func_001264E8(o, fh);
    buf = 0x70000000;   /* the scratchpad as an int: per-use address folding, as the original */
    n = 0;
    do {
        if (o->motion != 0) {
            func_00126F88(o);
            hhVu0CopyVector(o->motion->from_pos, ((HHMotVec4 *)buf)[n++].v);
            hhVu0CopyVector(o->motion->from_quat, ((HHMotVec4 *)buf)[n++].v);
            motion = o->motion;
            tp = motion->to_pos;
            *(HHMotVec4 *)tp = *(HHMotVec4 *)o->pos;
            hhObjectQuatGet(o, motion->to_quat);
            o->motion->blend_step = 0x10000 / frames;
            o->motion->blend = -(o->motion->blend_step * (frames - 1));
        } else {
            n += 2;
        }
        o = o->group;
    } while (o != self);
    return r;
}

int func_00127708(); /* the blend path calls it with self still in a0 and no argument */
void func_00127710(HHObject *self);
int func_00128748(HHObject *self, int index);
int hhObjectMotionMarkerCurrentIndexGet(HHObject *self);
int hhObjectMotionMarkerIndexGet(HHObject *self, unsigned short id);
extern void func_0011F820(void *p);                         /* note dispatch */
extern void func_00122960(HHObject *self, int f);
extern void func_001331C8(float *out, float *q0, float *q1, float t); /* quaternion slerp */

/* Per-frame motion update: run the track handlers and advance the frame (marker loops, end and
 * start wrap or stop), or step the pose blend. */
void func_00126F88(HHObject *self)
{
    HHMotionData *motion;
    unsigned char *base;
    int *frame;
    int b;
    unsigned short prev, cur;
    float t;
    int i;

    i = 0;
    if (self->motion->blend_step == 0) {
        base = (unsigned char *)self->motion->clip + 0x10;
        while (i < self->motion->clip->track_count) {
            ((HHMotTrackFunc)self->motion->tracks[i].i0)(self, base[self->motion->clip->track_offset[i]],
                                                          &self->motion->tracks[i].key);
            i++;
        }
        if (!(func_00127708(self) & 1))
            return;
        if (self->motion->clip->end == 0)
            return;
        prev = hhObjectMotionMarkerIDGet(self, hhObjectMotionMarkerCurrentIndexGet(self));
        frame = &self->motion->frame.fixed;
        *frame += self->motion->step << 4;
        cur = hhObjectMotionMarkerIDGet(self, hhObjectMotionMarkerCurrentIndexGet(self));
        if (!(self->flags & 0x10008) && (cur & 0xFF0F) == 0xFF01 && (prev & 0xFF0F) != (cur & 0xFF0F)) {
            unsigned short id = (cur & 0xF0) | 0xFF00;

            cur = prev;
            func_00128748(self, hhObjectMotionMarkerIndexGet(self, id));
            self->notepend |= 4;
            func_0011F820(self);
        } else if (*frame >= self->motion->clip->end << 16) {
            self->notepend |= 1;
            func_0011F820(self);
            if (!(self->flags & 0x10008)) {
                self->motion->frame.part.whole = 0;
            } else {
                *frame = self->motion->clip->end << 16;
                func_00127710(self);
            }
        } else if (*frame < 0) {
            self->notepend |= 1;
            func_0011F820(self);
            if (!(self->flags & 0x10008)) {
                *frame += self->motion->clip->end << 16;
                func_00122960(self, 0x10000);
            } else {
                *frame = 0;
                func_00127710(self);
            }
        }
        if (cur != prev) {
            self->notepend |= 4;
            func_0011F820(self);
            do {
                func_00122960(self, 0x10000);
            } while (0);
        }
        return;
    }

    if (!(func_00127708() & 1)) {
        motion = self->motion;
        b = motion->blend;
    } else {
        motion = self->motion;
        b = motion->blend + motion->blend_step;
    }
    t = b * (1.0f / 65536.0f);
    motion->blend = b;
    self->pos[0] = t * (motion->to_pos[0] - motion->from_pos[0]) + motion->from_pos[0];
    self->pos[1] = t * (motion->to_pos[1] - motion->from_pos[1]) + motion->from_pos[1];
    self->pos[2] = t * (motion->to_pos[2] - motion->from_pos[2]) + motion->from_pos[2];
    func_001331C8(self->quat, motion->from_quat, motion->to_quat, t);
    if (b > 0xFFFF)
        self->motion->blend_step = 0;
    self->flags |= 0x440000;
}

int func_001272F0(HHObject *self)
{
    return self->motion != 0 ? self->motion->frame.fixed : 0;
}

int func_00127308(HHObject *self)
{
    return self->motion != 0 ? self->motion->blend : 0;
}

int func_00128458(HHObject *self);

/* Set the motion frame (16.16): wrap when looping, clamp otherwise; also for the group. */
void func_00127320(HHObject *self, int frame)
{
    HHObject *o;
    HHMotionData **mp;
    HHMotionData *motion;

    if (self->motion != 0) {
        self->motion->frame.fixed = frame;
        if (func_00128458(self)) {
            motion = self->motion;
            if (motion->frame.fixed >= motion->clip->end << 16)
                motion->frame.part.whole = 0;
            if (motion->frame.fixed < 0)
                motion->frame.part.whole = motion->clip->end;
        } else {
            motion = self->motion;
            if (motion->frame.fixed >= motion->clip->end << 16)
                motion->frame.part.whole = motion->clip->end;
            if (motion->frame.fixed < 0)
                motion->frame.part.whole = 0;
        }
    }
    if ((self->flags >> 11) & 1) {
        for (o = self->group; o != self; o = o->group) {
            if (o->id == 0x4150454D || o->motion == 0)
                continue;
            o->motion->frame.fixed = frame;
            if (func_00128458(self)) {
                motion = o->motion;
                if (motion->frame.fixed >= motion->clip->end << 16)
                    motion->frame.part.whole = 0;
                if (motion->frame.fixed < 0)
                    motion->frame.part.whole = motion->clip->end;
            } else {
                motion = o->motion;
                if (motion->frame.fixed >= motion->clip->end << 16) {
                    mp = &motion;   /* (permuter) the store through &motion fixes the beql fill */
                    (*mp)->frame.part.whole = motion->clip->end;
                }
                if (motion->frame.fixed < 0)
                    motion->frame.part.whole = 0;
            }
        }
    }
}


#define HHMOT_ASSERT(e, estr, fname, msg)                                                         \
    ((e) ? 0 : (D_00215848 = estr, D_00215844 = fname, D_0021583C = D_00201258,                   \
                D_00215840 = __LINE__, func_00134B58 msg))

int func_00127490(HHObject *self, int id)
{
    int fh = func_00114700(((id & 0xFFFFFF) | 0x12000000) + self->i100);
    int mr;

    if (fh == -1)
        return 0;
    mr = func_001264E8(self, fh);
#line 1539
    HHMOT_ASSERT(mr, D_00201238, D_00201240, (D_00201270, id));
    hhFileClose(fh);
    return 1;
}

extern const char D_002012A0[];

int func_00127560(HHObject *self, const char *name)
{
    int fh = func_00114680(name);
    int mr;

    if (fh == -1)
        return 0;
    mr = func_001264E8(self, fh);
#line 1565
    HHMOT_ASSERT(mr, D_00201238, D_00201240, (D_002012A0, name));
    hhFileClose(fh);
    return 1;
}

void func_00127618(HHObject *self)
{
    func_00122910(self, 0x8);
}

void func_00127630(HHObject *self)
{
    func_00122910(self, 0x10000);
}

extern void func_00135C10(HHObject *self);

void func_00127648(HHObject *self)
{
    HHObject *o;

    self->flags |= 1;
    if (self->objtype == 0x4C4D)
        func_00135C10(self);
    if ((self->flags >> 11) & 1) {
        for (o = self->group; o != self; o = o->group) {
            if (o->id != 0x4150454D && !(o->flags & 0x2000))
                o->flags |= 1;
            if (o->objtype == 0x4C4D)
                func_00135C10(o);
        }
    }
}

int func_00127708(HHObject *self)
{
    return self->flags;
}

extern void func_00135C48(HHObject *self);

void func_00127710(HHObject *self)
{
    HHObject *o;

    self->flags &= ~1;
    if (self->objtype == 0x4C4D)
        func_00135C48(self);
    if ((self->flags >> 11) & 1) {
        for (o = self->group; o != self; o = o->group) {
            if (!(o->flags & 0x2000))
                o->flags &= ~1;
            if (o->objtype == 0x4C4D)
                func_00135C48(o);
        }
    }
}

int func_001277C8(HHObject *self)
{
    HHMotionData *m = self->motion;

    if (m == 0)
        return 0;
    return m->clip->end;
}

float func_001277E8(HHObject *self)
{
    HHMotionData *motion = self->motion;
    float speed = 0.0f;

    if (motion != 0)
        speed = (float)motion->step / motion->clip->base_step;
    return speed;
}

void func_00127828(HHObject *self, float speed)
{
    HHMotionData *motion = self->motion;
    HHMotionData *ref;
    HHObject *o;

    if (motion != 0)
        motion->step = motion->clip->base_step * speed;
    if ((self->flags >> 11) & 1) {
        o = self->group;
        if (o != self) {
            ref = motion;
            do {
                motion = o->motion;
                if (motion != 0)
                    motion->step = ref->clip->base_step * speed;
                o = o->group;
            } while (o != self);
        }
    }
}

extern void hhMemFree(void *p);

void func_001278C0(HHObject *self)
{
    HHMotionData *motion = self->motion;

    if (motion != 0) {
        if (--*motion->refcount == 0)
            hhMemFree(motion->refcount);
    }
    {
        int *sp = (int *)0x70000000;

        sp[0] = 0;
        sp[3] = 0x70000090;
        sp[1] = -1;
        sp[2] = 0;
    }
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201228);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201238);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201240);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201258);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201270);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_002012A0);

/* Motion key builder in scratchpad: tracks are appended as (type, data) runs. */
typedef struct HHMotKeyBuf {
    int count;          /* +0x00 tracks */
    int type;           /* +0x04 type of the open track (-1: none) */
    int maxframe;       /* +0x08 */
    short *wp;          /* +0x0C write pointer into data */
    int offset[16];     /* +0x10 track start, relative to data */
    int types[16];      /* +0x50 */
    short data[1];      /* +0x90 */
} HHMotKeyBuf;

#define HHMOT_KEYBUF ((HHMotKeyBuf *)0x70000000)

#ifdef NON_MATCHING /* register assignment differs (clip, size and the 0x1000 constant), and the loop reloads the track count */
/* Close the key builder: copy the tracks into a new clip and give the object a motion that plays
 * it. */
void func_00127920(HHObject *self)
{
    int size = (int)HHMOT_KEYBUF->wp - (int)HHMOT_KEYBUF->data;
    HHMotionClip *clip;
    HHMotionData *m;
    char *data;
    int i;

    clip = func_001191C0(0, HHMOT_KEYBUF->count * 8 + size + 0x1C);
    hhMemCommentSet(clip, "Motion Header");
    data = (char *)clip + HHMOT_KEYBUF->count * 8 + 0x1C;
    func_001BCF94(data, HHMOT_KEYBUF->data, size);
    clip->end = HHMOT_KEYBUF->maxframe;
    clip->track_count = HHMOT_KEYBUF->count;
    clip->base_step = 0x1000;
    func_001191C0((void **)&self->motion, HHMOT_KEYBUF->count * 8 + 0x98);
    hhMemCommentSet(self->motion, D_00201228);
    m = self->motion;
    m->step = 0x1000;
    m->blend_step = 0;
    m->clip = clip;
    m->frame.part.whole = 0;
    m->frame.part.fraction = 0;
    m->blend = 0;
    for (i = 0; i < HHMOT_KEYBUF->count; i++) {
        int type = HHMOT_KEYBUF->types[i];

        if (type < 0x20)
            self->motion->tracks[i].i0 = (int)D_001D8150[type];
        self->motion->clip->track_offset[i] = (HHMOT_KEYBUF->count + i) * 2 + 0xE;
        self->motion->tracks[i].key = data + HHMOT_KEYBUF->offset[i];
        *((char *)clip + 0x10 + self->motion->clip->track_offset[i]) = type;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127920);
#endif


#define HHMOT_KEY_TRACK(t)                                                                       \
    if (HHMOT_KEYBUF->type != (t)) {                                                             \
        HHMOT_KEYBUF->type = (t);                                                                \
        HHMOT_KEYBUF->offset[HHMOT_KEYBUF->count] = (int)HHMOT_KEYBUF->wp - (int)HHMOT_KEYBUF->data; \
        HHMOT_KEYBUF->types[HHMOT_KEYBUF->count] = HHMOT_KEYBUF->type;                           \
        HHMOT_KEYBUF->count++;                                                                   \
    }

void func_00127AF0(HHObject *self, int frame, int a, int b)
{
    HHMOT_KEY_TRACK(6);
    *HHMOT_KEYBUF->wp++ = frame;
    *HHMOT_KEYBUF->wp++ = a;
    *HHMOT_KEYBUF->wp++ = b;
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

void func_00127BB0(HHObject *self, int frame, float a, float b)
{
    HHMOT_KEY_TRACK(8);
    *HHMOT_KEYBUF->wp++ = frame;
    *HHMOT_KEYBUF->wp++ = (unsigned int)(a * 4096.0f);
    *HHMOT_KEYBUF->wp++ = (unsigned int)(b * 4096.0f);
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

void *memcpy(void *d, const void *s, unsigned int n);

typedef struct HHMotVec3 {
    float x, y, z;
} HHMotVec3;

typedef struct HHMotQuat {
    float x, y, z, w;
} HHMotQuat;

void func_00127D08(HHObject *self, int frame, float x, float y, float z)
{
    HHMotVec3 v;

    HHMOT_KEY_TRACK(12);
    v.x = x;
    v.y = y;
    v.z = z;
    *HHMOT_KEYBUF->wp++ = frame;
    memcpy(HHMOT_KEYBUF->wp, &v, sizeof(HHMotVec3));
    HHMOT_KEYBUF->wp += sizeof(HHMotVec3) / sizeof(short);
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

void func_00127E10(HHObject *self, int frame, float x, float y, float z)
{
    HHMotVec3 v;

    HHMOT_KEY_TRACK(13);
    v.x = x;
    v.y = y;
    v.z = z;
    *HHMOT_KEYBUF->wp++ = frame;
    memcpy(HHMOT_KEYBUF->wp, &v, sizeof(HHMotVec3));
    HHMOT_KEYBUF->wp += sizeof(HHMotVec3) / sizeof(short);
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

extern void func_00132EC8(float *q, int x, int y, int z); /* euler (16-bit angles) -> quaternion */

void func_00127F18(HHObject *self, int frame, int x, int y, int z)
{
    HHMotQuat q;

    HHMOT_KEY_TRACK(14);
    func_00132EC8(&q.x, x, y, z);
    *HHMOT_KEYBUF->wp++ = frame;
    memcpy(HHMOT_KEYBUF->wp, &q, sizeof(HHMotQuat));
    HHMOT_KEYBUF->wp += sizeof(HHMotQuat) / sizeof(short);
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

void func_00128038(HHObject *self, int frame, HHMotQuat *q)
{
    HHMOT_KEY_TRACK(14);
    *HHMOT_KEYBUF->wp++ = frame;
    memcpy(HHMOT_KEYBUF->wp, q, sizeof(HHMotQuat));
    HHMOT_KEYBUF->wp += sizeof(HHMotQuat) / sizeof(short);
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

void func_00128130(HHObject *self, int frame, int v)
{
    HHMOT_KEY_TRACK(7);
    *HHMOT_KEYBUF->wp++ = frame;
    *HHMOT_KEYBUF->wp++ = v;
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

void func_001281F0(HHObject *self, int frame, int v)
{
    HHMOT_KEY_TRACK(0x15);
    *HHMOT_KEYBUF->wp++ = frame;
    *HHMOT_KEYBUF->wp++ = v;
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

int func_00126E28(HHObject *self, int fh, int frames);

int hhObjectMotionLoadByNameWithIP(HHObject *self, const char *name, int frames)
{
    int fh = func_00114680(name);
    int mr;

    if (fh == -1)
        return 0;
    mr = func_00126E28(self, fh, frames);
#line 2112
    HHMOT_ASSERT(mr, D_00201238, __FUNCTION__, (D_002012A0, name));
    hhFileClose(fh);
    return 1;
}

int hhObjectMotionLoadByIDWithIP(HHObject *self, int id, int frames)
{
    int fh = func_00114700(((id & 0xFFFFFF) | 0x12000000) + self->i100);
    int mr;

    if (fh == -1)
        return 0;
    mr = func_00126E28(self, fh, frames);
#line 2140
    HHMOT_ASSERT(mr, D_00201238, __FUNCTION__, (D_00201270, id));
    hhFileClose(fh);
    return 1;
}

int func_00128458(HHObject *self)
{
    return ((self->flags >> 3) ^ 1) & 1;
}

float func_00128470(HHObject *self)
{
    float step = 0.0f;

    if (self->motion != 0)
        step = self->motion->clip->base_step / 4096.0f;
    return step;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201320);

#ifdef NON_MATCHING /* the original reloads the key pointer and clip end in the key loop's preheader (not CSE'd with the first test) */
/* 1-based index of the marker key with this ID, 0 if none. Marker keys are {frame, id} pairs
 * terminated by a frame at or past the clip end. */
int hhObjectMotionMarkerIndexGet(HHObject *self, unsigned short id)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    int i;

#line 2190
    HHMOT_ASSERT_SELF();
    motion = self->motion;
    if (motion == 0)
        return 0;

    clip = motion->clip;
    base = (unsigned char *)clip + 0x10;
    i = 0;
    while (i < clip->track_count) {
        if (base[clip->track_offset[i]] == HHMOT_TRACK_MARKER) {
            short *key = motion->tracks[i].key;
            int n = 0;

            while (key[0] < motion->clip->end) {
                if ((unsigned short)key[1] == id)
                    return n + 1;
                key += 2;
                n++;
            }
            return 0;
        }
        i++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", hhObjectMotionMarkerIndexGet);
#endif

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201350);

unsigned short hhObjectMotionMarkerIDGet(HHObject *self, int index)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    int id;
    int i;

#line 2230
    HHMOT_ASSERT_SELF();
    motion = self->motion;
    if (motion == 0)
        return 0;
    id = 0;
    if (index != 0) {
        clip = motion->clip;
        base = (unsigned char *)clip + 0x10;
        i = 0;
        while (i < clip->track_count) {
            if (base[clip->track_offset[i]] == HHMOT_TRACK_MARKER) {
                short *key = motion->tracks[i].key;

                id = key[(index - 1) * 2 + 1];
                break;
            }
            i++;
        }
    }
    return id;
}

int hhObjectMotionMarkerIndexGet(HHObject *self, unsigned short id);
int hhObjectMotionMarkerFrameGet(HHObject *self, int index);
int func_00128748(HHObject *self, int index);
void func_00127320(HHObject *self, int frame);

int func_001286F0(HHObject *self, unsigned short id)
{
    int index;

    if (self->motion == 0)
        return 0;
    index = hhObjectMotionMarkerIndexGet(self, id);
    if (index == 0)
        return 0;
    return func_00128748(self, index);
}

int func_00128748(HHObject *self, int index)
{
    int frame = hhObjectMotionMarkerFrameGet(self, index);

    if (frame < 0)
        return 0;
    func_00127320(self, frame);
    return 1;
}

int hhObjectMotionMarkerFrameGet(HHObject *self, int index)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    int i;

#line 2315
    HHMOT_ASSERT_SELF();
    motion = self->motion;
    if (motion == 0)
        return -1;
    if (index == 0)
        return 0;

    clip = motion->clip;
    base = (unsigned char *)clip + 0x10;
    i = 0;
    while (i < clip->track_count) {
        if (base[clip->track_offset[i]] == HHMOT_TRACK_MARKER) {
            short *key = motion->tracks[i].key;
            return key[(index - 1) * 2] * 65536;
        }
        i++;
    }
    return -1;
}

#ifdef NON_MATCHING /* the original reloads the key pointer and current frame for the key loop (not CSE'd with the first test) */
/* Number of marker keys at or before the current frame. */
int hhObjectMotionMarkerCurrentIndexGet(HHObject *self)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    int i, n;

#line 2350
    HHMOT_ASSERT_SELF();
    motion = self->motion;
    if (motion == 0)
        return 0;

    n = 0;
    clip = motion->clip;
    base = (unsigned char *)clip + 0x10;
    i = 0;
    while (i < clip->track_count) {
        if (base[clip->track_offset[i]] == HHMOT_TRACK_MARKER) {
            short *key = motion->tracks[i].key;

            n = 0;
            if (motion->frame.part.whole < key[0])
                break;
            do {
                key += 2;
                n++;
            } while (key[0] <= motion->frame.part.whole);
            return n;
        }
        i++;
    }
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", hhObjectMotionMarkerCurrentIndexGet);
#endif

extern short D_002BFED8, D_002BFEDA, D_001D8148;

void func_001289B0(short a, short b)
{
    D_002BFED8 = a;
    D_002BFEDA = b;
}

void func_001289C8(short v)
{
    D_001D8148 = v;
}

void func_001289D8(HHObject *self, int frame, unsigned short id)
{
    HHMOT_KEY_TRACK(HHMOT_TRACK_MARKER);
    *HHMOT_KEYBUF->wp++ = frame;
    *HHMOT_KEYBUF->wp++ = id;
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}

int func_00128B08(HHObject *self, int index, int arg);

int func_00128A98(HHObject *self, unsigned short id, int arg)
{
    int index;

    if (self->motion == 0)
        return 0;
    index = hhObjectMotionMarkerIndexGet(self, id);
    if (index == 0)
        return 0;
    return func_00128B08(self, index, arg);
}


/* Jump the group to a marker and blend from the current pose over `frames` frames. */
int func_00128B08(HHObject *self, int index, int frames)
{
    HHObject *o;
    HHMotionData *motion;
    unsigned char *base;
    int n, i;
    int buf;
    float *tp;

    buf = 0x70000000;
    n = 0;
    o = self;
    do {
        ((HHMotVec4 *)buf)[n++] = *(HHMotVec4 *)o->pos;
        tp = ((HHMotVec4 *)buf)[n++].v;
        hhObjectQuatGet(o, tp);
        o = o->group;
    } while (o != self);

    func_00128748(o, index);
    motion = o->motion;
    i = 0;
    base = (unsigned char *)motion->clip + 0x10;
    while (i < self->motion->clip->track_count) {
        ((HHMotTrackFunc)self->motion->tracks[i].i0)(self, base[self->motion->clip->track_offset[i]],
                                                      &self->motion->tracks[i].key);
        i++;
    }

    n = 0;
    o = self;
    do {
        if (o->motion != 0) {
            func_00126F88(o);
            hhVu0CopyVector(o->motion->from_pos, ((HHMotVec4 *)buf)[n++].v);
            hhVu0CopyVector(o->motion->from_quat, ((HHMotVec4 *)buf)[n++].v);
            motion = o->motion;
            tp = motion->to_pos;
            *(HHMotVec4 *)tp = *(HHMotVec4 *)o->pos;
            hhObjectQuatGet(o, motion->to_quat);
            o->motion->blend_step = 0x10000 / frames;
            o->motion->blend = -(o->motion->blend_step * (frames - 1));
        } else {
            n += 2;
        }
        o = o->group;
    } while (o != self);
    return 1;
}

/* Set the group's motion frame and blend from the current pose over `frames` frames. */
void func_00128CD8(HHObject *self, int frame, int frames)
{
    HHObject *o;
    HHMotionData *motion;
    unsigned char *base;
    int n, i;
    int buf;
    float *tp;

    buf = 0x70000000;
    n = 0;
    o = self;
    do {
        ((HHMotVec4 *)buf)[n++] = *(HHMotVec4 *)o->pos;
        tp = ((HHMotVec4 *)buf)[n++].v;
        hhObjectQuatGet(o, tp);
        o = o->group;
    } while (o != self);

    func_00127320(o, frame);
    if (self->motion != 0) {
        i = 0;
        base = (unsigned char *)self->motion->clip + 0x10;
        while (i < self->motion->clip->track_count) {
            ((HHMotTrackFunc)self->motion->tracks[i].i0)(self, base[self->motion->clip->track_offset[i]],
                                                          &self->motion->tracks[i].key);
            i++;
        }
    }
    n = 0;
    o = self;
    do {
        if (o->motion != 0) {
            o->motion->blend = 0;
            func_00126F88(o);
            hhVu0CopyVector(o->motion->from_pos, ((HHMotVec4 *)buf)[n++].v);
            hhVu0CopyVector(o->motion->from_quat, ((HHMotVec4 *)buf)[n++].v);
            motion = o->motion;
            tp = motion->to_pos;
            *(HHMotVec4 *)tp = *(HHMotVec4 *)o->pos;
            hhObjectQuatGet(o, motion->to_quat);
            o->motion->blend_step = 0x10000 / frames;
            o->motion->blend = -(o->motion->blend_step * (frames - 1));
        } else {
            n += 2;
        }
        o = o->group;
    } while (o != self);
}

int func_00128EA8(void)
{
    return 0;
}

void *hhObjectMotionControlDataGet(HHObject *self, int type)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    int i;

#line 2636
    HHMOT_ASSERT_SELF();
    motion = self->motion;
    if (motion == 0)
        return 0;

    clip = motion->clip;
    base = (unsigned char *)clip + 0x10;
    i = 0;
    while (i < clip->track_count) {
        if (base[clip->track_offset[i]] == type)
            return motion->tracks[i].key;
        i++;
    }
    return 0;
}

typedef struct HHDrawScratch {
    HHObject *root;
    int count;
} HHDrawScratch;

extern HHDrawScratch *D_00215834;

void func_00128F98(void)
{
    D_00215834 = (HHDrawScratch *)0x70004000;
    D_00215834->count = 0;
}

extern float (*func_00121C00(void *obj))[4]; /* object world matrix */

typedef struct HHMotScale {
    float x, y, z, w;
} __attribute__((aligned(16))) HHMotScale;

#ifdef NON_MATCHING /* call and load order match; the original keeps x and the product in f20 and allocates self/m/a to s2/s3/s1 */
/* Place the draw root: translate by pos (x, y) in the root's own scale, then take the object's scale. */
void func_00128FB0(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    float (*m)[4] = func_00121C00(sc->root);
    float (*a)[4];
    float x;
    HHMotScale scale;

    a = func_00121C00(sc->root);
    x = self->pos[0];
    m[3][0] = a[3][0] + x * func_00121C00(sc->root)[0][0];
    a = func_00121C00(sc->root);
    x = self->pos[1];
    m[3][1] = a[3][1] + x * func_00121C00(sc->root)[1][1];
    scale = *(HHMotScale *)self->scale;
    m[0][0] = scale.x;
    m[1][1] = scale.y;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128FB0);
#endif

#ifdef NON_MATCHING /* same shape as func_00128FB0; register allocation differs */
/* Like func_00128FB0, but the root's scale also multiplies the object's scale. */
void func_00129078(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    float (*m)[4] = func_00121C00(sc->root);
    float (*a)[4];
    float x;
    HHMotScale scale;

    a = func_00121C00(sc->root);
    x = self->pos[0];
    m[3][0] = a[3][0] + x * func_00121C00(sc->root)[0][0];
    a = func_00121C00(sc->root);
    x = self->pos[1];
    m[3][1] = a[3][1] + x * func_00121C00(sc->root)[1][1];
    scale = *(HHMotScale *)self->scale;
    m[0][0] = scale.x * func_00121C00(sc->root)[0][0];
    m[1][1] = scale.y * func_00121C00(sc->root)[1][1];
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129078);
#endif

extern void hhObjectQuatGet(HHObject *self, float *quat);

/* 2D matrix callback: rotation about z from the quaternion's z and w, then scale (x, y) and
 * translation under the draw root. */
void func_00129160(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    sceVu0FMATRIX m;
    sceVu0FVECTOR q;
    HHMotScale s;
    sceVu0FMATRIX scalem;

    s = *(HHMotScale *)self->scale;
    hhVu0UnitMatrix(scalem);
    scalem[0][0] = s.x;
    scalem[1][1] = s.y;
    hhObjectQuatGet(self, q);
    hhVu0UnitMatrix(m);
    m[1][1] = m[0][0] = 1.0f - q[2] * q[2] * 2.0f;
    m[0][1] = q[3] * q[2] * 2.0f;
    m[1][0] = -q[3] * q[2] * 2.0f;
    hhVu0MulMatrix(m, m, scalem);
    hhVu0TransMatrix(m, m, self->pos);
    hhVu0MulMatrix(self->world, func_00121C00(sc->root), m);
}

typedef struct HHMotScene {
    HHObject *camera;
} HHMotScene;
extern HHMotScene *func_00139138(void);                             /* current scene */
extern float (*func_00111B20(HHObject *camera))[4];                /* camera world-to-screen matrix */

/* Screen-space placement: project the draw root's origin and offset by pos (x, y). */
void func_00129248(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    sceVu0FMATRIX screen;
    sceVu0FVECTOR out, origin;
    float (*cam)[4];
    float (*m)[4];
    float inv_w;
    float y;

    if (func_00139138()->camera != 0) {
        cam = func_00111B20(func_00139138()->camera);
        func_00198BF0(screen);
        func_001988F8(screen, cam, func_00121C00(sc->root));
        origin[3] = 1.0f;
        origin[0] = 0.0f;
        origin[1] = 0.0f;
        origin[2] = 0.0f;
        func_001988C8(out, screen, origin);
        inv_w = 1.0f / out[3];
        out[0] = out[0] * inv_w - 2048.0f + 256.0f;
        out[1] = out[1] * inv_w - 2048.0f + 224.0f;
        m = func_00121C00(self);
        m[3][0] = out[0] + self->pos[0];
        m[3][1] = out[1] + (y = self->pos[1]); /* permuter: the temporary fixes the add registers */
    }
    self->flags |= 0x440000;
}

extern void func_00132DC8(float *q, float *dir, float *up);             /* look-at quaternion */
extern void func_00133878(float *q0, float *q1, float *q2);             /* quaternion multiply */


/* Matrix callback that aims the object at a target (+0x108) in the frame of a reference
 * object (+0x10C), keeping its own rotation on top. */
void func_00129380(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    sceVu0FMATRIX m, unused;
    HHMotScale s;
    sceVu0FMATRIX scalem, sign;
    sceVu0FVECTOR q, dir, up, eye;
    sceVu0FMATRIX inv;
    HHObject *ref, *target;

    ref = (HHObject *)self->i10C;
    s = *(HHMotScale *)ref->scale;
    hhVu0UnitMatrix(scalem);
    scalem[0][0] = s.x;
    scalem[1][1] = s.y;
    scalem[2][2] = s.z;
    hhVu0UnitMatrix(sign);
    if (s.x < 0.0f)
        sign[0][0] = -1.0f;
    else
        sign[0][0] = 1.0f;
    if (s.y < 0.0f)
        sign[1][1] = -1.0f;
    else
        sign[1][1] = 1.0f;
    if (s.z < 0.0f)
        sign[2][2] = -1.0f;
    else
        sign[2][2] = 1.0f;
    hhVu0MulMatrix(self->local, sc->root->local, unused);
    hhVu0TransMatrix(m, sign, self->pos);
    hhVu0MulMatrix(self->world, func_00121C00(sc->root), m);

    *(HHMotScale *)eye = *(HHMotScale *)self->world[3];
    target = (HHObject *)self->i108;
    dir[0] = target->world[3][0] - eye[0];
    dir[1] = target->world[3][1] - eye[1];
    dir[2] = target->world[3][2] - eye[2];
    up[0] = 1.0f;
    up[1] = 0.0f;
    up[2] = 0.0f;
    hhVu0InversMatrix(inv, ((HHObject *)self->i10C)->local);
    hhVu0ApplyMatrix(dir, inv, dir);
    func_00132DC8(q, dir, up);
    func_00133878(q, q, self->quat);
    hhQuatToMatrix(m, q);
    hhVu0MulMatrix(m, m, scalem);
    hhVu0MulMatrix(self->world, ((HHObject *)self->i10C)->local, m);
    hhVu0TransMatrix(self->world, self->world, eye);
}

/* Default matrix callback: rotation (with scale and sign when flag 0x200000 is set), then
 * translation, under the draw root. */
void func_00129598(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    sceVu0FMATRIX m, rs;
    HHMotScale s;
    sceVu0FMATRIX scalem, sign;

    if (!(self->flags & 0x200000)) {
        hhQuatToMatrix(m, self->quat);
        hhVu0MulMatrix(self->local, sc->root->local, m);
    } else {
        s = *(HHMotScale *)self->scale;
        hhVu0UnitMatrix(scalem);
        scalem[0][0] = s.x;
        scalem[1][1] = s.y;
        scalem[2][2] = s.z;
        hhVu0UnitMatrix(sign);
        if (s.x < 0.0f)
            sign[0][0] = -1.0f;
        else
            sign[0][0] = 1.0f;
        if (s.y < 0.0f)
            sign[1][1] = -1.0f;
        else
            sign[1][1] = 1.0f;
        if (s.z < 0.0f)
            sign[2][2] = -1.0f;
        else
            sign[2][2] = 1.0f;
        hhQuatToMatrix(m, self->quat);
        hhVu0MulMatrix(rs, m, sign);
        hhVu0MulMatrix(self->local, sc->root->local, rs);
        hhVu0MulMatrix(m, m, scalem);
    }
    hhVu0TransMatrix(m, m, self->pos);
    hhVu0MulMatrix(self->world, func_00121C00(sc->root), m);
}

extern void func_001239C0(HHObject *self, sceVu0FMATRIX m);            /* object world matrix (copy) */
extern void func_00133690(sceVu0FMATRIX dst, float *eye, float *target, float *up); /* look-at matrix */
extern float D_001D81D0[4];                                              /* up vector */


/* Billboard matrix callback: face the camera, then scale and translate under the draw root. */
void func_00129738(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    sceVu0FMATRIX m, rs;
    HHMotScale s;
    sceVu0FMATRIX scalem, sign, world, cam;

    s = *(HHMotScale *)self->scale;
    hhVu0UnitMatrix(scalem);
    scalem[0][0] = s.x;
    scalem[1][1] = s.y;
    scalem[2][2] = s.z;
    hhVu0UnitMatrix(sign);
    if (s.x < 0.0f)
        sign[0][0] = -1.0f;
    else
        sign[0][0] = 1.0f;
    if (s.y < 0.0f)
        sign[1][1] = -1.0f;
    else
        sign[1][1] = 1.0f;
    if (s.z < 0.0f)
        sign[2][2] = -1.0f;
    else
        sign[2][2] = 1.0f;
    func_001239C0(self, world);
    func_001239C0(func_00139138()->camera, cam);
    func_00133690(m, world[3], cam[3], D_001D81D0);
    hhVu0MulMatrix(rs, m, sign);
    hhVu0CopyMatrix(self->local, m);
    hhVu0MulMatrix(self->world, m, scalem);
    hhVu0TransMatrix(self->world, self->world, self->pos);
    hhVu0TransMatrix(self->world, self->world, func_00121C00(sc->root)[3]);
    self->flags |= 0x440000;
}

extern float D_001D81E0[4]; /* up vector */

/* As func_001298D0 with the second up vector (layer flag 0x100). */
void func_001298D0(HHObject *self)
{
    HHDrawScratch *sc = D_00215834;
    sceVu0FMATRIX m, rs;
    HHMotScale s;
    sceVu0FMATRIX scalem, sign, world, cam;

    s = *(HHMotScale *)self->scale;
    hhVu0UnitMatrix(scalem);
    scalem[0][0] = s.x;
    scalem[1][1] = s.y;
    scalem[2][2] = s.z;
    hhVu0UnitMatrix(sign);
    if (s.x < 0.0f)
        sign[0][0] = -1.0f;
    else
        sign[0][0] = 1.0f;
    if (s.y < 0.0f)
        sign[1][1] = -1.0f;
    else
        sign[1][1] = 1.0f;
    if (s.z < 0.0f)
        sign[2][2] = -1.0f;
    else
        sign[2][2] = 1.0f;
    func_001239C0(self, world);
    func_001239C0(func_00139138()->camera, cam);
    func_00133690(m, world[3], cam[3], D_001D81E0);
    hhVu0MulMatrix(rs, m, sign);
    hhVu0CopyMatrix(self->local, m);
    hhVu0MulMatrix(self->world, m, scalem);
    hhVu0TransMatrix(self->world, self->world, self->pos);
    hhVu0TransMatrix(self->world, self->world, func_00121C00(sc->root)[3]);
    self->flags |= 0x440000;
}

void func_00128FB0(HHObject *self);
void func_00129078(HHObject *self);
void func_00129160(HHObject *self);
void func_00129380(HHObject *self);
void func_00129598(HHObject *self);
void func_00129738(HHObject *self);
void func_001298D0(HHObject *self);

/* Choose the matrix callback (+0xE0) from the flags of the first ancestor that does not
 * inherit its layer (0x80). */
void func_00129A68(HHObject *self)
{
    HHObject *p;
    HHObject *o = self;
    int f;

    while (o->parent != 0 && (o->flags & 0x80))
        o = o->parent;
    f = o->flags;
    p = o->parent;
    while (p != 0 && (f & 0x80))
        p = p->parent;

    if (f & 0x40) {
        if (f & 0x100)
            self->iE0 = (int)func_001298D0;
        else
            self->iE0 = (int)func_00129738;
    } else if (f & 0x100) {
        if (p != 0 && !(p->flags & 0x100))
            self->iE0 = (int)func_00129248;
        else if (f & 0x400)
            self->iE0 = (int)func_00129160;
        else if (f & 0x200)
            self->iE0 = (int)func_00129078;
        else
            self->iE0 = (int)func_00128FB0;
    } else if (self->i108 != 0) {
        self->iE0 = (int)func_00129380;
    } else {
        self->iE0 = (int)func_00129598;
    }
    self->flags |= 0x440000;
}

/* Walk the hierarchy with a scratchpad stack of {object, dirty}: a dirty parent or an object
 * flagged 0x40000 recomputes its matrix through the callback at +0xE0. */
void func_00129BB8(HHObject *self)
{
    HHDrawScratch *top;
    int one;
    HHObject *child;

    if (D_00215834->count != 0 || (self->flags & 0x40000)) {
        self->flags &= ~0x40000;
        ((void (*)(HHObject *))self->iE0)(self);
        one = 1; /* permuter: materializes 1 before the stack pointer reload */
        top = D_00215834 - one;
        D_00215834 = top;
        top->count = 1;
    } else {
        top = D_00215834 - 1;
        D_00215834 = top;
        top->count = 0;
    }
    top->root = self;
    do { /* permuter: loop context fixes the flag store schedule */
        self->flags |= 0x400000;
        for (child = self->child; child != 0; child = child->sibling)
            func_00129BB8(child);
    } while (0);
    D_00215834++;
}



/* Rebuild self->local from the rotations of its ancestors, root first. Negative scale axes flip
 * the matching rotation row; the scale matrix itself is built but not used. */
void func_00129CA0(HHObject *self)
{
    sceVu0FMATRIX rot, scalem;
    HHMotScale sc;
    HHObject *chain[64];
    HHObject *o;
    int n, i;

    n = 0;
    for (o = self; o != 0; o = o->parent)
        chain[n++] = o;
    hhVu0UnitMatrix(self->local);
    for (i = n - 2; i >= 0; i--) {
        sc = *(HHMotScale *)chain[i]->scale;
        hhVu0UnitMatrix(scalem);
        scalem[0][0] = sc.x;
        scalem[1][1] = sc.y;
        scalem[2][2] = sc.z;
        hhQuatToMatrix(rot, chain[i]->quat);
        if (sc.x < 0.0f)
            hhVu0ScaleVector(rot[0], rot[0], -1.0f);
        if (sc.y < 0.0f)
            hhVu0ScaleVector(rot[1], rot[1], -1.0f);
        if (sc.z < 0.0f)
            hhVu0ScaleVector(rot[2], rot[2], -1.0f);
        hhVu0MulMatrix(chain[i]->local, self->local, rot);
        hhVu0CopyMatrix(self->local, chain[i]->local);
    }
}

typedef struct HHPadState {
    int buttons;
    int axis[16];
    struct {
        int angle;
        int length;
    } stick[2];
} HHPadState; /* 0x54 */

typedef struct HHPad {
    HHPadState old;     /* previous frame */
    HHPadState cur;     /* this frame */
    HHPadState trig;    /* newly pressed, cur - old */
    HHPadState release; /* newly released, old - cur */
    HHPadState extra;
} HHPad; /* 0x1A4 */

typedef struct HHPadWork {
    int frame;
    int mask[2];
} HHPadWork;

extern HHPad D_002BFEE8[2];
extern HHPadWork D_002C0230;
extern void func_00105790(void);
extern void func_00105850(void);
extern void func_00105868(void);
extern void *func_001BD148(void *d, int c, int n); /* memset */
extern float func_001B5378(float y, float x);      /* atan2f */
float sqrtf(float x);
void func_00129EB8(void);

void func_00129E10(void)
{
    int i;

    func_00105790();
    for (i = 0; i < 2; i++) {
        D_002BFEE0[i] = -1;
        func_001BD148(&D_002BFEE8[i], 0, sizeof(HHPad));
    }
    func_001BD148(&D_002C0230, 0, sizeof(HHPadWork));
    func_00129EB8();
}

void func_00129EA0(void)
{
    func_00105850();
}

void func_00129EB8(void)
{
    func_00105868();
}

#define HHPAD_ANGLE(f) ((unsigned short)(int)((f) * 32768.0f / 3.1415926f))

static inline void hhPadStickCalc(int *axis, int *stick)
{
    int v = *axis;

    if (v == 0) {
        stick[1] = 0;
        stick[0] = 0;
    } else {
        stick[1] = sqrtf(v * v * 2);
        stick[0] = HHPAD_ANGLE(func_001B5378(v, v));
    }
}

#ifdef NON_MATCHING /* the original hoists the pad base address out of the loop; one instruction short */
/* Stick angle and length; both sticks read axis[0] in the original. */
void func_00129ED0(void)
{
    int i;
    HHPadState *cur;
    int *axis;

    for (i = 0; i < 2; i++) {
        cur = &D_002BFEE8[i].cur;
        axis = &cur->axis[0];
        hhPadStickCalc(axis, &cur->stick[0].angle);
        hhPadStickCalc(axis, &cur->stick[1].angle);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129ED0);
#endif

void func_0012A068(HHPadState *d, HHPadState *a, HHPadState *b)
{
    int i;

    for (i = 0; i < 16; i++)
        d->axis[i] = a->axis[i] - b->axis[i];
    for (i = 0; i < 2; i++) {
        d->stick[i].length = a->stick[i].length - b->stick[i].length;
        d->stick[i].angle = a->stick[i].angle - b->stick[i].angle;
    }
}

void func_0012A138(HHPadState *pad)
{
    HHPadState *cur = &pad[1];
    HHPadState *d;

    d = &pad[2];
    d->buttons = cur->buttons & ~pad->buttons;
    func_0012A068(d, cur, pad);
    /* The loop context blocks the tail call, as in the original; the real source form is unknown. */
    do {
        d = &pad[3];
        d->buttons = ~cur->buttons & pad->buttons;
        func_0012A068(d, pad, cur);
    } while (0);
}

void func_0012A1B8(void)
{
    int i;

    for (i = 0; i < 2; i++)
        func_0012A138(&D_002BFEE8[i].old);
}

void func_0012A528(void);

void func_0012A200(void)
{
    int i;

    D_002C0230.frame++;
    for (i = 0; i < 2; i++) {
        HHPad *pad = &D_002BFEE8[i];
        pad->old = pad->cur;
    }
    func_00129EB8();
    func_00129ED0();
    func_0012A1B8();
    /* See func_0012A138: the original does not tail-call here either. */
    do {
        func_0012A528();
    } while (0);
}

void func_0012A340(int port, int mask)
{
    D_002BFEE0[port] = mask;
}

/* Game pad module state (pad.c): held and triggered buttons per port, stick values. */
extern unsigned short D_00215804, D_00215808, D_0021580A, D_00215816;
extern float D_00215810, D_00215818;
extern int D_0021581C, D_00215824;

int func_0012A358(int port)
{
    if (port == 0)
        return D_00215804 & D_002BFEE0[0];
    return D_00215816 & D_002BFEE0[1];
}

int func_0012A390(int port)
{
    if (port == 0)
        return D_00215808 & D_002BFEE0[0];
    return D_0021580A & D_002BFEE0[1];
}

int func_0012A3C8(int port, int which)
{
    if (port == 0) {
        if (which == 0)
            return D_00215824;
        return D_0021581C;
    }
    return 0;
}

int func_0012A3F8(int port, int which)
{
    if (port != 0)
        return 0;
    if (which == 0)
        return HHPAD_ANGLE(D_00215818);
    return HHPAD_ANGLE(D_00215810);
}

int func_0012A488(void)
{
    return 0;
}

void func_0012A490(void) {
}

int func_0012A498(void)
{
    return 0;
}

void func_0012A4A0(void) {
}

void func_0012A4A8(void) {
}

void func_0012A4B0(void) {
}

void func_0012A4B8(int port, int mask, int on)
{
    if (on)
        D_002C0230.mask[port] |= mask;
    else
        D_002C0230.mask[port] &= ~mask;
}

/* Old-as bug (see hhobject.c): without this the lui of the next %hi/%lo pair assembles as lw. */
__asm__(".align 3");

int func_0012A508(int port, int mask)
{
    return (D_002C0230.mask[port] & mask) != 0;
}

void func_0012A528(void)
{
    if (D_002C0230.frame & 1) {
        D_00215804 &= ~D_002C0230.mask[0];
        D_00215816 &= ~D_002C0230.mask[1];
    } else {
        D_00215804 |= D_002C0230.mask[0];
        D_00215816 |= D_002C0230.mask[1];
    }
}

extern int PadActSet(int port, int act, int value);

int func_0012A5B0(int port, int act, int value)
{
    return PadActSet(port, act, value);
}

/* Primitive depth bias from the draw priority (work +0x1C); used by the hhprim code that follows. */
void func_0012A5C8(HHObject *self)
{
    int *work = self->work;
    int prio = self->drawprio;

    if (prio < 0x80)
        work[7] = -(prio * 4);
    else
        work[7] = 0;
}

#ifdef NON_MATCHING /* the original reads D_00215780 gp-relative (small data), which -G0 and the old assembler cannot express */
typedef struct HHPrimBound {
    char pad0[0xC];
    short (*pt)[2];                 /* +0x0C points (x, y in 1/16 pixel) */
    float x, y;                     /* +0x10 centre */
    float r;                        /* +0x18 radius */
    char pad1C[4];
    int n;                          /* +0x20 indices */
    char pad24[4];
    unsigned short *idx;            /* +0x28 */
} HHPrimBound;

extern float D_00215780;                                        /* pixel aspect */

/* Bounding circle of a primitive's points: the centre of their box and half its larger side. */
void func_0012A5F0(HHObject *self)
{
    HHPrimBound *pd = self->work;
    unsigned short *idx = pd->idx;
    short (*pt)[2] = pd->pt;
    int x0, y0, x1, y1;
    int w, h;
    int i;

    x0 = x1 = pt[idx[0]][0];
    y0 = y1 = pt[idx[0]][1];
    for (i = 0; i < pd->n; i++) {
        int x = pt[idx[i]][0];
        int y = pt[idx[i]][1];
        if (x < x0)
            x0 = x;
        if (y < y0)
            y0 = y;
        if (x1 < x)
            x1 = x;
        if (y1 < y)
            y1 = y;
    }
    w = x1 - x0;
    h = y1 - y0;
    pd->r = (h < w ? (float)w : (float)h) * D_00215780 * 0.5f * (1.0f / 16);
    pd->x = (w / 2 + x0) / 16;
    pd->y = (h / 2 + y0) / 16;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A5F0);
#endif
