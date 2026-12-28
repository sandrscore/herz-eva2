#ifndef HAHIG_HHOBJECT_H
#define HAHIG_HHOBJECT_H

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

/* Object (0x130 bytes, pooled 64 per block; fields from use). */
typedef struct HHObject {
    sceVu0FMATRIX world;        /* +0x000 */
    sceVu0FMATRIX local;        /* +0x040 */
    sceVu0FVECTOR pos;          /* +0x080 */
    sceVu0FVECTOR quat;         /* +0x090 (w = 1) */
    float scale[4];             /* +0x0A0 */
    struct HHObject *prev;      /* +0x0B0 all-objects list */
    struct HHObject *next;      /* +0x0B4 (free-list link in the pool) */
    struct HHObject *parent;    /* +0x0B8 */
    struct HHObject *child;     /* +0x0BC */
    struct HHObject *sibling;   /* +0x0C0 */
    struct HHObject *group;     /* +0x0C4 group ring (self when alone) */
    struct HHObject *dnext;     /* +0x0C8 draw chain (by drawprio) */
    struct HHObject *ringCC;    /* +0x0CC ring (self when alone) */
    void (*draw_func)(struct HHObject *self, void *work);   /* +0x0D0 (non-NULL: in the draw chain) */
    void (*free_func)(struct HHObject *self, void *work); /* +0x0D4 */
    void (*note_func)(struct HHObject *self, void *param, int mask, int arg); /* +0x0D8 */
    void (*update_func)(struct HHObject *self, void *work); /* +0x0DC (non-NULL: in the update chain) */
    int iE0;                    /* +0x0E0 */
    void *work;                 /* +0x0E4 */
    void *userparam;            /* +0x0E8 */
    int id;                     /* +0x0EC */
    struct HHMotionData *motion; /* +0x0F0 */
    unsigned short objtype;     /* +0x0F4 */
    unsigned char drawprio;     /* +0x0F6 */
    unsigned char updateprio;   /* +0x0F7 */
    struct HHObject *unext;     /* +0x0F8 update chain (by updateprio) */
    unsigned short notemask;    /* +0x0FC */
    unsigned short notepend;    /* +0x0FE notes waiting for dispatch (1, 4) */
    int i100;                   /* +0x100 */
    int flags;                  /* +0x104 0x80 inherit layer, 0x7C0 layer, 0x440000 transform dirty */
    int i108, i10C;             /* +0x108 */
    char name[0x20];            /* +0x110 */
#ifdef EVA2_DESKTOP
    int beside;                 /* hidden on the PS2, but the wider picture shows it */
    int place;                  /* desktop_place.h */
    int light;                  /* desktop_light.h */
    unsigned int number;        /* desktop_motion.h: no two objects ever have the same */
#endif
} HHObject;

typedef struct HHMotionClip {
    char initial_values[0x14];
    unsigned short end;         /* +0x14 end-frame sentinel */
    short base_step;            /* +0x16 frame advance at normal speed */
    unsigned char track_count;  /* +0x18 */
    unsigned char i19;
    unsigned short track_offset[1]; /* offsets relative to +0x10 */
} HHMotionClip;

typedef struct HHMotionTrack {
    int i0;                     /* track handler: (object, track type, &key) */
    void *key;
} HHMotionTrack;

typedef struct HHMotionData {
    char pad[0x40];
    float from_pos[4];          /* +0x40 blend start: position */
    float from_quat[4];         /* +0x50 blend start: rotation */
    float to_pos[4];            /* +0x60 blend target: position */
    float to_quat[4];           /* +0x70 blend target: rotation */
    unsigned short blend;       /* +0x80 */
    unsigned short blend_step;  /* +0x82 */
    short step;                 /* +0x84 frame advance in units of 1/4096 */
    short i86;
    union {
        int fixed;              /* +0x88 frame in 16.16 */
        struct {
            unsigned short fraction;
            short whole;
        } part;
    } frame;
    int *refcount;              /* +0x8C */
    HHMotionClip *clip;         /* +0x90 */
    HHMotionTrack tracks[1];    /* +0x94 */
} HHMotionData;

/* Whole part of the motion's 16.16 frame. */
#define HH_MOTION_FRAME(self) (((short *)&(self)->motion->frame)[1])

/* Move a track's cursor to the key that covers the current frame: back while the frame is
 * before the key, then forward up to the clip's end marker. Keys start with their frame;
 * stride is the key size in shorts. */
static inline short *hh_object_motion_seek(HHObject *self, short **cur, int stride)
{
    while (HH_MOTION_FRAME(self) < (*cur)[0])
        *cur -= stride;
    while ((*cur)[stride] <= HH_MOTION_FRAME(self) && (*cur)[stride] != self->motion->clip->end)
        *cur += stride;
    return *cur;
}

#endif
