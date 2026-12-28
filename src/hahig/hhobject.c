#include "common.h"
#include "hh_assert.h"
#include "hahig/hhmem.h"
#include "hahig/hhobject.h"
#include "desktop_place.h"
#include "desktop_light.h"
#include "desktop_motion.h"

#define NULL ((void *)0)

#ifdef EVA2_DESKTOP
int desktop_place;

void desktop_place_object(HHObject *obj, int place)
{
    obj->place = place;
    if (obj->objtype == 0x5053)     /* a sprite, drawn by its primitive */
        obj->child->place = place;
}

void desktop_light_mark(HHObject *obj, int kind) { obj->light = kind; }
int desktop_light_kind(HHObject *obj) { return obj->light; }

extern int func_001095A8(void *p, int qwc);                     /* send */
extern float (*func_00111B20(HHObject *camera))[4];            /* camera world->screen matrix */

/* Tells motion.c who draws what comes next. A packet stays until the next picture is on its way. */
static void motion_send(HHObject *obj, HHObject *camera)
{
    static unsigned long long packets[2][4096][4] __attribute__((aligned(16)));
    static unsigned long long views[2][8][20] __attribute__((aligned(16)));
    static int used, view_count, half;
    static unsigned int seen;
    unsigned long long *p;
    int i;

    if (obj == NULL && camera != NULL) {        /* a new picture */
        half ^= 1;
        used = view_count = 0;
        seen = 0;
        return;
    }
    if (camera != NULL && seen != camera->number && view_count < 8) {
        float (*m)[4] = func_00111B20(camera);

        seen = camera->number;
        p = views[half][view_count++];
        p[0] = 0x1000000000008009ULL;
        p[1] = 0xE;
        p[2] = seen;
        p[3] = MOTION_CAMERA;
        for (i = 0; i < 8; i++) {
            __builtin_memcpy(&p[4 + i * 2], &m[i >> 1][(i & 1) * 2], 8);
            p[5 + i * 2] = MOTION_MATRIX;
        }
        func_001095A8(p, 10);
    }
    if (used == 4096)
        return;
    p = packets[half][used++];
    p[0] = 0x1000000000008001ULL;
    p[1] = 0xE;
    p[2] = obj != NULL ? obj->number : 0;
    p[3] = MOTION_OBJECT;
    func_001095A8(p, 2);
}

/* Show something in the wider picture although the game hides it, until the game shows or
 * hides it the next time. The game's own state stays as it is. */
void desktop_show_beside(HHObject *self, int on)
{
    HHObject *o = self;

    do {
        o->beside = on;
        o = o->group;
    } while (((self->flags >> 11) & 1) && o != self);
}
#endif

extern void func_001051D0(const char *file, int line, const char *expr);
extern int D_001D8138;
extern HHObject *D_002BF2E8;                                   /* root object */
extern void (*D_002BFBB0)(int);
extern int D_002BFBB4;
extern char *func_001BED68(char *d, const char *s, int n);     /* strncpy */
extern void func_00133318(float *angles, float *quat);        /* quaternion to Euler angles */
/* The original never tail-calls func_00133318: taking an address (here of the wrapper's
 * argument) turns sibling calls off, as GM_NO_SIBCALL does elsewhere. */
static inline void hhQuatToEuler(float *angles, float *quat)
{
    func_00133318(angles, quat);
    { void *no_sibcall_ = &angles; }
}
extern void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1); /* sceVu0CopyMatrix */
extern void func_00129A68(HHObject *obj);                       /* draw layer refresh */
extern void func_00128F98(void);
extern void func_00129BB8(HHObject *obj);
void func_00121C38(void);
/* Depth sort buffer in the scratchpad. */
typedef struct HHSortEnt { HHObject *obj; float z; } HHSortEnt;
#define HHOB_SORTBUF ((HHSortEnt *)0x70000000)
#define HHOB_OBJTYPE_DL 0x4C44 /* 'DL' */
#define HHOB_OBJTYPE_PA 0x4150 /* 'PA' */
extern const float D_00200608;                                 /* bit pattern 0x7FFFFFFF: always in front */
void func_0011F858(int prio);
extern float func_0011A390(HHObject *obj);                     /* model sort depth */
extern float func_00134AF0(HHObject *obj);                     /* 'DL' sort depth */

/* Pool block: 64 objects, then the block header. */
typedef struct HHObjBlock {
    HHObject obj[64];
    struct HHObjBlock *prev, *next;  /* +0x4C00 */
    int freecount;              /* +0x4C08 */
    HHObject *free;             /* +0x4C0C */
} HHObjBlock;
typedef struct HHVec8 { float f[4]; } __attribute__((aligned(8))) HHVec8;    /* 8-aligned copy unit */

/* Assert strings shared by several functions stay in asm until their first user is C. */
extern const char D_00200728[], D_00200758[];                  /* "self != NULL", message */
extern const char D_00200BF8[], D_00200C18[], D_00200C60[];    /* "fh != -1", by ID / by name */
extern const char D_00200C90[], D_00200CC0[];                  /* "strlen( nodename ) == 4" */
#define HHOB_ASSERT(e, estr, msg)                                                                 \
    ((e) ? 0 : (D_00215848 = estr, D_00215844 = __FUNCTION__, D_0021583C = __FILE__,               \
                D_00215840 = __LINE__, func_00134B58 msg))
#define HHOB_ASSERT_SELF() HHOB_ASSERT(self != NULL, D_00200728, (D_00200758))

extern void *func_001191C0(void **adi, int size);              /* hhMemAlloc (default heap) */
extern void hhMemCommentSet(void *p, const char *comment);
extern void *func_001BD148(void *d, int c, int n);             /* memset */
extern int func_001BE7EC(const void *s);                       /* strlen */
extern void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1); /* sceVu0ApplyMatrix */
extern void func_001333D8(float *q, sceVu0FMATRIX m);          /* matrix -> quaternion */
extern void func_00132EC8(float *q, int x, int y, int z);      /* euler (16-bit angles) -> quaternion */
extern void func_0012E410(const char *name);                   /* profile begin */
extern void func_0012E5E0(const char *name);                   /* profile end */
extern void func_00126F88(HHObject *obj);                      /* motion update */
extern int func_00114700(int id);                              /* file open by ID */
extern int func_00114680(const char *name);                    /* file open by name */
extern void hhFileClose(int fh);
typedef int (*HHObjMessage)(HHObject *self, int code, void *data);
typedef struct HHObjReg {
    short type;
    HHObjMessage message;
    void *lookup;
} HHObjReg;
extern HHObjReg D_00330BA0[];
extern int D_00215830;
extern int D_002BFAF0[16], D_002BFB30[16], D_002BFB70[16];
extern const char D_00200A68[];                                /* "obj != NULL" */
extern float func_001B51E8(float x);                           /* sinf */
extern float func_001B5010(float x);                           /* cosf */
extern int func_001433A8(const char *fmt, ...);                /* printf */
extern void func_001214E0(HHObject *self, HHObject *parent);   /* parent set */
void func_00123110(HHObject *self, float *euler, HHObject *src);
extern void hh_object_matrix_calc(HHObject *self);
void hh_object_update_chain_add(HHObject *self, int prio);
void hh_object_update_chain_del(HHObject *self);
typedef struct HHQuat { float x, y, z, w; } HHQuat;
void hhObjectQuatSet(HHObject *self, HHQuat *quat);
#define HHOB_ASSERT_E(e, msg)                                                                     \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = __FUNCTION__, D_0021583C = __FILE__,                 \
                D_00215840 = __LINE__, func_00134B58 msg))
/* Ring member whose group link points at `self`, starting the walk at `o`. */
static inline HHObject *hh_object_group_prev(HHObject *o, HHObject *self)
{
    while (o->group != self)
        o = o->group;
    return o;
}
/* A function, not a macro: cpp would drop the space in the stringized "!hhObjectIsDestroy( self )". */
static inline int hhObjectIsDestroy(HHObject *o) { return (o->flags >> 15) & 1; }
#define HHOB_OBJTYPE_LM 0x4C4D /* 'ML' */
extern void func_00120E50(HHObject *self);
extern void func_00135B78(HHObject *self, int on);
extern void func_00135BB0(HHObject *self, int on);
extern void hhObjectEulerSet(HHObject *self, int x, int y, int z);
extern void hhObjectAttach(HHObject *self, HHObject *parent, int nodeid);
#define HHOB_DRAW_OT_SIZE 256
extern HHObject *D_002BF6F0[HHOB_DRAW_OT_SIZE];               /* update chain: first object of each priority */
extern HHObject *D_002BF2F0[HHOB_DRAW_OT_SIZE];               /* draw chain: first object of each priority */
/* Object system state ("Work" in the self-test asserts). */
typedef struct HHObjWork {
    int freecount;              /* +0 free objects over all blocks */
    HHObjBlock *block;          /* +4 block list */
    HHObject *root;             /* +8 (D_002BF2E8) */
    HHObject *tail;             /* +12 list sentinel */
} HHObjWork;
#define ALLOCCOUNT 64
extern HHObjWork D_002BF2E0;
#define HHOB_INVALIDOBJTYPE 0xFFFF
extern void hhMemFree(void *p);
extern void sceVu0UnitMatrix(sceVu0FMATRIX m);                    /* sceVu0UnitMatrix */
HHObjBlock *func_00120DD0(void);
HHObject *hhObjectCreate(void);
void hhObjectGroupMasterSet(HHObject *self, HHObject *master);
/* Assert with an explicit function-name literal: func_00120E50 and hhObjectParentSet share
 * "hhObjectParentSet", so neither uses __FUNCTION__ (a separate, unshared variable). */
#define HHOB_ASSERT_FN(e, fn, msg)                                                                \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = fn, D_0021583C = __FILE__,                            \
                D_00215840 = __LINE__, func_00134B58 msg))
extern int D_002BFDC8;                                         /* destroyed objects this frame */
extern HHObject *D_002BFCC8[64];
void func_00122C40(HHObject *self, int mask, int arg);
extern void func_00133068(sceVu0FMATRIX m, float *quat);       /* quaternion -> matrix */
extern void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *tv); /* sceVu0TransMatrix */
static inline void hhVu0UnitMatrix(sceVu0FMATRIX m) { sceVu0UnitMatrix(m); }
static inline void hhVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) { sceVu0MulMatrix(m0, m1, m2); }
static inline void hhVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float *tv) { sceVu0TransMatrix(m0, m1, tv); }
static inline void hhQuatToMatrix(sceVu0FMATRIX m, float *q) { func_00133068(m, q); }
#define HHOB_HIER_MAX 64
extern int D_002BFCC0;                                         /* objects with pending notes */
extern HHObject *D_002BFBC0[64];
extern int D_002BFED0;                                         /* objects to free next frame */
extern HHObject *D_002BFDD0[64];
extern int func_001272F0(HHObject *self);                      /* current motion frame (16.16) */
void hh_object_free(HHObject *self);
HHObject *hh_object_get_by_handle(int fh);
HHObject *func_001234C8(HHObject *self);
HHObject *func_00122A38(HHObject *self);
void hh_object_draw_chain_add(HHObject *self, int prio);
void hh_object_draw_chain_del(HHObject *self);
int func_00121888(HHObject *self, float *angles);
float (*func_00121C00(HHObject *self))[4];
HHObject *func_001214A8(HHObject *self, int id);
void func_00121DD0(void);
void func_00122A10(void);
typedef struct HHScene {
    HHObject *camera;
} HHScene;
extern HHScene *func_00139138(void);
extern void func_00111B08(HHObject *camera);
extern float (*func_00111B20(HHObject *camera))[4];            /* camera world-to-screen matrix */

static inline HHSortEnt *hhSortEntry(int i)
{
    return HHOB_SORTBUF + i;
}

/* Sort the draw chain objects of priority `prio` back to front. */
void func_0011F858(int prio)
{
    HHObject *last;
    HHSortEnt t;
    int i, j;
    HHObject *o, *first;
    HHSortEnt *slot;
    int n;
    HHSortEnt *buf;
    HHObject *head;
    HHObject *save;

    first = D_002BF2F0[prio];
    if (first == NULL)
        return;
    o = first;
    n = 0;
    while (o->drawprio == prio) {
        slot = &HHOB_SORTBUF[n];
        slot->obj = o;
        if (o->objtype == HHMO_OBJTYPE) {
            slot->z = func_0011A390(o);
            n++;
        } else if (o->objtype == HHOB_OBJTYPE_DL) {
            slot->z = func_00134AF0(o);
            n++;
        } else {
            if (o->objtype == HHOB_OBJTYPE_PA)
                slot->z = D_00200608;
            else
                slot->z = 0.0f;
            n++;
        }
        o = o->dnext;
    }

    buf = HHOB_SORTBUF;
    last = HHOB_SORTBUF[n - 1].obj->dnext;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (hhSortEntry(i)->z < HHOB_SORTBUF[j].z) {
                t = *hhSortEntry(i);
                *hhSortEntry(i) = HHOB_SORTBUF[j];
                HHOB_SORTBUF[j] = t;
            }
        }
    }
    for (i = 0; i < n - 1; i++)
        buf[i].obj->dnext = buf[i + 1].obj;
    HHOB_SORTBUF[n - 1].obj->dnext = last;

    head = buf[0].obj;
    if (head != D_002BF2F0[prio]) {
        i = prio + 1;
        if (i < HHOB_DRAW_OT_SIZE) {
            save = HHOB_SORTBUF[0].obj;
            do {
                if (D_002BF2F0[i] != NULL) {
                    o = D_002BF2F0[i];
                    while (o->dnext->drawprio == i)
                        o = o->dnext;
                    o->dnext = save;
                    head = buf[0].obj;
                    break;
                }
            } while (++i < HHOB_DRAW_OT_SIZE);
        }
        D_002BF2F0[prio] = head;
    }
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200608);

#define HHOB_OBJTYPE_SP 0x5053 /* 'SP' */

#define MAXLOADOBJ 512
#define HHOB_LOAD_PENDING_MAX 16

typedef struct HHObjFileHeader {
    int i0;
    unsigned short objcount;
    unsigned short offsets[1];
} HHObjFileHeader;

typedef struct HHObjFileProperty {
    unsigned short code : 8;
    unsigned short size : 7;    /* payload length in bytes */
} HHObjFileProperty;

typedef struct HHObjFileObject {
    int id;
    unsigned short type;
    unsigned short property_count;
    HHObjFileProperty properties[1];
} HHObjFileObject;

enum HHObjLoadBuffer {
    HHOB_LOAD_NONE,
    HHOB_LOAD_MALLOC,
    HHOB_LOAD_HEAP
};

extern int hhFileSizeGet(int fh);
extern int func_001143F0(int fh, void *dst, int size);        /* read an open file */
extern int func_0011A0C0(void);
extern void *func_0014A420(unsigned int n);                  /* malloc */
extern void func_0014A530(void *buf);
extern void func_00134020(HHObject *obj, int alpha);
extern HHObject *func_0013BB10(HHObject *obj);
extern void func_00133E08(HHObject *obj, int mode);
extern void hhModelAlphaSet(HHObject *obj, int slot, int alpha);
int hhObjectDrawPrioSet(HHObject *self, int prio);
void func_00122A40(HHObject *self, int layer);
void func_00122910(HHObject *self, int flags);
void func_00123280(HHObject *self, int on);
void func_00123FB0(HHObject *self, int value);
void func_00123FC8(HHObject *self, int value);

static inline int hh_object_file_id(const signed char *data)
{
    const unsigned short *id = (const unsigned short *)data;

    return id[0] | ((unsigned int)id[1] << 16);
}

static inline int hh_object_file_signed_id(const signed char *data)
{
    const short *id = (const short *)data;

    return id[0] | (id[1] * 65536);
}

/* Create the group in file order and resolve forward references as objects arrive. */
HHObject *hh_object_get_by_handle(int fh)
{
    HHMemStat stats;
    HHObjFileObject *records[MAXLOADOBJ];
    HHObject *objects[MAXLOADOBJ];
    HHObject *pending[HHOB_LOAD_PENDING_MAX];
    int pending_id[HHOB_LOAD_PENDING_MAX];
    unsigned char *buf;
    HHObjFileHeader *mhed;
    int i, j, k;
    HHObjReg *reg;
    int pending_count;
    enum HHObjLoadBuffer allocation;
    int size = hhFileSizeGet(fh);

    func_00119E48(&stats);
    pending_count = 0;
    buf = NULL;
    allocation = HHOB_LOAD_NONE;
    if (func_0011A0C0() == 1) {
        buf = func_001191C0(NULL, size);
        allocation = HHOB_LOAD_HEAP;
        hhMemCommentSet(buf, "Object Load Temp");
    }
    if (buf == NULL) {
        allocation = HHOB_LOAD_MALLOC;
        buf = func_0014A420(size);
        if (buf == NULL) {
            buf = func_001191C0(NULL, size);
            allocation = HHOB_LOAD_HEAP;
            hhMemCommentSet(buf, "Object Load Temp");
#line 244
            HHOB_ASSERT_E(buf != NULL, ("オブジェクト読み込みテンポラリのメモリ確保に失敗しました。"));
        }
    }
    func_001143F0(fh, buf, 0);
    mhed = (HHObjFileHeader *)buf;
    if (mhed->objcount > MAXLOADOBJ)
        func_001051D0(__FILE__, 252, "mhed->objcount<=MAXLOADOBJ");

    for (i = 0; i < mhed->objcount; i++) {
        HHObject *target;
        signed char *data;
        const short *words;
        int code;

        reg = NULL;
        records[i] = (HHObjFileObject *)(buf + mhed->offsets[i]);
        for (k = 0; k < D_00215830; k++) {
            if ((unsigned short)D_00330BA0[k].type == records[i]->type) {
                reg = &D_00330BA0[k];
                break;
            }
        }
        if (reg != NULL)
            objects[i] = (HHObject *)reg->message(NULL, 0x10001, NULL);
        else
            objects[i] = hhObjectCreate();
        if (i > 0)
            hhObjectGroupMasterSet(objects[i], objects[0]);
        func_00123FC8(objects[i], (int)objects[0]);
        objects[i]->id = records[i]->id;

        for (j = 0; j < pending_count; j++) {
            if (pending_id[j] == records[i]->id) {
                func_00123FB0(pending[j], (int)objects[i]);
                pending[j] = pending[pending_count - 1];
                pending_id[j] = pending_id[pending_count - 1];
                pending_count--;
            }
        }

        data = (signed char *)(records[i]->properties + records[i]->property_count);
        for (j = 0; j < records[i]->property_count; j++) {
            code = records[i]->properties[j].code;
            words = (const short *)data;
            if (code < 0x20) {
                switch (code) {
                case 4:
                    objects[i]->quat[0] = (float)words[0] / 32000.0f;
                    objects[i]->quat[1] = (float)words[1] / 32000.0f;
                    objects[i]->quat[2] = (float)words[2] / 32000.0f;
                    objects[i]->quat[3] = (float)words[3] / 32000.0f;
                    break;
                case 6:
                    objects[i]->pos[0] = words[0];
                    objects[i]->pos[1] = words[1];
                    break;
                case 11:
                    hhObjectDrawPrioSet(objects[i], words[0]);
                    break;
                case 9:
                    target = func_001214A8(objects[0], hh_object_file_signed_id(data));
                    if (target != NULL)
                        func_001214E0(objects[i], target);
                    break;
                case 10:
                    func_00122A40(objects[i], words[0]);
                    break;
                case 12:
                    __builtin_memcpy(objects[i]->pos, data, 12);
                    break;
                case 13:
                    __builtin_memcpy(objects[i]->scale, data, 12);
                    objects[i]->flags = (objects[i]->flags & ~0x200000) |
                        ((objects[i]->scale[0] != 1.0f || objects[i]->scale[1] != 1.0f ||
                          objects[i]->scale[2] != 1.0f) << 21);
                    break;
                case 15:
                    if (objects[i]->objtype == HHOB_OBJTYPE_SP)
                        func_00134020(*(HHObject **)objects[i]->work, 255 - data[0] * 255 / 128);
                    else if (objects[i]->objtype == HHMO_OBJTYPE)
                        hhModelAlphaSet(objects[i], -1, data[0]);
                    func_00123280(objects[i], data[0] != 0);
                    break;
                case 23:
                    if (objects[i]->objtype == HHOB_OBJTYPE_PA) {
                        if (data[0] == 0)
                            func_00133E08(func_0013BB10(objects[i]), 0);
                        else
                            func_00133E08(func_0013BB10(objects[i]), 2);
                    }
                    break;
                case 17:
                    target = func_001214A8(objects[0], hh_object_file_id(data));
                    if (target != NULL)
                        objects[i]->ringCC = target;
                    break;
                case 18:
                    objects[i]->i100 = hh_object_file_id(data);
                    break;
                case 24:
                    if (func_001234C8(objects[i]) != NULL &&
                        func_001234C8(objects[i])->objtype == HHOB_OBJTYPE_LM &&
                        *(HHObject **)func_001234C8(objects[i])->work != NULL) {
                        target = func_001214A8(*(HHObject **)func_001234C8(objects[i])->work,
                                              hh_object_file_signed_id(data));
                        if (target == NULL) {
                            if (objects[i]->objtype == HHOB_OBJTYPE_LM && *(HHObject **)objects[i]->work != NULL) {
                                target = func_001214A8(*(HHObject **)func_001234C8(objects[i])->work,
                                                      (*(HHObject **)objects[i]->work)->id);
                            } else {
                                target = func_001214A8(*(HHObject **)func_001234C8(objects[i])->work,
                                                      objects[i]->id);
                            }
                        }
                        if (target != NULL)
                            func_001214E0(objects[i], target);
                    }
                    break;
                case 22:
                    target = func_001214A8(objects[0], hh_object_file_id(data));
                    if (target != NULL) {
                        func_00123FB0(objects[i], (int)target);
                    } else {
                        pending[pending_count] = objects[i];
                        pending_id[pending_count] = hh_object_file_id(data);
                        pending_count++;
                    }
                    break;
                case 25:
                    if (data[0] & 2)
                        func_00122910(objects[i], 0x80000);
                    break;
                }
            } else if (code < 0x80 && reg != NULL) {
                reg->message(objects[i], code, data);
            } else {
                for (k = 0; k < 16; k++) {
                    if (D_002BFB30[k] <= code && code <= D_002BFB70[k]) {
                        void (*callback)(HHObject *, int, void *) =
                            (void (*)(HHObject *, int, void *))D_002BFAF0[k];
                        callback(objects[i], code - 0x80, data);
                    }
                }
            }
            data += records[i]->properties[j].size;
        }
        if (reg != NULL)
            reg->message(objects[i], 0x10002, NULL);
    }

    switch (allocation) {
    case HHOB_LOAD_MALLOC:
        func_0014A530(buf);
        break;
    case HHOB_LOAD_HEAP:
        hhMemFree(buf);
        break;
    default:
        func_001051D0(__FILE__, 465, "0");
        break;
    }
    return objects[0];
}

/* Insert into the update chain after the last object of priority `prio`. */
void hh_object_update_chain_add(HHObject *self, int prio)
{
    HHObject *o, *n;
    int p;

#line 483
    HHOB_ASSERT_E(self != NULL, ("ヌルオブジェクトが渡されました"));
#line 485
    HHOB_ASSERT_E(1 <= prio && prio < HHOB_DRAW_OT_SIZE-1, ("プライオリティの数値(%d)が異常です。1<=n<%dが有効です。", prio, HHOB_DRAW_OT_SIZE-1));
    if (D_002BF6F0[prio] == NULL) {
        D_002BF6F0[prio] = self;
        for (p = prio - 1; p >= 0; p--) {
            if (D_002BF6F0[p] != NULL) {
                o = D_002BF6F0[p];
                while (o->unext->updateprio == p)
                    o = o->unext;
                self->unext = o->unext;
                o->unext = self;
                return;
            }
        }
    } else {
        o = D_002BF6F0[prio];
        while (o->unext->updateprio == prio)
            o = o->unext;
        self->unext = o->unext;
        o->unext = self;
    }
}

void hh_object_update_chain_del(HHObject *self)
{
    int prio = self->updateprio;
    HHObject *o, *n;
    int p;

#line 534
    HHOB_ASSERT_E(self != NULL, ("ヌルオブジェクトが渡されました"));
#line 536
    HHOB_ASSERT_E(1 <= prio && prio < HHOB_DRAW_OT_SIZE-1, ("プライオリティの数値(%d)が異常です。1<=n<%dが有効です。", prio, HHOB_DRAW_OT_SIZE-1));
    if (D_002BF6F0[prio] == self) {
        for (p = prio - 1; p >= 0; p--) {
            if (D_002BF6F0[p] != NULL) {
                for (o = D_002BF6F0[p]; o->unext->updateprio == p; o = o->unext)
                    ;
                o->unext = self->unext;
                n = self->unext;
                D_002BF6F0[prio] = n->updateprio == prio ? n : NULL;
                return;
            }
        }
    } else {
        for (o = D_002BF6F0[prio]; o->unext != self; o = o->unext)
            ;
        o->unext = self->unext;
    }
}

/* Insert into the draw chain after the last object of priority `prio` (higher priorities first). */
void hh_object_draw_chain_add(HHObject *self, int prio)
{
    HHObject *o, *n;
    int p;

#line 585
    HHOB_ASSERT_E(self != NULL, ("ヌルオブジェクトが渡されました"));
#line 587
    HHOB_ASSERT_E(1 <= prio && prio < HHOB_DRAW_OT_SIZE-1, ("プライオリティの数値(%d)が異常です。1<=n<%dが有効です。", prio, HHOB_DRAW_OT_SIZE-1));
    if (D_002BF2F0[prio] == NULL) {
        D_002BF2F0[prio] = self;
        for (p = prio + 1; p < HHOB_DRAW_OT_SIZE; p++) {
            if (D_002BF2F0[p] != NULL) {
                o = D_002BF2F0[p];
                while (o->dnext->drawprio == p)
                    o = o->dnext;
                self->dnext = o->dnext;
                o->dnext = self;
                return;
            }
        }
    } else {
        o = D_002BF2F0[prio];
        while (o->dnext->drawprio == prio)
            o = o->dnext;
        self->dnext = o->dnext;
        o->dnext = self;
    }
}

void hh_object_draw_chain_del(HHObject *self)
{
    int prio = self->drawprio;
    HHObject *o, *n;
    int p;

#line 648
    HHOB_ASSERT_E(self != NULL, ("ヌルオブジェクトが渡されました"));
#line 650
    HHOB_ASSERT_E(1 <= prio && prio < HHOB_DRAW_OT_SIZE-1, ("プライオリティの数値(%d)が異常です。1<=n<%dが有効です。", prio, HHOB_DRAW_OT_SIZE-1));
    if (D_002BF2F0[prio] == self) {
        for (p = prio + 1; p < HHOB_DRAW_OT_SIZE; p++) {
            if (D_002BF2F0[p] != NULL) {
                for (o = D_002BF2F0[p]; o->dnext->drawprio == p; o = o->dnext)
                    ;
                o->dnext = self->dnext;
                n = self->dnext;
                D_002BF2F0[prio] = n->drawprio == prio ? n : NULL;
                return;
            }
        }
    } else {
        for (o = D_002BF2F0[prio]; o->dnext != self; o = o->dnext)
            ;
        o->dnext = self->dnext;
    }
}

/* hh_object_free calls the assert reporter as a void function (an asm label for the same symbol):
 * with the int declaration gcc keeps the line store below the others. */
extern void hh_assert_v(const char *fmt, ...) __asm__("func_00134B58");
#define HHOB_ASSERT_V(e, msg)                                                                     \
    ((e) ? (void)0 : (D_00215848 = #e, D_00215844 = __FUNCTION__, D_0021583C = __FILE__,           \
                      D_00215840 = __LINE__, hh_assert_v msg))
/* Return an object to its pool block; an all-free block goes back to the heap. */
void hh_object_free(HHObject *self)
{
    HHObjBlock *blk;

#line 723
    HHOB_ASSERT_V(self != NULL, ("ヌルオブジェクトが渡されました"));
#line 725
    HHOB_ASSERT_V(self->objtype != HHOB_INVALIDOBJTYPE, ("無効なオブジェクトが渡されました"));
    if (self->free_func != NULL)
        self->free_func(self, self->work);
    hhObjectGroupMasterSet(self, NULL);
    if (self->motion != NULL) {
        int *rc = ((HHMotionData *)self->motion)->refcount;
        if (--*rc == 0)
            hhMemFree(rc);
    }
    blk = D_002BF2E0.block;
    self->prev->next = self->next;
    self->objtype = HHOB_INVALIDOBJTYPE;
    self->next->prev = self->prev;
    while (self < blk->obj || self >= &blk->obj[64]) {
#line 763
        HHOB_ASSERT_V(blk->next != NULL, ("オブジェクトプールのリンクが破壊されました "));
        blk = blk->next;
    }
    if (blk->freecount == 0)
        self->next = NULL;
    else
        self->next = blk->free;
    blk->freecount++;
    blk->free = self;
    D_002BF2E0.freecount++;
    if (blk->freecount == 64) {
        blk->prev->next = blk->next;
        if (blk->next != NULL)
            blk->next->prev = blk->prev;
        hhMemFree(blk);
        D_002BF2E0.freecount -= 64;
    }
}

/* New pool block with its 64 objects threaded into a free list. */
HHObjBlock *func_00120DD0(void)
{
    HHObjBlock *blk = func_001191C0(NULL, sizeof(HHObjBlock));
    int i;

    hhMemCommentSet(blk, "Object Block");
    blk->next = NULL;
    blk->free = blk->obj;
    blk->freecount = 64;
    for (i = 62; i >= 0; i--)
        blk->obj[i].next = &blk->obj[i + 1];
    blk->obj[63].next = NULL;
    return blk;
}

/* Mark destroyed: queue for freeing, leave the chains, hand children to the root, unlink from
 * the parent, notify (2). */
void func_00120E50(HHObject *self)
{
    HHObject *n, *ob;

    self->flags |= 0x8000;
    if (D_002BFDC8 < 64)
        D_002BFCC8[D_002BFDC8++] = self;
    if (self->draw_func != NULL)
        hh_object_draw_chain_del(self);
    if (self->update_func != NULL || self->motion != NULL)
        hh_object_update_chain_del(self);
    {
        HHObject *child = self->child;

        if (child == NULL)
            goto children_done;
        ob = child;
        do {
            /* Reparenting changes the sibling links. */
            n = ob->sibling;
            func_001214E0(ob, D_002BF2E0.root);
            ob = n;
        } while (ob != NULL);
    }
children_done:
    if (self->parent != NULL) {
        ob = self->parent->child;
        if (ob == self)
            self->parent->child = self->sibling;
        else {
            while (ob->sibling != self) {
                ob = ob->sibling;
#line 867
                HHOB_ASSERT_FN(ob != NULL, "hhObjectParentSet", ("オブジェクトのリンクが壊れています"));
            }
            ob->sibling = self->sibling;
        }
    }
    func_00122C40(self, 2, 0);
}

/* Register an object type (handlers looked up by the loader). */
void func_00120FF8(int type, void *a, void *b)
{
    D_00330BA0[D_00215830].type = type;
    D_00330BA0[D_00215830].message = (HHObjMessage)a;
    D_00330BA0[D_00215830].lookup = b;
    D_00215830++;
}

HHObject *hhObjectCreate(void)
{
    HHObjBlock *blk;
    HHObject *obj;

    if (D_002BF2E0.freecount == 0) {
        blk = D_002BF2E0.block;
        while (blk->next != NULL)
            blk = blk->next;
        blk->next = func_00120DD0();
        blk->next->prev = blk;
        D_002BF2E0.freecount += ALLOCCOUNT;
        blk = blk->next;
    } else {
        blk = D_002BF2E0.block;
        while (blk != NULL && blk->freecount == 0)
            blk = blk->next;
    }
#line 943
    HHOB_ASSERT_E(blk != NULL, ("オブジェクトを確保する空きがありません "));
#line 945
    HHOB_ASSERT_E(blk->freecount <= ALLOCCOUNT, ("オブジェクトプールブロックが破壊されました "));
    obj = blk->free;
    D_002BF2E0.freecount--;
    if (--blk->freecount != 0)
        blk->free = obj->next;
    else {
#line 958
        HHOB_ASSERT_E(obj->next == NULL, ("オブジェクトプールブロックが破壊されました"));
    }
    func_001BD148(obj, 0, sizeof(HHObject));
    sceVu0UnitMatrix(obj->world);
    sceVu0UnitMatrix(obj->local);
    obj->scale[0] = 1.0f;
    obj->scale[1] = 1.0f;
    obj->scale[2] = 1.0f;
    obj->quat[3] = 1.0f;
    obj->drawprio = 0x80;
    obj->flags |= 0x440000;
    obj->updateprio = 0x40;
    obj->group = obj;
    obj->ringCC = obj;
#ifdef EVA2_DESKTOP
    obj->place = desktop_place;
    obj->beside = 0;
    {
        static unsigned int number;

        obj->number = ++number;
    }
#endif
    func_00129A68(obj);
    func_001214E0(obj, D_002BF2E0.root);
    obj->next = D_002BF2E0.root->next;
    D_002BF2E0.root->next->prev = obj;
    D_002BF2E0.root->next = obj;
    obj->prev = D_002BF2E0.root;
    return obj;
}

void hhObjectDestroy(HHObject *self)
{
    HHObject *o;

#line 996
    HHOB_ASSERT_SELF();
#line 998
    HHOB_ASSERT_E(!hhObjectIsDestroy( self ), ("２重解放を行いました"));
    func_00120E50(self);
    if ((self->flags >> 11) & 1)
        for (o = self->group; o != self; o = o->group)
            func_00120E50(o);
}

void func_001213D8(HHObject *self, int on)
{
    HHObject *o;
    int b = on != 0;

#ifdef EVA2_DESKTOP
    desktop_show_beside(self, 0);
#endif
    self->flags = (self->flags & ~0x10) | (b << 4);
    if (self->objtype == HHOB_OBJTYPE_LM)
        func_00135B78(self, b);
    if ((self->flags >> 11) & 1) {
        for (o = self->group; o != self; o = o->group) {
            o->flags = (o->flags & ~0x10) | (b << 4);
            if (o->objtype == HHOB_OBJTYPE_LM)
                func_00135B78(o, b);
        }
    }
}

/* Find the object with `id` in self's group ring. */
HHObject *func_001214A8(HHObject *self, int id)
{
    HHObject *o = self;

    do {
        if (o->id == id)
            return o;
        o = o->group;
    } while (o != self);
    return NULL;
}

/* hhObjectParentSet shares the reparenting diagnostic with the destroy loop. */
extern const char D_00200848[], D_00200870[];
#define HHOB_ASSERT_PS(e, estr, msg)                                                              \
    ((e) ? 0 : (D_00215848 = estr, D_00215844 = "hhObjectParentSet", D_0021583C = __FILE__,                 \
                D_00215840 = __LINE__, func_00134B58 msg))
/* Reparent self as the first child of parent (the root when parent is NULL). Keeping the work
 * inside one if stops gcc from tail-calling the draw layer refresh.
 *
 * Allowed exception to the no-hacks rule (notes/MATCH_AUDIT.md): the root's self-assignment
 * does nothing, and gcc deletes it after using it to choose the old parent's register. */
void func_001214E0(HHObject *self, HHObject *parent)
{
    HHObject *obj;

#line 1089
    HHOB_ASSERT_PS(self != NULL, D_00200728, (D_00200758));
#line 1091
    HHOB_ASSERT_PS(self->objtype != HHOB_INVALIDOBJTYPE, D_00200848, (D_00200870));
    if (self != parent && self->parent != parent) {
        if (parent == NULL) {
            func_001214E0(self, D_002BF2E8);
            return;
        }
        if (self->parent != NULL) {
            D_002BF2E8 = D_002BF2E8;    /* no effect: see above */
            obj = self->parent->child;
            if (obj == self)
                self->parent->child = self->sibling;
            else {
                while (obj->sibling != self) {
                    obj = obj->sibling;
#line 1127
                    HHOB_ASSERT_PS(obj != NULL, D_00200A68, ("オブジェクトのリンクが壊れています"));
                }
                obj->sibling = self->sibling;
            }
        }
        self->parent = parent;
        if (parent != NULL) {
            self->sibling = parent->child;
            parent->child = self;
        } else
            self->sibling = NULL;
        func_00129A68(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200A68);

void hhObjectQuatGet(HHObject *self, float *quat)
{
#line 1156
    HHOB_ASSERT_SELF();
    *(HHVec8 *)quat = *(HHVec8 *)self->quat;
}

void hhObjectQuatSet(HHObject *self, HHQuat *quat)
{
#line 1172
    HHOB_ASSERT_SELF();
#line 1175
    HHOB_ASSERT_E(quat->x != 0.0f || quat->y != 0.0f || quat->z != 0.0f || quat->w != 0.0f, ("無効なクォータニオンが設定されました"));
    *(HHQuat *)self->quat = *quat;
    self->flags |= 0x440000;
}

int func_00121888(HHObject *self, float *angles)
{
    hhQuatToEuler(angles, self->quat);
}

/* Rotation as 16-bit angles (0x8000 = pi). */
void func_001218B0(HHObject *self, int *ang)
{
    float q[4];

    func_00121888(self, q);
    ang[0] = (unsigned short)(int)(q[0] * 32768.0f / 3.1415927f);
    ang[1] = (unsigned short)(int)(q[1] * 32768.0f / 3.1415927f);
    ang[2] = (unsigned short)(int)(q[2] * 32768.0f / 3.1415927f);
}

void hhObjectRotVecSet(HHObject *self, float *rvec)
{
#line 1231
    HHOB_ASSERT_SELF();
#line 1233
    HHOB_ASSERT_E(rvec != NULL, ("角度指定ベクトルに NULL が渡されました"));
    hhObjectEulerSet(self, (unsigned short)(int)(rvec[0] * 32768.0f / 3.1415927f),
                     (unsigned short)(int)(rvec[1] * 32768.0f / 3.1415927f),
                     (unsigned short)(int)(rvec[2] * 32768.0f / 3.1415927f));
    self->flags |= 0x440000;
}

/* World position. */
void func_00121AA8(HHObject *self, float *pos)
{
    float o[4];

    func_001BD148(o, 0, sizeof(o));
    o[3] = 1.0f;
    sceVu0ApplyMatrix(pos, func_00121C00(self), o);
}

/* Euler angles of the local rotation. */
void func_00121B08(HHObject *self, float *angles)
{
    float q[4];

    func_001333D8(q, self->local);
    hhQuatToEuler(angles, q);
}

void hhObjectEulerSet(HHObject *self, int x, int y, int z)
{
#line 1293
    HHOB_ASSERT_SELF();
    func_00132EC8(self->quat, x, y, z);
    self->flags |= 0x440000;
}

float (*func_00121C00(HHObject *self))[4]
{
    return self->world;
}

int func_00121C08(void)
{
    if (D_001D8138 == 0) {
        func_00121C38();
        func_00121DD0();
    }
}

/* Dispatch pending notes 1 and 4 (from the queue, or from every object when it overflowed). */
#define HHOB_NOTE_DISPATCH(o)                                                                     \
    if (!(((o)->flags >> 12) & 1) && !(((o)->flags >> 15) & 1)) {                                \
        pend = (o)->notepend;                                                                     \
        if ((unsigned short)(pend & 1)) {                                                         \
            func_00122C40((o), 1, 0);                                                             \
            pend = (o)->notepend &= ~1;                                                           \
        }                                                                                         \
        if (pend & 4) {                                                                           \
            func_00122C40((o), 4, 0);                                                             \
            (o)->notepend &= ~4;                                                                  \
        }                                                                                         \
    }
void func_00121C38(void)
{
    HHObject *o, *n;
    unsigned short pend;
    int i;

    if (D_002BFCC0 < 64) {
        for (i = 0; i < D_002BFCC0; i++) {
            o = D_002BFBC0[i];
            HHOB_NOTE_DISPATCH(o)
        }
    } else {
        for (o = D_002BF2E8->next; o->next != NULL; o = n) {
            n = o->next;
            HHOB_NOTE_DISPATCH(o)
        }
    }
    D_002BFCC0 = 0;
}

/* Per-frame update: free objects destroyed last frame, queue this frame's for the next one
 * (0x4000), then run the update chain. */
void func_00121DD0(void)
{
    HHObject *o = D_002BF2E0.root->next;
    HHObject *n;
    int i;

    if (D_002BFDC8 < 64 && D_002BFED0 < 64) {
        for (i = 0; i < D_002BFED0; i++) {
            o = D_002BFDD0[i];
            if (!((o->flags >> 12) & 1) && ((o->flags >> 15) & 1))
                hh_object_free(o);
        }
        D_002BFED0 = 0;
        for (i = 0; i < D_002BFDC8; i++) {
            o = D_002BFCC8[i];
            if (!((o->flags >> 12) & 1) && ((o->flags >> 15) & 1)) {
                o->flags |= 0x4000;
                if (D_002BFED0 < 64)
                    D_002BFDD0[D_002BFED0++] = o;
            }
        }
        D_002BFDC8 = 0;
    } else {
        D_002BFDC8 = 0;
        D_002BFED0 = 0;
        for (; o->next != NULL; o = n) {
            n = o->next;
            if (!((o->flags >> 12) & 1) && ((o->flags >> 15) & 1)) {
                if (!(o->flags & 0x4000)) {
                    o->flags |= 0x4000;
                    if (D_002BFED0 < 64)
                        D_002BFDD0[D_002BFED0++] = o;
                } else
                    hh_object_free(o);
            }
        }
    }
    for (o = D_002BF2E0.root->unext; o->unext != NULL; o = n) {
        n = o->unext;
        if (!((o->flags >> 12) & 1) && o->update_func != NULL)
            o->update_func(o, o->userparam);
    }
}

/* Motion update of every object on the motion list. */
int func_00122000(void)
{
    HHObject *o, *n;

    func_0012E410("HahiGMotion");
    for (o = D_002BF2E8->unext; o->unext != NULL; o = n) {
        n = o->unext;
        if (!((o->flags >> 12) & 1) && o->motion != NULL)
            func_00126F88(o);
    }
    func_0012E5E0("HahiGMotion");
}

extern int D_002BF2D8[2];
extern int D_0021582C;
extern HHObject *D_002BFBB8;
extern void func_0011F818(void);
void func_00122880(HHObject *self, void (*on)(HHObject *, void *));
void hhObjectUpdatePrioSet(HHObject *self, unsigned int prio);

#ifdef __UINTPTR_TYPE__
typedef __UINTPTR_TYPE__ HHObjAddress __attribute__((__may_alias__));
#else
typedef __SIZE_TYPE__ HHObjAddress;
#endif

/* The first two objects in the initial block are the root and tail sentinels. */
static inline void hh_object_set_free_head(HHObjBlock *blk, int index)
{
    HHObject *first = &blk->obj[index];

    __builtin_memcpy(&blk->free, &first, sizeof(first));
}

void func_00122088(void)
{
    typedef HHObject sHOBJECT;
    HHObjBlock *blk;
    int i, empty;
    HHObject **draw;
    HHObject **update;
    HHObject *obj;
    HHObjAddress *tailWork;

    func_001433A8("hhobject %d \n", sizeof(sHOBJECT));
    if (!(sizeof( sHOBJECT ) % 16 == 0)) {
        D_00215848 = "sizeof( sHOBJECT ) % 16 == 0";
        D_00215844 = "hhObjectInit";
        D_0021583C = __FILE__;
        D_00215840 = __LINE__;
        func_00134B58("sHOBJECTのサイズが16の倍数になっていません。");
    }
    blk = func_00120DD0();
    D_002BF2E0.block = blk;
    D_002BF2E0.freecount = ALLOCCOUNT - 2;
    D_002BF2E0.root = &blk->obj[0];
    func_001BD148(D_002BF2E0.root, 0, sizeof(HHObject));
    D_002BF2E0.tail = &blk->obj[1];
    func_001BD148(D_002BF2E0.tail, 0, sizeof(HHObject));
    D_002BF2E0.root->next = D_002BF2E0.tail;
    D_002BF2E0.root->dnext = D_002BF2E0.tail;
    D_002BF2E0.root->unext = D_002BF2E0.tail;
    D_002BF2E0.root->iE0 = (int)func_0011F818;
    hhVu0UnitMatrix(D_002BF2E0.root->world);
    hhVu0UnitMatrix(D_002BF2E0.root->local);
    D_002BF2E0.root->flags |= 0x100;
    D_002BF2E0.tail->prev = D_002BF2E0.root;
    D_002BF2D8[0] = -1;
    D_002BF2D8[1] = -2;
    blk->freecount -= 2;
    D_002BF2E0.tail->iE0 = (int)func_0011F818;
    tailWork = (HHObjAddress *)&D_002BF2E0.tail->work;
    *tailWork = (HHObjAddress)&D_002BF2D8[1];
    D_002BF2E0.root->work = &D_002BF2D8[0];
    i = 0;
    hh_object_set_free_head(blk, 2);
    D_00215830 = 0;
    D_0021582C = 0;
    for (; i < HHOB_DRAW_OT_SIZE; i++) {
        D_002BF2F0[i] = NULL;
        D_002BF6F0[i] = NULL;
    }

    draw = D_002BF2F0;
    update = D_002BF6F0;
    draw[255] = D_002BF2E0.root;
    update[0] = D_002BF2E0.root;
    D_002BF2E0.root->drawprio = 255;
    D_002BF2E0.root->updateprio = 0;
    draw[0] = D_002BF2E0.tail;
    update[255] = D_002BF2E0.tail;
    D_002BF2E0.tail->drawprio = 0;
    D_002BF2E0.tail->updateprio = 255;

    empty = -1;
    for (i = 15; i >= 0; i--)
        D_002BFB70[i] = empty;
    obj = hhObjectCreate();
    D_002BFBB8 = obj;
    func_00122880(D_002BFBB8, (void (*)(HHObject *, void *))func_00122000);
    hhObjectUpdatePrioSet(D_002BFBB8, 0x80);
    D_002BFBB0 = NULL;
    D_002BFBB4 = 0;
    D_002BFCC0 = 0;
    D_002BFDC8 = 0;
    D_002BFED0 = 0;
}

void func_001222C8(void) {
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200BF8);

HHObject *hhObjectGetByID(int id)
{
    int fh = func_00114700((id & 0xFFFFFF) | 0x11000000);
    HHObject *obj;

#line 1678
    HHOB_ASSERT(fh != -1, D_00200BF8, (D_00200C18, id));
    obj = hh_object_get_by_handle(fh);
    hhFileClose(fh);
    return obj;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200C18);

HHObject *hhObjectGetByName(const char *name)
{
    int fh = func_00114680(name);
    HHObject *obj;

#line 1698
    HHOB_ASSERT(fh != -1, D_00200BF8, (D_00200C60, name));
    obj = hh_object_get_by_handle(fh);
    hhFileClose(fh);
    return obj;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200C60);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200C90);

HHObject *hhObjectNodeFindByName(HHObject *self, const unsigned char *nodename)
{
#line 1719
    HHOB_ASSERT(func_001BE7EC(nodename) == 4, D_00200C90, (D_00200CC0));
    return func_001214A8(self, (nodename[3] << 24) | (nodename[0] | ((nodename[1] << 8) | (nodename[2] << 16))));
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200CC0);

void hhObjectGroupMasterSet(HHObject *self, HHObject *master)
{
    HHObject *o, *first;

#line 1740
    HHOB_ASSERT_SELF();
    if (((self->flags >> 11) & 1) && master != NULL && master->group == master) {
        master->flags |= 0x800;
        master->group = self->group;
        self->group = master;
        self->flags &= ~0x800;
        return;
    }
    first = self->group;
    if (first != self) {
        o = first;
        while (o->group != self)
            o = o->group;
        o->group = self->group;
        self->group = self;
    }
    if (master != NULL) {
        master->flags |= 0x800;
        self->group = master->group;
        master->group = self;
    }
}

static inline int hh_object_can_draw(HHObject *obj)
{
    unsigned long long flags = *(unsigned long long *)&obj->i100;

    return (flags & (0x30ULL << 32)) == (0x10ULL << 32);
}

void func_001225F8(void)
{
    HHObject *obj;
    int prio;

    func_0012E410("HahiGDrawAll");
    func_0012E410("HahiGHierarchyAll");
    func_00122A10();
    if (D_002BFBB0 != NULL)
        D_002BFBB0(D_002BFBB4);
    func_0012E5E0("HahiGHierarchyAll");
    if (func_00139138()->camera == NULL || func_00139138()->camera->work == NULL)
        return;
    func_00111B08(func_00139138()->camera);
    func_0012E410("AlphaSort");
    for (prio = 121; prio < 128; prio++)
        func_0011F858(prio);
    func_0012E5E0("AlphaSort");
#ifdef EVA2_DESKTOP
    if (desktop_motion())
        motion_send(NULL, (HHObject *)func_00139138()->camera);
#endif
    for (obj = D_002BF2E8->dnext; obj->dnext != NULL; obj = obj->dnext) {
#ifdef EVA2_DESKTOP
        if (hh_object_can_draw(obj) || (obj->beside && desktop_margin())) {
            if (desktop_motion())
                motion_send(obj, (HHObject *)func_00139138()->camera);
            obj->draw_func(obj, obj->work);
            if (desktop_margin())
                desktop_model_continue_draw(obj);
        }
#else
        if (hh_object_can_draw(obj))
            obj->draw_func(obj, obj->work);
#endif
    }
#ifdef EVA2_DESKTOP
    if (desktop_motion())
        motion_send(NULL, NULL);
#endif
    func_0012E5E0("HahiGDrawAll");
}

void func_00122760(void (*a)(int), int b)
{
    D_002BFBB0 = a;
    D_002BFBB4 = b;
}

int hhObjectDrawPrioSet(HHObject *self, int prio)
{
#line 1892
    HHOB_ASSERT_SELF();
    if (self->drawprio != prio && self->draw_func) {
        hh_object_draw_chain_del(self);
        hh_object_draw_chain_add(self, prio);
    }
    self->drawprio = prio;
}

/* Draw function set: entering/leaving the draw chain. */
void func_00122820(HHObject *self, void (*on)(HHObject *, void *))
{
    if (self->draw_func == 0) {
        if (on)
            hh_object_draw_chain_add(self, self->drawprio);
    } else if (on == 0)
        hh_object_draw_chain_del(self);
    self->draw_func = on;
}

/* Update function set: entering/leaving the update chain. */
void func_00122880(HHObject *self, void (*on)(HHObject *, void *))
{
    if (self->update_func == on)
        return;
    if (self->update_func == 0 && self->motion == NULL && on)
        hh_object_update_chain_add(self, self->updateprio);
    else if (self->update_func != 0 && on == 0 && self->motion == NULL)
        hh_object_update_chain_del(self);
    self->update_func = on;
}

/* Set flags (on the whole group when grouped). */
void func_00122910(HHObject *self, int f)
{
    HHObject *o;

    self->flags |= f;
    if ((self->flags >> 11) & 1)
        for (o = self->group; o != self; o = o->group)
            o->flags |= f;
}

void func_00122960(HHObject *self, int f)
{
    HHObject *o;

    self->flags &= ~f;
    if ((self->flags >> 11) & 1)
        for (o = self->group; o != self; o = o->group)
            o->flags &= ~f;
}

void func_001229B8(HHObject *self, int mask, int f)
{
    HHObject *o;

    self->flags = (self->flags & ~mask) | f;
    if ((self->flags >> 11) & 1)
        for (o = self->group; o != self; o = o->group)
            o->flags = (o->flags & ~mask) | f;
}

void func_00122A10(void)
{
    func_00128F98();
    func_00129BB8(D_002BF2E8);
}

HHObject *func_00122A38(HHObject *self)
{
    return self->group;
}

/* Draw layer of the object and its children. */
void func_00122A40(HHObject *self, int layer)
{
    HHObject *c;

    self->flags = (self->flags & ~0x7C0) | layer;
    func_00129A68(self);
    for (c = self->child; c != NULL; c = c->sibling)
        func_00129A68(c);
}

/* Layer bits, inherited from the parent while 0x80 is set. */
int func_00122AA0(HHObject *self)
{
    while (self->flags & 0x80)
        self = self->parent;
    return self->flags & 0x7C0;
}

/* Rotation about one axis (16-bit angle). */
void func_00122AD0(HHObject *self, int ang)
{
    float a;

    self->quat[0] = 0.0f;
    self->quat[1] = 0.0f;
    a = (float)((((ang / 2) + 0x8000) & 0xFFFF) - 0x8000) * 3.1415927f * (1.0f / 32768.0f);
    self->quat[2] = func_001B51E8(a);
    self->quat[3] = func_001B5010(a);
    self->flags |= 0x440000;
}

int func_00122B68(HHObject *self)
{
    HHObject *o;
    int n = 1;

    for (o = self->group; o != self; o = o->group)
        n++;
    return n;
}

/* Node "abcN" / "abNN": three or two name characters and a decimal number. */
HHObject *func_00122BA0(HHObject *self, const unsigned char *name, int n)
{
    int id;

    /* (permuter) the id is built in two steps */
    if (n < 10) {
        id = ((n + '0') << 24) | name[0];
        id |= (name[1] << 8) | (name[2] << 16);
    } else {
        id = (((n % 10) + '0') << 24) | name[0];
        id |= (name[1] << 8) | ((unsigned char)(n / 10 + '0') << 16);
    }
    return func_001214A8(self, id);
}

void func_00122C40(HHObject *self, int mask, int arg)
{
    if (self->note_func != NULL && (self->notemask & mask))
        self->note_func(self, self->userparam, mask, arg);
}

HHObject *func_00122C88(HHObject *self, unsigned short type)
{
    HHObject *o;

    if (self->objtype == type)
        return self;
    for (o = self->group; o != self; o = o->group)
        if (o->objtype == type)
            break;
    return o->objtype == type ? o : NULL;
}

void func_00122D00(HHObject *self, void (*fn)(HHObject *, void *), void *arg)
{
    HHObject *o;

    if (((self->flags >> 11) & 1) && fn != NULL) {
        fn(self, arg);
        for (o = self->group; o != self; o = o->group)
            fn(o, arg);
    }
}

void func_00122D88(HHObject *self, unsigned short type, void (*fn)(HHObject *, void *), void *arg)
{
    HHObject *o;

    if (((self->flags >> 11) & 1) && fn != NULL) {
        if (self->objtype == type)
            fn(self, arg);
        for (o = self->group; o != self; o = o->group)
            if (o->objtype == type)
                fn(o, arg);
    }
}

void func_00122E30(HHObject *self, void (*fn)(HHObject *, void *), void *arg)
{
    HHObject *c;

    for (c = self->child; c != NULL; c = c->sibling)
        fn(c, arg);
}

void hhObjectUserParamFuncSet(void *func, int a, int b)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (D_002BFB70[i] == -1) {
            D_002BFAF0[i] = (int)func;
            D_002BFB30[i] = a + 0x80;
            D_002BFB70[i] = b + 0x80;
            return;
        }
    }
#line 2315
    HHOB_ASSERT_E(FALSE, (""));
}

void func_00122F50(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        int *lower = &D_002BFB30[i];
        int *upper = &D_002BFB70[i];
        int *callback = &D_002BFAF0[i];

        *lower = -1;
        *callback = 0;
        *upper = -1;
    }
}

/* Move `obj` out of its group into self's group, under self's parent. */
void func_00122FA0(HHObject *self, HHObject *obj)
{
    HHObject *o, *first;

    func_001214E0(obj, self->parent);
    func_001214E0(self, obj);
    first = obj->group;
    if (first != obj) {
        for (o = first; o->group != obj; o = o->group)
            ;
        o->group = first;
        obj->group = NULL;
    }
    o = self;                   /* (permuter) the original reads the ring through o */
    obj->group = o->group;
    self->group = obj;
}

/* Rotation as a quaternion built from the Euler angles. */
void func_00123030(HHObject *self, float *quat, HHObject *src)
{
    float e[4];

    func_00123110(self, e, src);
    func_00132EC8(quat, (unsigned short)(int)(e[0] * 32768.0f / 3.1415927f),
                  (unsigned short)(int)(e[1] * 32768.0f / 3.1415927f),
                  (unsigned short)(int)(e[2] * 32768.0f / 3.1415927f));
}

void func_001230D8(HHObject *self, HHObject *src)
{
    float q[4];

    func_00123030(self, q, src);
    hhObjectQuatSet(self, (HHQuat *)q);
}

extern void func_001339E0(sceVu0FMATRIX dst, sceVu0FMATRIX src);
extern void func_00133690(sceVu0FMATRIX dst, float *eye, float *target, float *up);

static inline void hhVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1) { sceVu0ApplyMatrix(v0, m, v1); }

/* Euler angles that turn self toward src, measured in the frame of the second root ancestor. */
void func_00123110(HHObject *self, float *euler, HHObject *src)
{
    sceVu0FVECTOR up, dir;
    sceVu0FMATRIX look, inv;
    sceVu0FVECTOR angles, quat;
    HHObject *master, *parent, *master3;

    master = NULL;
    master3 = NULL;
    parent = func_001234C8(self);
    for (self = parent; self != NULL; self = func_001234C8(master)) {
        master3 = master;
        master = self;
    }
    if (master3 == NULL)
        func_001051D0(__FILE__, 2422, "master3 != NULL");
    func_001333D8(quat, master3->world);
    func_00133068(inv, quat);
    func_001339E0(inv, inv);
    dir[0] = src->world[3][0] - parent->world[3][0];
    dir[1] = src->world[3][1] - parent->world[3][1];
    dir[2] = src->world[3][2] - parent->world[3][2];
    hhVu0ApplyMatrix(dir, inv, dir);
    up[1] = 1.0f;
    up[0] = 0.0f;
    up[2] = 0.0f;
    up[3] = 0.0f;
    func_00133690(look, NULL, dir, up);
    func_001333D8(quat, look);
    hhQuatToEuler(angles, quat);
    euler[0] = angles[1];
    euler[1] = angles[0];
    euler[2] = angles[2];
    euler[3] = 0.0f;
}

void func_00123280(HHObject *self, int on)
{
    HHObject *o;

#ifdef EVA2_DESKTOP
    desktop_show_beside(self, 0);
#endif
    if (on)
        self->flags &= ~0x20;
    else
        self->flags |= 0x20;
    if (self->objtype == HHOB_OBJTYPE_LM)
        func_00135BB0(self, on);
    if ((self->flags >> 11) & 1) {
        for (o = self->group; o != self; o = o->group) {
            if (on)
                o->flags &= ~0x20;
            else
                o->flags |= 0x20;
            if (o->objtype == HHOB_OBJTYPE_LM)
                func_00135BB0(o, on);
        }
    }
}

void hhObjectAttachByName(HHObject *self, HHObject *parent, const unsigned char *nodename)
{
#line 2544
    HHOB_ASSERT(func_001BE7EC(nodename) == 4, D_00200C90, (D_00200CC0));
    hhObjectAttach(self, parent, (nodename[3] << 24) | (nodename[0] | ((nodename[1] << 8) | (nodename[2] << 16))));
}

void hhObjectAttach(HHObject *self, HHObject *parent, int nodeid)
{
    HHObject *obj = func_001214A8(parent, nodeid);

#line 2565
    HHOB_ASSERT(obj != NULL, D_00200A68, ("Attachの親となるノードが見つかりません。ノードID:%x", nodeid));
    func_001214E0(self, obj);
}

HHObject *func_001234C8(HHObject *self)
{
    return self->parent == D_002BF2E8 ? NULL : self->parent;
}

HHObject *func_001234E0(HHObject *self)
{
    return self->child;
}

/* Load an object file by ID and put its top-level objects under `parent`. */
HHObject *hhObjectLoadByID(HHObject *parent, int id)
{
    int fh = func_00114700((id & 0xFFFFFF) | 0x11000000);
    HHObject *obj, *o;

#line 2609
    HHOB_ASSERT(fh != -1, D_00200BF8, (D_00200C18, id));
    obj = hh_object_get_by_handle(fh);
    hhFileClose(fh);
    o = obj;
    do {
        if (func_001234C8(o) == NULL)
            func_001214E0(o, parent);
        o = func_00122A38(o);
    } while (o != obj);
    return obj;
}

HHObject *hhObjectLoadByName(HHObject *parent, const char *name)
{
    int fh = func_00114680(name);
    HHObject *obj, *o;

#line 2639
    HHOB_ASSERT(fh != -1, D_00200BF8, (D_00200C60, name));
    obj = hh_object_get_by_handle(fh);
    hhFileClose(fh);
    o = obj;
    do {
        if (func_001234C8(o) == NULL)
            func_001214E0(o, parent);
        o = func_00122A38(o);
    } while (o != obj);
    return obj;
}

void func_001236B8(void)
{
    D_001D8138 = 1;
}

void func_001236C8(void)
{
    D_001D8138 = 0;
}

void func_001236D8(HHObject *self, const char *name)
{
    func_001BED68(self->name, name, 0x20);
}

char *func_001236F8(HHObject *self)
{
    return self->name;
}

void func_00123700(void) {
}

/* World matrices from the root down to self (flags 0x40000 hierarchy changed, 0x400000 local
 * matrix stale, 0x200000 scaled). */
void hh_object_matrix_calc(HHObject *self)
{
    sceVu0FMATRIX m, m2, sc, sg;
    float s[4];
    HHObject *stack[HHOB_HIER_MAX];
    HHObject *o;
    float (*pworld)[4], (*plocal)[4], (*local)[4];
    int idx = 0, i, dirty;

    for (o = self; o != NULL; o = o->parent)
        stack[idx++] = o;
#line 2829
    HHOB_ASSERT_E(idx<=64, ("階層計算バッファが足りません。"));
    dirty = 0;
    plocal = stack[idx - 1]->local;
    pworld = stack[idx - 1]->world;
    for (i = idx - 2; i >= 0; i--) {
        o = stack[i];
        if (dirty != 0 || (o->flags & 0x40000)) {
            dirty = 1;
            if (o->flags & 0x400000) {
                if (!(o->flags & 0x200000)) {
                    hhQuatToMatrix(m, o->quat);
                    local = o->local;
                    hhVu0MulMatrix(local, plocal, m);
                } else {
                    *(HHVec8 *)s = *(HHVec8 *)o->scale;
                    hhVu0UnitMatrix(sc);
                    sc[0][0] = s[0];
                    sc[1][1] = s[1];
                    sc[2][2] = s[2];
                    hhVu0UnitMatrix(sg);
                    if (s[0] < 0.0f)
                        sg[0][0] = -1.0f;
                    else
                        sg[0][0] = 1.0f;
                    if (s[1] < 0.0f)
                        sg[1][1] = -1.0f;
                    else
                        sg[1][1] = 1.0f;
                    if (s[2] < 0.0f)
                        sg[2][2] = -1.0f;
                    else
                        sg[2][2] = 1.0f;
                    hhQuatToMatrix(m, o->quat);
                    hhVu0MulMatrix(m2, m, sg);
                    local = o->local;
                    hhVu0MulMatrix(local, plocal, m2);
                    hhVu0MulMatrix(m, m, sc);
                }
                hhVu0TransMatrix(m, m, o->pos);
                hhVu0MulMatrix(o->world, pworld, m);
                o->flags &= ~0x400000;
            } else
                local = o->local;
        } else
            local = o->local;
        plocal = local;
        pworld = o->world;
    }
}

void func_001239C0(HHObject *self, sceVu0FMATRIX m)
{
    hh_object_matrix_calc(self);
    sceVu0CopyMatrix(m, self->world);
}

/* Accumulate rotation and translation down the hierarchy, skipping the root. */
void func_001239F8(HHObject *self, sceVu0FMATRIX out)
{
    sceVu0FMATRIX m;
    HHObject *stack[HHOB_HIER_MAX];
    int count = 0, i;

    for (; self != NULL; self = self->parent)
        stack[count++] = self;
    i = count - 2;
    hhVu0UnitMatrix(out);
    for (; i >= 0; i--) {
        hhQuatToMatrix(m, stack[i]->quat);
        hhVu0TransMatrix(m, m, stack[i]->pos);
        hhVu0MulMatrix(out, out, m);
    }
}

/* Project the object's origin into the 512 x 448 viewport. */
void func_00123AB8(HHObject *self, sceVu0FVECTOR out)
{
    sceVu0FMATRIX world, screen;
    sceVu0FVECTOR origin;
    float inv_w;

    func_001239C0(self, world);
    if (func_00139138()->camera != NULL) {
        hhVu0MulMatrix(screen, func_00111B20(func_00139138()->camera), world);
        origin[3] = 1.0f;
        origin[0] = 0.0f;
        origin[1] = 0.0f;
        origin[2] = 0.0f;
        sceVu0ApplyMatrix(out, screen, origin);
        inv_w = 1.0f / out[3];
        out[0] = out[0] * inv_w - 2048.0f + 256.0f;
        out[1] = out[1] * inv_w - 2048.0f + 224.0f;
    } else {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        out[3] = 0.0f;
    }
}

#define HHOB_MOTION_NOTE 0x14

int hhObjectNoteCurrentCountGet(HHObject *self)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    HHMotionData *active, *after;
    short *key, *nextKey, *result;
    int current, i;
    int frame, nextFrame;

#line 3104
    HHOB_ASSERT_SELF();
    motion = self->motion;
    if (motion == NULL)
        return 0;

    base = (unsigned char *)motion->clip + 0x10;
    i = 0;
    while (i < self->motion->clip->track_count) {
        active = self->motion;
        clip = active->clip;
        if (base[clip->track_offset[i]] == HHOB_MOTION_NOTE) {
            key = motion->tracks[i].key;
            frame = key[0];
            current = func_001272F0(self);
            after = self->motion;
            frame *= 65536;
            if (current - after->step * 16 >= frame)
                return 0;
            nextKey = after->tracks[i].key;
            nextFrame = nextKey[0];
            if (func_001272F0(self) < nextFrame * 65536)
                return 0;
            result = self->motion->tracks[i].key;
            return result[result[1]];
        }
        i++;
    }
    return 0;
}

void *hhObjectNoteCurrentDataGet(HHObject *self, int index)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    short *key;
    int i, offset;

#line 3144
    HHOB_ASSERT_SELF();
    motion = self->motion;
    if (motion == NULL)
        return NULL;

    clip = motion->clip;
    base = (unsigned char *)clip + 0x10;
    i = 0;
    while (i < clip->track_count) {
        if (base[clip->track_offset[i]] == HHOB_MOTION_NOTE) {
            key = motion->tracks[i].key;
            offset = key[1];
            return &key[key[offset + index + 1] + offset];
        }
        i++;
    }
    return NULL;
}

/* Debug: list all objects. */
void func_00123E10(void)
{
    HHObject *o = D_002BF2E8;
    int i = 0;

    o = o->next;
    for (; o->next != NULL; o = o->next)
        func_001433A8("%4d %8x %2x %s\n", i++, o->id, o->objtype, o->name);
}

void func_00123E88(void) {
}

void func_00123E90(void) {
}

void func_00123E98(void) {
}

void hhObjectUpdatePrioSet(HHObject *self, unsigned int prio)
{
#line 3298
    HHOB_ASSERT_SELF();
#line 3300
    HHOB_ASSERT_E(0 <= prio && prio < 255, ("プライオリティの数値(%d)が異常です。0<=n<=255が有効です。", prio));
    if (self->updateprio != prio) {
        if (self->update_func != NULL || self->motion != NULL) {
            hh_object_update_chain_del(self);
            hh_object_update_chain_add(self, prio);
        }
        self->updateprio = prio;
    }
}

void func_00123FB0(HHObject *self, int v)
{
    self->i108 = v;
    func_00129A68(self);
}

void func_00123FC8(HHObject *self, int v)
{
    self->i10C = v;
}

void func_00123FD0(HHObject *self, sceVu0FMATRIX m)
{
    sceVu0CopyMatrix(m, self->local);
}

extern int D_002BFED4;
extern const char D_00200D78[];                               /* shared empty assert message */
#define DebugDrawCount D_002BFED4

void hh_object_test_draw(HHObject *self, void *data)
{
#line 3354
    HHOB_ASSERT_E(DebugDrawCount == *((int *)data ), (D_00200D78));
    DebugDrawCount++;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200F60);

void func_00124078(void)
{
    char buf[0x400];
}

void hhObjectDrawChainRefresh(HHObject *self)
{
#line 3682
    HHOB_ASSERT_SELF();
    if (self->draw_func == 0)
        return;
    hh_object_draw_chain_del(self);
    hh_object_draw_chain_add(self, self->drawprio);
}
