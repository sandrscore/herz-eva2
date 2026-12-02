#include "common.h"
#include "hahig/hhobject.h"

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


INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001264E8);

typedef struct HHMotVec4 {
    float v[4];
} __attribute__((aligned(16))) HHMotVec4;

#define HHMOT_SAVEBUF ((HHMotVec4 *)0x70000000)

void func_00126F88(HHObject *self);
extern void hhObjectQuatGet(HHObject *self, float *quat);

#ifdef NON_MATCHING /* the blend loop hoists 0x70000000 into a register; the original folds it per use (lui at; addu), as func_00128B08 */
/* Load a motion file and blend into it from the current pose over `frames` frames. */
int func_00126E28(HHObject *self, int fh, int frames)
{
    HHObject *o;
    HHMotionData *motion;
    HHMotVec4 *save;
    int n, r;

    save = HHMOT_SAVEBUF;
    o = self;
    do {
        save++;
        save[-1] = *(HHMotVec4 *)o->pos;
        hhObjectQuatGet(o, save->v);
        save++;
        o = o->group;
    } while (o != self);

    r = func_001264E8(o, fh);
    n = 0;
    do {
        if (o->motion != 0) {
            func_00126F88(o);
            hhVu0CopyVector(o->motion->from_pos, HHMOT_SAVEBUF[n++].v);
            hhVu0CopyVector(o->motion->from_quat, HHMOT_SAVEBUF[n++].v);
            motion = o->motion;
            *(HHMotVec4 *)motion->to_pos = *(HHMotVec4 *)o->pos;
            hhObjectQuatGet(o, motion->to_quat);
            motion = o->motion;
            motion->blend_step = 0x10000 / frames;
            motion->blend = -(motion->blend_step * (frames - 1));
        } else {
            n += 2;
        }
        o = o->group;
    } while (o != self);
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00126E28);
#endif

typedef void (*HHMotTrackFunc)(HHObject *self, int type, void *key);
int func_00127708(HHObject *self);
void func_00127710(HHObject *self);
int func_00128748(HHObject *self, int index);
int hhObjectMotionMarkerCurrentIndexGet(HHObject *self);
int hhObjectMotionMarkerIndexGet(HHObject *self, unsigned short id);
extern void func_0011F820(void *p);                         /* note dispatch */
extern void func_00122960(HHObject *self, int f);
extern void func_001331C8(float *out, float *q0, float *q1, float t); /* quaternion slerp */

#ifdef NON_MATCHING /* track loop: the original reloads motion->clip at the loop top (ours reuses the condition's load); one extra a0 copy before the blend branch */
/* Per-frame motion update: run the track handlers and advance the frame (marker loops, end and
 * start wrap or stop), or step the pose blend. */
void func_00126F88(HHObject *self)
{
    HHMotionData *motion = self->motion;
    unsigned char *base;
    int *frame;
    int b;
    unsigned short prev, cur;
    float t;
    int i;

    i = 0;
    if (motion->blend_step == 0) {
        base = (unsigned char *)motion->clip + 0x10;
        while (i < motion->clip->track_count) {
            ((HHMotTrackFunc)motion->tracks[i].i0)(self, base[motion->clip->track_offset[i]],
                                                    &motion->tracks[i].key);
            i++;
            motion = self->motion;
        }
        if (!(func_00127708(self) & 1))
            return;
        if (self->motion->clip->end == 0)
            return;
        prev = hhObjectMotionMarkerIDGet(self, hhObjectMotionMarkerCurrentIndexGet(self));
        motion = self->motion;
        frame = &motion->frame.fixed;
        *frame += motion->step << 4;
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

    if (!(func_00127708(self) & 1)) {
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
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00126F88);
#endif

int func_001272F0(HHObject *self)
{
    return self->motion != 0 ? self->motion->frame.fixed : 0;
}

int func_00127308(HHObject *self)
{
    return self->motion != 0 ? self->motion->blend : 0;
}

int func_00128458(HHObject *self);

#ifdef NON_MATCHING /* same logic; the original fills each clamp store with a branch-likely (beql/bgezl) where this emits bne plus nop */
/* Set the motion frame (16.16): wrap when looping, clamp otherwise; also for the group. */
void func_00127320(HHObject *self, int frame)
{
    HHObject *o;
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
                if (motion->frame.fixed >= motion->clip->end << 16)
                    motion->frame.part.whole = motion->clip->end;
                if (motion->frame.fixed < 0)
                    motion->frame.part.whole = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127320);
#endif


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

#ifdef NON_MATCHING /* the original reuses the motion register for the clip load */
int func_001277C8(HHObject *self)
{
    int last = 0;

    if (self->motion != 0)
        last = self->motion->clip->end;
    return last;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001277C8);
#endif

float func_001277E8(HHObject *self)
{
    HHMotionData *motion = self->motion;
    float speed = 0.0f;

    if (motion != 0)
        speed = (float)motion->step / motion->clip->base_step;
    return speed;
}

#ifdef NON_MATCHING /* the original copies the reference motion into a second register for the group loop */
void func_00127828(HHObject *self, float speed)
{
    HHMotionData *motion = self->motion;
    HHMotionData *ref;
    HHObject *o;

    if (motion != 0)
        motion->step = motion->clip->base_step * speed;
    if ((self->flags >> 11) & 1) {
        ref = motion;
        for (o = self->group; o != self; o = o->group) {
            motion = o->motion;
            if (motion != 0)
                motion->step = ref->clip->base_step * speed;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127828);
#endif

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

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127920);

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

#ifdef NON_MATCHING /* the original keeps the final write-pointer store out of the branch delay slot (lui/sw before beq, nop in the slot) */
void func_00127BB0(HHObject *self, int frame, float a, float b)
{
    HHMOT_KEY_TRACK(8);
    *HHMOT_KEYBUF->wp++ = frame;
    *HHMOT_KEYBUF->wp++ = (unsigned int)(a * 4096.0f);
    *HHMOT_KEYBUF->wp++ = (unsigned int)(b * 4096.0f);
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127BB0);
#endif

void *memcpy(void *d, const void *s, unsigned int n);

typedef struct HHMotVec3 {
    float x, y, z;
} HHMotVec3;

typedef struct HHMotQuat {
    float x, y, z, w;
} HHMotQuat;

#ifdef NON_MATCHING /* the original keeps the final write-pointer store out of the branch delay slot (lui/sw before beq, nop in the slot) */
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
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127D08);
#endif

#ifdef NON_MATCHING /* the original keeps the final write-pointer store out of the branch delay slot (lui/sw before beq, nop in the slot) */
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
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127E10);
#endif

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

#ifdef NON_MATCHING /* the original keeps the final write-pointer store out of the branch delay slot (lui/sw before beq, nop in the slot) */
void func_00128038(HHObject *self, int frame, HHMotQuat *q)
{
    HHMOT_KEY_TRACK(14);
    *HHMOT_KEYBUF->wp++ = frame;
    memcpy(HHMOT_KEYBUF->wp, q, sizeof(HHMotQuat));
    HHMOT_KEYBUF->wp += sizeof(HHMotQuat) / sizeof(short);
    if (HHMOT_KEYBUF->maxframe < frame)
        HHMOT_KEYBUF->maxframe = frame;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128038);
#endif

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

#ifdef NON_MATCHING /* the original reloads the key pointer and clip end for the key loop (not CSE'd with the first test) */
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
                if (key[1] == id)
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


#ifdef NON_MATCHING /* the original recomputes each scratchpad address from n (no strength reduction), as in hhobject.c func_0011F858 */
/* Jump the group to a marker and blend from the current pose over `frames` frames. */
int func_00128B08(HHObject *self, int index, int frames)
{
    HHObject *o;
    HHMotionData *motion;
    unsigned char *base;
    int n, i;

    n = 0;
    o = self;
    do {
        HHMOT_SAVEBUF[n++] = *(HHMotVec4 *)o->pos;
        hhObjectQuatGet(o, HHMOT_SAVEBUF[n++].v);
        o = o->group;
    } while (o != self);

    func_00128748(o, index);
    motion = o->motion;
    i = 0;
    base = (unsigned char *)motion->clip + 0x10;
    while (i < motion->clip->track_count) {
        ((HHMotTrackFunc)motion->tracks[i].i0)(self, base[motion->clip->track_offset[i]],
                                                &motion->tracks[i].key);
        i++;
        motion = self->motion;
    }

    n = 0;
    o = self;
    do {
        if (o->motion != 0) {
            func_00126F88(o);
            hhVu0CopyVector(o->motion->from_pos, HHMOT_SAVEBUF[n++].v);
            hhVu0CopyVector(o->motion->from_quat, HHMOT_SAVEBUF[n++].v);
            motion = o->motion;
            *(HHMotVec4 *)motion->to_pos = *(HHMotVec4 *)o->pos;
            hhObjectQuatGet(o, motion->to_quat);
            motion = o->motion;
            motion->blend_step = 0x10000 / frames;
            motion->blend = -(motion->blend_step * (frames - 1));
        } else {
            n += 2;
        }
        o = o->group;
    } while (o != self);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128B08);
#endif

#ifdef NON_MATCHING /* as func_00128B08: scratchpad indexing is strength-reduced here */
/* Set the group's motion frame and blend from the current pose over `frames` frames. */
void func_00128CD8(HHObject *self, int frame, int frames)
{
    HHObject *o;
    HHMotionData *motion;
    unsigned char *base;
    int n, i;

    n = 0;
    o = self;
    do {
        HHMOT_SAVEBUF[n++] = *(HHMotVec4 *)o->pos;
        hhObjectQuatGet(o, HHMOT_SAVEBUF[n++].v);
        o = o->group;
    } while (o != self);

    func_00127320(o, frame);
    motion = o->motion;
    if (motion == 0)
        goto blend;
    i = 0;
    base = (unsigned char *)motion->clip + 0x10;
    while (i < motion->clip->track_count) {
        ((HHMotTrackFunc)motion->tracks[i].i0)(self, base[motion->clip->track_offset[i]],
                                                &motion->tracks[i].key);
        i++;
        motion = self->motion;
    }

blend:
    n = 0;
    o = self;
    do {
        if (o->motion != 0) {
            o->motion->blend = 0;
            func_00126F88(o);
            hhVu0CopyVector(o->motion->from_pos, HHMOT_SAVEBUF[n++].v);
            hhVu0CopyVector(o->motion->from_quat, HHMOT_SAVEBUF[n++].v);
            motion = o->motion;
            *(HHMotVec4 *)motion->to_pos = *(HHMotVec4 *)o->pos;
            hhObjectQuatGet(o, motion->to_quat);
            motion = o->motion;
            motion->blend_step = 0x10000 / frames;
            motion->blend = -(motion->blend_step * (frames - 1));
        } else {
            n += 2;
        }
        o = o->group;
    } while (o != self);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128CD8);
#endif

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

#ifdef NON_MATCHING /* the first ancestor walk is scheduled differently (the original tests parent before loading flags) */
/* Choose the matrix callback (+0xE0) from the flags of the first ancestor that does not
 * inherit its layer (0x80). */
void func_00129A68(HHObject *self)
{
    HHObject *p;
    HHObject *o = self;
    int flags = self->flags;
    int f;
    void (*cb)(HHObject *);

    while (o->parent != 0 && (o->flags & 0x80))
        o = o->parent;
    f = o->flags;
    p = o->parent;
    while (p != 0 && (f & 0x80))
        p = p->parent;

    if (f & 0x40) {
        if (f & 0x100)
            cb = func_001298D0;
        else
            cb = func_00129738;
    } else if (f & 0x100) {
        if (p != 0 && !(p->flags & 0x100))
            cb = func_00129248;
        else if (f & 0x400)
            cb = func_00129160;
        else if (f & 0x200)
            cb = func_00129078;
        else
            cb = func_00128FB0;
    } else if (self->i108 != 0) {
        cb = func_00129380;
    } else {
        cb = func_00129598;
    }
    self->iE0 = (int)cb;
    self->flags = flags | 0x440000;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129A68);
#endif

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

extern int D_002BFEE0[2];   /* enabled button mask per port */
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

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A5F0);
