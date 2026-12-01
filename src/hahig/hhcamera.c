/* hhcamera.c — hahig camera object (objtype 'CA'). In progress: C + INCLUDE_ASM. */
#include "common.h"
#include "game_assert.h"

#define NULL ((void *)0)
#define HHCA_OBJTYPE 0x4143 /* 'CA' */
#define HH_PI 3.14159265f
/* 16-bit engine angle -> signed range; written out like this in the original (codegen proves it) */
#define HH_ANGLE_NORM(a) ((((a) + 0x8000) & 0xffff) - 0x8000)
#define HH_ANGLE_TO_RAD(a) (HH_ANGLE_NORM(a) * HH_PI / 32768.0f)

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct HHCameraWork {
    sceVu0FVECTOR dir;          /* +0  look direction (object space) */
    sceVu0FVECTOR up;           /* +16 */
    float scrw, scrh;           /* +32, +36 (default 1000) */
    float clip_near, clip_far;  /* +40, +44 (default 0.001, 65535) */
    sceVu0FMATRIX world_view;   /* +48 */
    sceVu0FMATRIX view_screen;  /* +112 */
    sceVu0FMATRIX view_clip;    /* +176 */
    sceVu0FMATRIX world_screen; /* +240 */
    sceVu0FMATRIX world_clip;   /* +304 */
    sceVu0FMATRIX clip_screen;  /* +368 */
    float f432, f436, f440, f444; /* +432 */
    float f448, f452, f456, f460; /* +448 */
    short vp_x, vp_y, vp_w, vp_h; /* +464 viewport */
    unsigned short roll;        /* +472  16-bit angle units */
    short pad3b;
    float fov;                  /* +476 */
    float v480[4];              /* +480 */
    float dist;                 /* +496  scrz */
    float p[8];                 /* +500..+528: ax ay cx cy zmin zmax nearz farz */
    void *target;               /* +532  look-at target object, or NULL */
} HHCameraWork;
#define CAM_AX(w)    ((w)->p[0])
#define CAM_AY(w)    ((w)->p[1])
#define CAM_CX(w)    ((w)->p[2])
#define CAM_CY(w)    ((w)->p[3])
#define CAM_ZMIN(w)  ((w)->p[4])
#define CAM_ZMAX(w)  ((w)->p[5])
#define CAM_NEARZ(w) ((w)->p[6])
#define CAM_FARZ(w)  ((w)->p[7])

typedef struct HHCamera {
    char          pad0[128];
    sceVu0FVECTOR pos;          /* +128 */
    sceVu0FVECTOR quat;         /* +144 */
    char          pad0b[212 - 160];
    void        (*free_func)(); /* +212 */
    char          pad0c[228 - 216];
    HHCameraWork *work;         /* +228 */
    char          pad1[240 - 232];
    struct HHMotion *motion;    /* +240 */
    unsigned short objtype;     /* +244 */
} HHCamera;

typedef struct HHScene { HHCamera *camera; } HHScene;

/* Motion playback state (fields from use). Time is 16.16 fixed point; the integer frame is
 * read through the high half. */
typedef struct HHKey { short frame; short value; } HHKey;
typedef struct HHTrack { char pad0[20]; unsigned short end; } HHTrack;
typedef struct HHMotion {
    char pad0[136];
    unsigned short frac;         /* +136  16.16 time: frac + frame */
    short frame;                 /* +138 */
    char pad1[144 - 140];
    HHTrack *track;              /* +144 */
} HHMotion;

/* Sony libvu0 / libm (names inferred from use) */
extern void  func_00198BF0(sceVu0FMATRIX m);                                  /* sceVu0UnitMatrix */
extern void  func_00198940(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2); /* sceVu0OuterProduct */
extern void  func_00198988(sceVu0FVECTOR v0, sceVu0FVECTOR v1);             /* sceVu0Normalize */
extern void  func_00198B48(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv); /* sceVu0TransMatrix */
extern void  func_00198A10(sceVu0FMATRIX m0, sceVu0FMATRIX m1);             /* sceVu0InversMatrix */
extern void  func_001988F8(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern float func_001B5010(float x);                                         /* cosf */
extern float func_001B51E8(float x);                                         /* sinf */
extern float func_001B4D80(float x);                                         /* atanf */
extern float func_001B52D0(float x);                                         /* tanf */
extern void  func_00112558(HHCamera *self);
extern void  func_00133068(sceVu0FMATRIX m, sceVu0FVECTOR q);                 /* quaternion -> matrix */
extern void  func_001988C8(sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1); /* sceVu0ApplyMatrix */
extern float (*func_00111B68(HHCamera *self))[4];   /* tail-calls hh_camera_world_view_matrix_get */
extern void func_00198B88(sceVu0FMATRIX m0, sceVu0FMATRIX m1);              /* sceVu0CopyMatrix */
void func_00111EE8(HHCamera *self, void *target, sceVu0FVECTOR up);
void func_001124E0(HHCamera *self);
float (*func_00112958(HHCamera *self))[4];
float (*func_001129C0(HHCamera *self))[4];
float (*hh_camera_world_view_matrix_get(HHCamera *self))[4];
float (*hh_camera_world_screen_matrix_get(HHCamera *self))[4];
float (*hh_camera_world_clip_matrix_get(HHCamera *self))[4];
void func_00111DC0(sceVu0FMATRIX out, sceVu0FVECTOR pos, sceVu0FVECTOR dir, sceVu0FVECTOR up, int roll);

float (*hh_camera_world_screen_matrix_get(HHCamera *self))[4];
float (*hh_camera_world_clip_matrix_get(HHCamera *self))[4];
float (*hh_camera_world_view_matrix_get(HHCamera *self))[4];
extern void *D_002A88C0;        /* camera work pool */
extern void  hhMemPoolFree(void *pool, void *work);
extern HHScene *func_00139138(void);
extern void  func_00139158(HHScene *scene, int camera);

/* Destroy callback: detach from the scene if current, then free the work struct. */
void func_001116E0(HHCamera *self, void *work)
{
    if (func_00139138()->camera == self)
        func_00139158(func_00139138(), 0);
    hhMemPoolFree(D_002A88C0, work);
}

/* Class callbacks and engine-wide camera API (0x111740..). */
/* Track evaluators for motion tracks 41 (FOV) and 54 (roll): the two functions are identical apart
 * from the setter. Move the key cursor to bracket the current frame, interpolate linearly, apply. */
#define HH_KEY_TRACK_EVAL(self, pkey, setter)                                                        \
    {                                                                                                \
        HHMotion *m = (self)->motion;                                                                \
        HHKey *k;                                                                                    \
        float t;                                                                                     \
                                                                                                     \
        if (m->frame < (*pkey)->frame) {                                                             \
            do {                                                                                     \
                (*pkey)--;                                                                           \
            } while (m->frame < (*pkey)->frame);                                                     \
        }                                                                                            \
        while (m->frame >= (*pkey)[1].frame && (*pkey)[1].frame != m->track->end)                    \
            (*pkey)++;                                                                               \
        k = *pkey;                                                                                   \
        if (k[0].frame == k[1].frame)                                                                \
            t = k[0].frame;                                                                          \
        else                                                                                         \
            t = (*(int *)&m->frac * (1.0f / 65536.0f) - k[0].frame) / (k[1].frame - k[0].frame);    \
        setter(self, t * (k[1].value - k[0].value) + k[0].value);                                    \
    }
void func_00112CB8(HHCamera *self, int angle);
void hhCameraRollSet(HHCamera *self, int roll);

#ifdef NON_MATCHING /* logic equivalent; gcc keeps m->frame/k[0].frame in registers the original reloads */
void func_00111740(HHCamera *self, int arg, HHKey **pkey)
HH_KEY_TRACK_EVAL(self, pkey, func_00112CB8)
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhcamera", func_00111740);
#endif

#ifdef NON_MATCHING /* same body as func_00111740 */
void func_00111878(HHCamera *self, int arg, HHKey **pkey)
HH_KEY_TRACK_EVAL(self, pkey, hhCameraRollSet)
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhcamera", func_00111878);
#endif

extern void *func_001214A8(HHCamera *self, int handle);   /* object lookup by handle */
extern HHScene *func_00139138(void);                        /* current scene */
extern void  func_00139158(HHScene *scene, int camera);
extern int   D_001D7DA8;
HHCamera *func_00112B20(void);
void func_00112CB8(HHCamera *self, int angle);
void func_00112EA0(HHCamera *self, int x, int w, int y, int h);
void func_00112DA0(HHCamera *self, void *target);
void hhCameraRollSet(HHCamera *self, int roll);

/* Object message handler (registered by func_00112E30). */
int func_001119B0(HHCamera *self, int msg, short *arg)
{
    int ret = 0;
    void *target;

    switch (msg) {
    case 0x10001:
        ret = (int)func_00112B20();
        if (D_001D7DA8)
            func_00139158(func_00139138(), ret);
        break;
    case 41:
        func_00112CB8(self, arg[0]);
        break;
    case 42:
        func_00112EA0(self, arg[0], arg[1], arg[2], arg[3]);
        break;
    case 43:
        target = func_001214A8(self, arg[0] | (arg[1] << 16));
        if (target)
            func_00112DA0(self, target);
        break;
    case 54:
        hhCameraRollSet(self, arg[0]);
        break;
    }
    return ret;
}

void func_00111740();
void func_00111878();

void *func_00111AD0(int msg)
{
    if (msg == 41)
        return func_00111740;
    if (msg == 54)
        return func_00111878;
    return 0;
}

/* Public wrappers (called from other files). */
void func_00112A28(HHCamera *self);
void func_00111B08(HHCamera *self)
{
    func_00112A28(self);
}

float (*func_00111B20(HHCamera *self))[4]
{
    return hh_camera_world_screen_matrix_get(self);
}

float (*func_00111B38(HHCamera *self))[4]
{
    return hh_camera_world_clip_matrix_get(self);
}

float (*hh_camera_clip_screen_matrix_get(HHCamera *self))[4];
float (*func_00111B50(HHCamera *self))[4]
{
    return hh_camera_clip_screen_matrix_get(self);
}

float (*func_00111B68(HHCamera *self))[4]
{
    return hh_camera_world_view_matrix_get(self);
}

void func_00111B80(HHCamera *self, float a, float b, float c, float d)
{
    HHCameraWork *w;
#line 223
    ASSERT(self != NULL);
#line 225
    ASSERT(self->objtype == HHCA_OBJTYPE);
    w = self->work;
    w->f432 = a;
    w->f448 = b;
    w->f436 = c;
    w->f452 = d;
}

/* Camera projection setup; the widescreen hook in PS2Recomp patches this function. */
void func_00111C28(HHCamera *self, float dist, float p0, float p1, float p2,
                   float p3, float p4, float p5, float p6, float p7)
{
    HHCameraWork *w;
#line 260
    ASSERT(self->objtype == HHCA_OBJTYPE);
    w = self->work;
    w->dist = dist;
    w->fov = func_001B4D80(512.0f / dist * 0.5f) * 2.0f;
    w->p[0] = p0; w->p[1] = p1; w->p[2] = p2; w->p[3] = p3;
    w->p[4] = p4; w->p[5] = p5; w->p[6] = p6; w->p[7] = p7;
    func_00112558(self);
}

void func_00111D38(HHCamera *self, float a, float b, float c, float d)
{
    HHCameraWork *w;
#line 288
    ASSERT(self->objtype == HHCA_OBJTYPE);
    w = self->work;
    w->v480[0] = a;
    w->v480[1] = b;
    w->v480[2] = c;
    w->v480[3] = d;
}

#ifdef NON_MATCHING /* roll sign-extension codegen differs; 2 extra insns */
/* Look-at matrix with roll (16-bit angle units). */
void func_00111DC0(sceVu0FMATRIX out, sceVu0FVECTOR pos, sceVu0FVECTOR dir, sceVu0FVECTOR up, int roll)
{
    sceVu0FMATRIX m;
    sceVu0FVECTOR v;
    sceVu0FMATRIX r;
    float a, s;

    func_00198BF0(m);
    func_00198940(v, up, dir);
    func_00198988(m[0], v);
    func_00198988(m[2], dir);
    func_00198940(m[1], m[2], m[0]);
    func_00198B48(m, m, pos);
    func_00198A10(out, m);
    func_00198BF0(r);
    a = HH_ANGLE_TO_RAD(roll);
    r[0][0] = r[1][1] = func_001B5010(a);
    s = func_001B51E8(a);
    r[0][1] = s;
    r[1][0] = -s;
    func_001988F8(out, r, out);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhcamera", func_00111DC0);
#endif

INCLUDE_RODATA("asm/nonmatchings/hahig/hhcamera", D_001FEA98);

INCLUDE_ASM("asm/nonmatchings/hahig/hhcamera", func_00111EE8);

#ifdef NON_MATCHING /* equivalent; original recomputes stack addresses instead of keeping them in s-regs */
/* Rebuild the world->view matrix from the object's position/rotation and the camera vectors. */
void func_001124E0(HHCamera *self)
{
    HHCameraWork *w = self->work;
    sceVu0FMATRIX m;
    sceVu0FVECTOR dir, up;

    func_00133068(m, self->quat);
    func_001988C8(dir, m, w->dir);
    func_001988C8(up, m, w->up);
    func_00111DC0(func_00111B68(self), self->pos, dir, up, w->roll);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhcamera", func_001124E0);
#endif

/* Recompute the camera's projection matrices from its parameters. Same arithmetic as Sony's
 * sample sceVu0ViewScreenMatrix / sceVu0ViewClipMatrix, written out on the work fields. */
void func_00112558(HHCamera *self)
{
    HHCameraWork *w = self->work;
    sceVu0FMATRIX mt;
    float cz, az, scrw, sw, sh;

    scrw = w->scrw;     /* read first (found with decomp-permuter) */
    cz = (-CAM_ZMAX(w) * CAM_NEARZ(w) + CAM_ZMIN(w) * CAM_FARZ(w)) / (-CAM_NEARZ(w) + CAM_FARZ(w));
    az = CAM_FARZ(w) * CAM_NEARZ(w) * (-CAM_ZMIN(w) + CAM_ZMAX(w)) / (-CAM_NEARZ(w) + CAM_FARZ(w));
    sh = CAM_NEARZ(w) * w->scrh / w->dist;
    sw = CAM_NEARZ(w) * scrw / w->dist;

    func_00198BF0(w->view_screen);
    w->view_screen[0][0] = w->dist;
    w->view_screen[3][2] = 1.0f;
    w->view_screen[1][1] = w->dist;
    w->view_screen[2][3] = 1.0f;
    w->view_screen[2][2] = 0.0f;
    w->view_screen[3][3] = 0.0f;
    func_00198BF0(mt);
    mt[0][0] = CAM_AX(w);
    mt[1][1] = CAM_AY(w);
    mt[2][2] = az;
    mt[3][0] = CAM_CX(w);
    mt[3][1] = CAM_CY(w);
    mt[3][2] = cz;
    func_001988F8(w->view_screen, mt, w->view_screen);

    func_00198BF0(w->view_clip);
    w->view_clip[0][0] = CAM_NEARZ(w) * 2 / (sw * 2);
    w->view_clip[2][3] = 1.0f;
    w->view_clip[1][1] = 2 * CAM_NEARZ(w) / (sh * 2);
    w->view_clip[2][2] = (CAM_FARZ(w) + CAM_NEARZ(w)) / (CAM_FARZ(w) - CAM_NEARZ(w));
    w->view_clip[3][2] = CAM_FARZ(w) * CAM_NEARZ(w) * -2.0f / (CAM_FARZ(w) - CAM_NEARZ(w));
    w->view_clip[3][3] = 0.0f;

    func_00198BF0(w->clip_screen);
    w->clip_screen[0][0] = w->dist * CAM_AX(w) * sw / CAM_NEARZ(w);
    w->clip_screen[3][3] = 1.0f;
    w->clip_screen[1][1] = w->dist * CAM_AY(w) * sh / CAM_NEARZ(w);
    w->clip_screen[3][0] = CAM_CX(w);
    w->clip_screen[3][1] = CAM_CY(w);
    w->clip_screen[2][2] = (CAM_ZMIN(w) - CAM_ZMAX(w)) * 0.5f;
    w->clip_screen[3][2] = (CAM_ZMAX(w) + CAM_ZMIN(w)) * 0.5f;
}

float (*hh_camera_world_screen_matrix_get(HHCamera *self))[4]
{
#line 587
    ASSERT(self != 0 && "hh_camera_world_screen_matrix_get:ヌルオブジェクトが渡されました");
#line 589
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return self->work->world_screen;
}

float (*hh_camera_world_clip_matrix_get(HHCamera *self))[4]
{
#line 602
    ASSERT(self != 0 && "hh_camera_world_clip_matrix_get:ヌルオブジェクトが渡されました");
#line 604
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return self->work->world_clip;
}

float (*hh_camera_clip_screen_matrix_get(HHCamera *self))[4]
{
#line 617
    ASSERT(self != 0 && "hh_camera_clip_screen_matrix_get:ヌルオブジェクトが渡されました");
#line 619
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return self->work->clip_screen;
}

float (*hh_camera_world_view_matrix_get(HHCamera *self))[4]
{
#line 633
    ASSERT(self != 0 && "hh_camera_world_view_matrix_get:ヌルオブジェクトが渡されました");
#line 635
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return self->work->world_view;
}

float (*func_00112958(HHCamera *self))[4]
{
#line 649
    ASSERT(self != NULL);
#line 651
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return self->work->view_screen;
}

float (*func_001129C0(HHCamera *self))[4]
{
#line 665
    ASSERT(self != NULL);
#line 667
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return self->work->view_clip;
}

/* Per-frame update: view matrix (free or target-tracking), then world->screen / world->clip. */
void func_00112A28(HHCamera *self)
{
    sceVu0FVECTOR up;
    sceVu0FMATRIX view, view_clip;
    void *target = self->work->target;

    if (target == 0) {
        func_001124E0(self);
    } else {
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        up[3] = 0.0f;
        func_00111EE8(self, target, up);
    }
    func_00198B88(view, hh_camera_world_view_matrix_get(self));
    func_00198B88(view_clip, func_001129C0(self));
    func_001988F8(hh_camera_world_screen_matrix_get(self), func_00112958(self),
                  hh_camera_world_view_matrix_get(self));
    func_001988F8(hh_camera_world_clip_matrix_get(self), func_001129C0(self),
                  hh_camera_world_view_matrix_get(self));
}

extern HHCamera *hhObjectCreate(void);
extern void     *hhMemPoolAlloc(void *pool);
extern void      func_00122A40(void *obj, int flags);
void func_00111B08(HHCamera *self);

#ifdef NON_MATCHING /* same instructions; store schedule differs (permuter candidate) */
/* Constructor (message 0x10001): new camera object with default projection. */
HHCamera *func_00112B20(void)
{
    HHCamera *self = hhObjectCreate();
    HHCameraWork *w;

    self->work = hhMemPoolAlloc(D_002A88C0);
    self->objtype = HHCA_OBJTYPE;
    func_00122A40(self, 0);
    w = self->work;
    self->free_func = func_001116E0;
    w->dir[0] = 0.0f; w->dir[1] = 0.0f; w->dir[2] = 1.0f; w->dir[3] = 1.0f;
    w->up[0] = 0.0f;  w->up[1] = -1.0f; w->up[2] = 0.0f;  w->up[3] = 1.0f;
    w->scrw = 1000.0f;
    w->scrh = 1000.0f;
    w->clip_near = 0.001f;
    w->clip_far = 65535.0f;
    w->target = 0;
    w->f432 = 0.0f; w->f436 = 0.0f; w->f440 = 0.0f;
    w->f448 = 0.0f; w->f452 = 0.0f; w->f456 = 0.0f;
    w->roll = 0;
    func_00111C28(self, 512.0f, 1.0f, 1.175f, 2048.0f, 2048.0f, 5.0f, 16777000.0f, 0.1f, 65536.0f);
    func_00111D38(self, 1512.0f, 1448.0f, 0.001f, 65535.0f);
    func_00111B08(self);
    func_00112EA0(self, 0, 0x8000, 0, 0x8000);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhcamera", func_00112B20);
#endif

float func_00112CA8(HHCamera *self)
{
    return self->work->fov;
}

/* Set the field of view (16-bit angle units); derives the screen distance from it. */
void func_00112CB8(HHCamera *self, int angle)
{
    HHCameraWork *w;
#line 833
    ASSERT(self != NULL);
#line 835
    ASSERT(self->objtype == HHCA_OBJTYPE);
    w = self->work;
    w->fov = HH_ANGLE_TO_RAD(angle);
    w->dist = 512.0f / func_001B52D0(w->fov * 0.5f) * 0.5f;
    func_00112558(self);
}

void func_00112D98(void) {
}

void func_00112DA0(HHCamera *self, void *target)
{
#line 863
    ASSERT(self != NULL);
#line 865
    ASSERT(self->objtype == HHCA_OBJTYPE);
    self->work->target = target;
}

void func_00112E18(void) {
}

void func_00112E20(void) {
}

void func_00112E28(void) {
}

extern void  func_00120FF8(int type, void *create, void *destroy);  /* register object class */
extern void *func_00119868(int a, int size);                        /* create work pool */
extern void  func_00119C70(void *pool, const char *name);
extern void  func_00119CB8(void *pool);
extern void *D_002A88C0;        /* camera work pool */
/* TODO: becomes the literal "Camera" once func_00111EE8 (which emits it first) is C. */
extern char  D_001FEA98[];

void func_00112E30(void)
{
    func_00120FF8(HHCA_OBJTYPE, func_001119B0, func_00111AD0);
    D_002A88C0 = func_00119868(0, sizeof(HHCameraWork));
    func_00119C70(D_002A88C0, D_001FEA98);
}

void func_00112E80(void)
{
    func_00119CB8(D_002A88C0);
}

void func_00112EA0(HHCamera *self, int x, int w, int y, int h)
{
    HHCameraWork *wk;
#line 941
    ASSERT(self != NULL);
#line 943
    ASSERT(self->objtype == HHCA_OBJTYPE);
    wk = self->work;
    wk->vp_x = x;
    wk->vp_y = y;
    wk->vp_w = w;
    wk->vp_h = h;
}

/* Set the screen distance; derives the field of view from it. */
void func_00112F48(HHCamera *self, float dist)
{
    HHCameraWork *w;
#line 962
    ASSERT(self != NULL);
#line 964
    ASSERT(self->objtype == HHCA_OBJTYPE);
    w = self->work;
    w->dist = dist;
    w->fov = func_001B4D80(512.0f / dist * 0.5f) * 2.0f;
    func_00112558(self);
}

float func_00112FF8(HHCamera *self)
{
#line 982
    ASSERT(self != NULL);
#line 984
    ASSERT(self->objtype == HHCA_OBJTYPE);
    return self->work->dist;
}

void hhCameraRollSet(HHCamera *self, int roll)
{
#line 1000
    HH_ASSERTMSG(self != NULL, ("ヌルオブジェクトが渡されました。"));
#line 1002
    HH_ASSERTMSG(self->objtype == HHCA_OBJTYPE, ("カメラ以外のオブジェクトが渡されました。"));
    self->work->roll = roll;
}

unsigned short hhCameraRollGet(HHCamera *self)
{
#line 1018
    HH_ASSERTMSG(self != NULL, ("ヌルオブジェクトが渡されました。"));
#line 1020
    HH_ASSERTMSG(self->objtype == HHCA_OBJTYPE, ("カメラ以外のオブジェクトが渡されました。"));
    return self->work->roll;
}

/* Debug overlay (debug flag 0x1000): pad L/R-style triggers step through a list of entries and toggle
 * its display, and a highlight sprite is fitted to the text rectangle (cells of 8x16). Names inferred. */
typedef struct HHDbgEntry { char pad[80]; } HHDbgEntry;
typedef struct HHSprite {
    char  pad0[0x80];
    float pos[4];               /* +0x80 */
    char  pad1[0xA0 - 0x90];
    float scale[4];             /* +0xA0 */
    char  pad2[0x104 - 0xB0];
    unsigned int flags;         /* +0x104: 0x440000 position dirty, 0x200000 scaled */
} HHSprite;
static inline void hhSpritePosX(HHSprite *o, float x) { o->pos[0] = x; o->flags |= 0x440000; }
static inline void hhSpritePosY(HHSprite *o, float y) { o->pos[1] = y; o->flags |= 0x440000; }
static inline void hhSpriteScale(HHSprite *o, float x, float y, float z)
{
    o->scale[0] = x; o->scale[1] = y; o->scale[2] = z;
    o->flags = (o->flags & ~0x200000) | ((x == 1.0f && y == 1.0f && z == 1.0f) ? 0 : 0x200000);
}
extern int D_001D3910;                  /* debug flags */
extern int D_002A8FA8;                  /* entry count */
extern int D_002A8FB0;                  /* selected entry */
extern int D_002A8FB4;                  /* entry display on */
extern int D_002A8FB8, D_002A8FBC, D_002A8FC0, D_002A8FC4; /* text rectangle x0, y0, x1, y1 */
extern HHDbgEntry D_002A8968[];
extern HHSprite *D_002A8FD0;
extern void *D_002A8FCC;
extern void hhTextCls(void *text);              /* 0x132798 */
extern void func_001137C8(int a, int b, HHDbgEntry *entry);
extern int  func_0012A358(int port);            /* pad trigger bits */
extern void func_001213D8(HHSprite *obj, int show);

#ifdef NON_MATCHING /* same size and shape; rectangle block scheduled differently */
void func_00113200(void)
{
    int pad;

    if (!(D_001D3910 & 0x1000))
        return;
    if (D_002A8FB4 && D_002A8FB0 != -1)
        func_001137C8(1, 1, &D_002A8968[D_002A8FB0]);
    pad = func_0012A358(1);
    if (pad & 0x100) {
        hhTextCls(D_002A8FCC);
        D_002A8FB4 = !D_002A8FB4;
    }
    if (pad & 0x8) {
        hhTextCls(D_002A8FCC);
        D_002A8FB0++;
        D_002A8FB4 = 1;
    }
    if (pad & 0x4) {
        hhTextCls(D_002A8FCC);
        D_002A8FB0--;
        D_002A8FB4 = 1;
    }
    if (D_002A8FB0 < 0)
        D_002A8FB0 = D_002A8FA8 - 1;
    else if (D_002A8FB0 >= D_002A8FA8)
        D_002A8FB0 = 0;
    if (D_002A8FC0 > D_002A8FB8) {
        hhSpritePosX(D_002A8FD0, D_002A8FB8 * 8 - 4);
        hhSpritePosY(D_002A8FD0, D_002A8FBC * 16 - 8);
        hhSpriteScale(D_002A8FD0, (D_002A8FC0 - D_002A8FB8) * 8 + 8, (D_002A8FC4 - D_002A8FBC) * 16 + 32, 0);
        func_001213D8(D_002A8FD0, 1);
    } else
        func_001213D8(D_002A8FD0, 0);
    D_002A8FB8 = 80;
    D_002A8FBC = 40;
    D_002A8FC0 = 0;
    D_002A8FC4 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhcamera", func_00113200);
#endif

extern void (*D_002A8FD4)(void);

void func_00113448(void)
{
    D_002A8FD4();
    hhTextCls(D_002A8FCC);
}

void func_00113478(void) {
}

void func_00113480(void) {
}

int func_00113488(void)
{
    return 0;
}
