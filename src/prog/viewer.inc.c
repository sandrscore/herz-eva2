#include "common.h"
#include "hahig/hhobject.h"
#include "prog.h"

/* Scene viewer for developers, linked into both TITLE.BIN and ENDING.BIN: shows one object of an
 * archive over a gradient, with menus for the gradient, the ambient light and a free camera. */

#define PI 3.1415926f
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }

typedef struct HHLight HHLight;
typedef struct ViewVec { float v[4]; } ViewVec;                 /* word-aligned copy */
typedef struct ViewVecA { float v[4]; } __attribute__((aligned(16))) ViewVecA;

typedef struct ViewRgb {            /* a colour in percent */
    int r, g, b;
} ViewRgb;

typedef struct ViewRgbF {
    float r, g, b;
} ViewRgbF;

typedef struct ViewWork {
    int arc;                        /* +0x00 */
    HHObject *base;                 /* +0x04 the model's parent */
    HHObject *model;                /* +0x08 */
    HHObject *camera;               /* +0x0C */
    HHLight *light;                 /* +0x10 ambient */
    int grad;                       /* +0x14 background primitive */
    ViewRgbF col;                   /* +0x18 ambient colour */
} ViewWork;

/* A rectangle with a colour per corner (func_00146000). */
typedef struct GradRect {
    int type;
    int pri;
    int x, y, w, h;
    unsigned char col[4][4];
} GradRect;

typedef struct ViewItem {
    const char *name;
    void (*func)(void);
} ViewItem;

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0012A390(int port);                             /* pad held bits */
extern float func_001B5110(float x);                            /* floorf */
extern void func_001218B0(HHObject *self, int *ang);
extern void hhObjectEulerSet(HHObject *self, int x, int y, int z);
extern HHObject *hhObjectGetByID(int id);
extern int func_00127490(HHObject *self, int id);               /* motion set */
extern void func_00127648(HHObject *self);                      /* motion play */
extern HHObject *func_00112B20(void);                           /* camera create */
extern void func_00112CB8(HHObject *camera, int angle);         /* field of view */
extern void func_00112DA0(HHObject *camera, HHObject *target);
extern void func_00112EA0(HHObject *camera, int x, int w, int y, int h);    /* turn limits */
extern void *func_00113968(void);                               /* debug font */
extern HHObject *func_00132968(void *font, int cols, int rows, int prio);   /* text create */
extern void func_00132BC8(HHObject *text, int col);
extern void hhTextCls(HHObject *text);
extern void hhTextPrintf(HHObject *text, const char *fmt, ...);
extern void hhPrimAddFRect(HHObject *prim, short *rect, unsigned int col);
extern HHLight *func_00117E70(void);                            /* ambient light create */
extern void hhLightColorRGBSet(HHLight *self, float r, float g, float b);
extern void func_0011E130(HHObject *model, int slot, HHLight *light);
extern void *func_00139138(void);                               /* current scene */
extern void func_00139158(void *scene, HHObject *camera);
extern int hhFileArchiveLoad(const char *name);
extern void func_00114F88(int arc);                             /* archive free */
extern int func_00146000(GradRect *d);                          /* debug primitive create */
extern void func_00146130(int i);                               /* free */
extern void func_00146180(int i);                               /* show */
extern void func_001461C8(int i);                               /* hide */
extern int func_0014F9D8(int x, int y, int value, int min, int max, int prio,
                         void (*func)(int value, void *arg), void *arg);    /* number editor */
extern int func_0015B4F8(ViewItem *items, int n, int x, int y, int start);
extern int func_0015B628(const char **names, int x, int y, int start);

extern ViewWork viewer_work;

int viewer_select(ViewItem *items, int n, int start);
ViewWork *viewer_load(ViewWork *w, const char *name, int id);
void viewer_free(ViewWork *w);

static __inline__ void view_pos_set(HHObject *obj, ViewVec *pos)
{
    *(ViewVec *)obj->pos = *pos;
    obj->flags |= 0x440000;
}

/* A 16-bit angle in radians. */
static inline float view_ang2rad(int a)
{
    return (float)((((a) + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}

/* Degrees as a 16-bit angle. */
static inline int view_angle(int deg)
{
    int a;

    a = deg * 65536;
    a = a / 360;
    return a;
}

static inline void view_scene_camera(HHObject *camera)
{
    func_00139158(func_00139138(), camera);
}

static inline int view_degrees(int angle)
{
    return (unsigned short)angle * 360 / 65536;
}

void viewer_open(const char *name, int id)
{
    viewer_load(&viewer_work, name, id);
}

void viewer_close(void)
{
    viewer_free(&viewer_work);
}

void viewer_ambient_set(float r, float g, float b)
{
    viewer_work.col.r = r;
    viewer_work.col.g = g;
    viewer_work.col.b = b;
    hhLightColorRGBSet(viewer_work.light, r, g, b);
}

void viewer_gradient_toggle(void)
{
    static int hidden = 0;

    hidden++;
    if (hidden & 1)
        func_001461C8(viewer_work.grad);
    else
        func_00146180(viewer_work.grad);
}

static const char *ambient_names[] = {"赤", "緑", "青", "戻す", NULL};

static GradRect gradient = {
    5, 100, 0, 0, 512, 448, {{0, 0, 0, 0x80}, {0, 0, 0, 0x60}, {0, 0, 0, 0x40}, {0, 0, 0, 0}}
};
static ViewVecA base_pos = {{0.0f, 0.0f, 0.0f, 1.0f}};
static ViewVecA camera_pos = {{-0.2f, 8.0f, -10.93f, 1.0f}};

static ViewRgb ambient_old = {0, 0, 0};
static ViewRgb ambient = {0, 0, 0};

/* The number editor changed one component. */
void viewer_ambient_edit(int value, void *arg)
{
    if (value != -1)
        *(int *)arg = value;
    hhLightColorRGBSet(viewer_work.light, ambient.r / 100.0f, ambient.g / 100.0f, ambient.b / 100.0f);
}

void viewer_ambient_input(int *p)
{
    int v = func_0014F9D8(0x4000, 0x4000, *p, 0, 200, 1, viewer_ambient_edit, p);

    if (v != -1)
        *p = v;
}

void viewer_ambient_menu(void)
{
    int sel;

    ambient_old.r = ambient.r = viewer_work.col.r * 100.0f;
    ambient_old.g = ambient.g = viewer_work.col.g * 100.0f;
    ambient_old.b = ambient.b = viewer_work.col.b * 100.0f;
    sel = 0;
    while ((sel = func_0015B628(ambient_names, 100, 100, sel)) >= 0) {
        switch (sel) {
        case 0:
            viewer_ambient_input(&ambient.r);
            break;
        case 1:
            viewer_ambient_input(&ambient.g);
            break;
        case 2:
            viewer_ambient_input(&ambient.b);
            break;
        case 3:
            ambient.r = ambient_old.r;
            ambient.g = ambient_old.g;
            ambient.b = ambient_old.b;
            break;
        }
        hhLightColorRGBSet(viewer_work.light, ambient.r / 100.0f, ambient.g / 100.0f,
                           ambient.b / 100.0f);
    }
    viewer_work.col.r = ambient.r / 100.0f;
    viewer_work.col.g = ambient.g / 100.0f;
    viewer_work.col.b = ambient.b / 100.0f;
}

/* Free camera: the pad moves and turns it until L1/R1 (0x600); 0x100 resets it. */
void viewer_camera(void)
{
    ViewVecA pos;
    int rot[4];
    HHObject *cam, *text, *bg;
    int pad, ang, move;
    static const int prio = 10;

    func_001BD148(&pos, 0, sizeof(pos));
    pos.v[1] = 1.0f;
    func_001BD148(rot, 0, sizeof(rot));
    {
    ViewWork *w = &viewer_work;
    short rect[4] = {0, 0, 200, 40};

    while (func_0012A390(0))
        hhTaskTrans();
    cam = w->camera;
    pos = *(ViewVecA *)cam->pos;
    func_001218B0(cam, rot);
    func_00112DA0(cam, NULL);
    text = func_00132968(func_00113968(), 25, 2, prio);
    text->pos[0] = 300.0f;
    text->pos[1] = 20.0f;
    text->flags |= 0x440000;
    func_00132BC8(text, -1);
    func_001213D8(text, 1);
    bg = hhPrimCreate(prio + 1);
    bg->pos[0] = 290.0f;
    bg->pos[1] = 15.0f;
    bg->flags |= 0x440000;
    func_0012B7A0(bg);
    hhPrimAddFRect(bg, rect, 0x50202020);
    func_0012B4A8(bg);
    func_001213D8(bg, 1);
    while (!(func_0012A390(0) & 0x600) && !((pad = func_0012A390(0)) & 0x600)) {
        if (pad & 1)
            pos.v[1] += 0.05f;
        if (pad & 2)
            pos.v[1] -= 0.05f;
        move = 0;
        ang = 0;
        if (pad & 0x1000) {
            move = 0x80;
            ang = 0;
        }
        if (pad & 0x4000) {
            move = 0x80;
            ang = 0x8000;
        }
        if (pad & 0x2000) {
            move = 0x80;
            ang = 0xC000;
        }
        if (pad & 0x8000) {
            move = 0x80;
            ang = 0x4000;
        }
        if (move > 0) {
            pos.v[0] += func_001B51E8(view_ang2rad(rot[1] + ang)) * 0.05f;
            pos.v[2] += cosf(view_ang2rad(rot[1] + ang)) * 0.05f;
        }
        if (pad & 0x20)
            rot[1] -= 0xB6;
        if (pad & 0x80)
            rot[1] += 0xB6;
        if (pad & 0x10)
            rot[0] -= 0xB6;
        if (pad & 0x40)
            rot[0] += 0xB6;
        if (pad & 0x100) {
            static const ViewVecA home = {{-0.2f, 8.0f, -10.93f, 1.0f}};

            pos = home;
            rot[0] = view_angle(147);
            rot[1] = 0x8000;
            rot[2] = 0;
        }
        view_pos_set(cam, (ViewVec *)&pos);
        hhObjectEulerSet(cam, rot[0], rot[1], rot[2]);
        hhTextCls(text);
        hhTextPrintf(text, "Pos (%5d,%5d,%5d)\nRot (%5d,%5d,%5d)\n",
                     (int)-func_001B5110(-(pos.v[0] * 100.0f)),
                     (int)-func_001B5110(-(pos.v[1] * 100.0f)),
                     (int)-func_001B5110(-(pos.v[2] * 100.0f)),
                     view_degrees(rot[0]),
                     view_degrees(rot[1]),
                     view_degrees(rot[2]));
        hhTaskTrans();
    }
    hhObjectDestroy(text);
    hhObjectDestroy(bg);
    }
}

void viewer_menu(void)
{
    ViewItem items[3] = {
        {"グラデのＯＮＯＦＦ", viewer_gradient_toggle},
        {"アンビエント", viewer_ambient_menu},
        {"カメラ", viewer_camera},
    };

    viewer_select(items, 3, 0);
}

/* Run items until the menu is left; returns the last one. */
int viewer_select(ViewItem *items, int n, int start)
{
    int sel;

    while ((sel = func_0015B4F8(items, n, 0x4000, 0x4000, start)) >= 0) {
        start = sel;
        if (items[start].func != NULL)
            items[start].func();
    }
    hhTaskTrans();
    return start;
}

ViewWork *viewer_load(ViewWork *w, const char *name, int id)
{
    w->arc = hhFileArchiveLoad(name);
    w->model = hhObjectGetByID(id);
    w->base = hhObjectCreate();
    w->base->id = 0x22B8;
    func_001214E0(w->model, w->base);
    view_pos_set(w->base, (ViewVec *)&base_pos);
    func_001213D8(w->model, 1);
    func_00127490(w->model, 0);
    func_00127648(w->model);
    w->camera = func_00112B20();
    func_00112EA0(w->camera, 0, 0x8000, 0, 0x8000);
    view_pos_set(w->camera, (ViewVec *)&camera_pos);
    hhObjectEulerSet(w->camera, view_angle(147), 0x8000, 0);
    func_00112CB8(w->camera, 0x1E8E);
    func_00112DA0(w->camera, NULL);
    view_scene_camera(w->camera);
    w->light = func_00117E70();
    func_0011E130(w->model, 3, w->light);
    w->col.b = w->col.g = w->col.r = 1.0f;
    hhLightColorRGBSet(w->light, 1.0f, 1.0f, 1.0f);
    w->grad = func_00146000(&gradient);
    func_00146180(w->grad);
    return w;
}

void viewer_free(ViewWork *w)
{
    func_00146130(w->grad);
    func_001213D8(w->base, 0);
    hhObjectDestroy(w->camera);
    hhObjectDestroy(w->base);
    hhObjectDestroy(w->model);
    hhObjectDestroy((HHObject *)w->light);
    func_00114F88(w->arc);
    GM_NO_SIBCALL(w);
}
