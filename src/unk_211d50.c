#include "common.h"
#include "game/viewer.h"

#ifndef NULL
#define NULL 0
#endif

/* The character viewer's main loop and menus (lights, colours, motions, positions). */

#define PI 3.1415926f
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }
#define ANG2RAD(a) ((float)((((a) + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f)

typedef struct ViewVecA { float v[4]; } __attribute__((aligned(16))) ViewVecA;

extern int func_0012A358(int port);                             /* pad trigger bits */
extern int func_0012A390(int port);                             /* pad held bits */
extern int func_0012A3C8(int port, int which);                  /* stick magnitude */
extern int func_0012A3F8(int port, int which);                  /* stick angle */
extern float func_001B5010(float x);                            /* cosf */
extern float func_001B51E8(float x);                            /* sinf */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern int func_0014DAB0(int x, int y, int cols, int rows, int color); /* menu create */
extern void func_0014DD50(int menu, const char *fmt, ...);      /* menu line (printf) */
extern int func_0014DDF8(int menu, int start);                  /* run: the item or -1 */
extern void func_0014DC50(int menu);                            /* menu delete */
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFRect(HHObject *prim, short *rect, unsigned int col);
extern void hhObjectDestroy(HHObject *obj);
extern void hhObjectEulerSet(HHObject *self, int x, int y, int z);
extern int func_00121888(HHObject *self, float *angles);
extern void func_001213D8(HHObject *obj, int show);
extern int hhObjectMotionMarkerCurrentIndexGet(HHObject *self);
extern int func_001272F0(HHObject *self);                       /* motion frame */
extern void func_00127320(HHObject *self, int frame);           /* motion frame set */
extern void func_00127630(HHObject *self);
extern void func_00127648(HHObject *self);                      /* motion play */
extern void func_00127710(HHObject *self);                      /* motion stop */
extern void func_00186168(Viewer *c);
extern void func_00186260(Viewer *c);
extern void func_00186318(Viewer *c);
extern void func_00186430(Viewer *c);
extern void func_00186440(Viewer *c);
extern const char *D_001F1570[];                                /* main menu */
extern void (*D_001F1590[])(Viewer *c);
extern short D_001F15E0[];                                      /* background rectangle */

extern const char *D_001F15B0[];                                /* background menu */

/* Speed input: which motion. */
typedef struct SpeedArg {
    Viewer *c;
    int no;
} SpeedArg;

extern Viewer *D_00323D98;                                      /* viewer being edited */
extern float *D_00323D9C;                                       /* light value being edited */
extern unsigned char *D_00323DA0;                               /* colour component being edited */
extern int D_00323DA4;                                          /* value window */
extern int func_0014C5D0(int x, int y, int cols, int rows, int color); /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C760(int win);                             /* window clear */
extern int func_0014F398(int x, int y);                         /* number input create */
extern void func_0014F500(int in);                              /* number input delete */
extern void func_0014F5E8(int in, int min);
extern void func_0014F610(int in, int max);
extern void func_0014F638(int in, int value);
extern void func_0014F730(int in, void (*func)(), void *arg);   /* on change */
extern int func_0014F758(int in);                               /* run */
extern void func_001229B8(HHObject *self, int mask, int f);
extern void func_00127828(HHObject *self, float speed);         /* motion speed */
extern void func_00185930(Viewer *v);                           /* lights into the scene */
void func_00187D38(int value, void *arg);
extern Viewer *D_00323DA8;                                      /* the viewer the light menu edits */
extern float func_001B5110(float x);                            /* floorf */
extern void func_0014DCB0(int menu, const char *s);             /* menu line */
extern void func_0014E3C0(int menu);                            /* menu clear */
extern void func_001218B0(HHObject *self, int *ang);            /* Euler angles get */
extern void func_00185BF8(Viewer *v, int show);                 /* light arrows */
const char *func_00187160(int on);
void func_001874F8(float *col);
void func_001876D0(int value, void *arg);
void func_00187EC8(Viewer *c, HHLight *light);
extern int D_001F15AC;                                          /* last motion picked */
extern ViewVec D_001F15C0;                                      /* tilt ring position */
extern ViewVec D_001F15D0;                                      /* ring position */
extern float func_001B5360(float x);                            /* asinf */
extern float func_001B5378(float y, float x);                   /* atan2f */
extern void func_00117CD8(HHLight *self, float *dir);           /* light direction get */
extern void func_00198988(float *v0, float *v1);                /* sceVu0Normalize */
extern void hhLightDirectionSet(HHLight *self, float *dir);
extern void hhTaskTrans(void);
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void func_0014C670(int win, const char *s);              /* window print */
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
extern void hhPrimAddFLines(HHObject *prim, short *pts, unsigned int col, int n);
extern void func_00122A40(HHObject *self, int layer);
HHObject *func_001882D0(void);
void func_00188490(HHObject *obj);

static inline void view_scale_set(HHObject *obj, float x, float y, float z)
{
    obj->scale[2] = z;
    obj->scale[1] = y;
    obj->scale[0] = x;
    obj->flags |= 0x440000;
    obj->flags = (obj->flags & ~0x200000) | ((x != 1.0f || y != 1.0f || z != 1.0f) << 21);
}
func_001877B8(int value, SpeedArg *a);
void func_00187C08(int value, void *arg);

/* A value in thousandths, rounded up. */
#define MILLI(x) ((int)-func_001B5110(-((x) * 1000.0f)))

int func_00187DB8(const char **names, int n, int start);
void func_00187A90(Viewer *c);
void func_00187C40(Viewer *c);
void func_00189190(Viewer *c, unsigned char r, unsigned char g, unsigned char b);
void func_00189200(Viewer *c, unsigned int color);
void func_00189268(Viewer *c);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186768);

/* START pauses and resumes the motion; while paused, R1/L1 (0x20/0x40) step a frame. */
void func_00186BF8(Viewer *c)
{
    int pad = func_0012A358(0);
    int frame;

    if (!c->paused) {
        if (pad & 0x800) {
            c->paused = 1;
            func_00127710(c->model);
        }
    } else if (pad & 0x800) {
        c->paused = 0;
        func_00127648(c->model);
    } else {
        frame = func_001272F0(c->model);
        if (pad & 0x20)
            func_00127320(c->model, frame + 0x10000);
        else if (pad & 0x40)
            func_00127320(c->model, frame - 0x10000);
    }
}

#ifdef NON_MATCHING /* the original converts the stick magnitude before the cosf call and scales it after; register choice differs */
/* The left stick moves the character on the ground; up and down (4/8) move it in z. */
void func_00186CE8(Viewer *c)
{
    HHObject *base = c->base;
    ViewVecA pos = *(ViewVecA *)base->pos;
    int ang = func_0012A3F8(0, 0);
    int mag = func_0012A3C8(0, 0);
    int pad;
    float r;

    if (mag > 64) {
        r = (float)mag * (1.0f / 128.0f) / 30.0f;
        pos.v[0] += r * func_001B5010(ANG2RAD(ang));
        pos.v[1] += r * func_001B51E8(ANG2RAD(-ang));
    }
    pad = func_0012A390(0);
    if (pad & 4)
        pos.v[2] -= 0.09375f;
    if (pad & 8)
        pos.v[2] += 0.09375f;
    view_pos_set(base, (ViewVec *)&pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186CE8);
#endif

/* The buttons on the right turn the character. */
void func_00186E80(Viewer *c)
{
    HHObject *base = c->base;
    float ang[4];
    int pad = func_0012A390(0);

    if (pad & 0x1000)
        c->rot[0] -= 0x222;
    if (pad & 0x4000)
        c->rot[0] += 0x222;
    if (pad & 0x2000)
        c->rot[1] -= 0x222;
    if (pad & 0x8000)
        c->rot[1] += 0x222;
    if (pad & 0xF000)
        func_00121888(base, ang);
    hhObjectEulerSet(base, c->rot[0], c->rot[1], c->rot[2]);
}

#ifdef NON_MATCHING /* the base position flags are stored before the copy back, and the second copy half uses v1 */
/* L3 (0x80) resets the rotation and lowers the character; SELECT-like 0x200 resets all. */
void func_00186F40(Viewer *c)
{
    HHObject *base = c->base;
    int pad = func_0012A358(0);
    ViewVecA pos;

    if (pad & 0x80) {
        func_00186430(c);
        pos = *(ViewVecA *)base->pos;
        pos.v[1] = -0.9f;
        view_pos_set(base, (ViewVec *)&pos);
    }
    if (pad & 0x200) {
        func_00186430(c);
        func_00186440(c);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186F40);
#endif

func_00187000(Viewer *c)
{
    if (hhObjectMotionMarkerCurrentIndexGet(c->model) > 0 && (func_0012A358(0) & 0x20))
        func_00127630(c->model);
}

/* Right/left (2/1) on the pad pick the next or previous motion. */
func_00187050(Viewer *c)
{
    int pad = func_0012A358(0);

    if (pad & 2) {
        func_00186318(c);
        func_00186168(c);
    }
    if (pad & 1) {
        func_00186260(c);
        func_00186168(c);
    }
}

void func_001870C0(void) {
}

/* Opens the main menu; returns 1 when "end" (item 3) was picked. */
int func_001870C8(Viewer *c)
{
    int i;

    if (!(func_0012A358(0) & 0x110))
        return 0;
    i = 0;
    while ((i = func_00187DB8(D_001F1570, 7, i)) >= 0 && D_001F1590[i] != NULL)
        D_001F1590[i](c);
    return i == 3;
}

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E18);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E30);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E40);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E50);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E68);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E78);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E90);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EA8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EB8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EE0);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EE8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EF0);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EF8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F18);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F28);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F40);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F50);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F60);

const char *func_00187160(int on)
{
    return on ? "○" : "×";
}

/* Light menu: switch each light, set its colour, or turn it by hand from a fixed camera. */
void func_00187180(Viewer *c)
{
    static const ViewVec campos = { { 0.0f, 0.0f, 3.0f, 1.0f } };
    ViewVecA pos;
    int rot[4];
    ViewVecA bpos;
    HHObject *cam;
    HHObject *base;
    Viewer *save;
    int sel = 0;
    int menu, sub, r;

    if (c->loaded != 1)
        return;
    func_00185BF8(c, 1);
    cam = c->camera;
    pos = *(ViewVecA *)cam->pos;
    func_001218B0(cam, rot);
    view_pos_set(cam, (ViewVec *)&campos);
    hhObjectEulerSet(cam, 0, 0x8000, 0);
    c = D_00323DA8;
    save = D_00323D98;
    D_00323D98 = c;
    menu = func_0014DAB0(20, 20, 7, 4, -1);
redraw:
    func_0014E3C0(menu);
    func_0014DD50(menu, "%s平行光源１", func_00187160(c->use[0]));
    func_0014DD50(menu, "%s平行光源２", func_00187160(c->use[1]));
    func_0014DD50(menu, "%s平行光源３", func_00187160(c->use[2]));
    func_0014DD50(menu, "%sアンビエント", func_00187160(c->use[3]));
next:
    sel = func_0014DDF8(menu, sel);
    if (sel < 0)
        goto done;
    sub = func_0014DAB0(20, 120, 4, sel < 3 ? 3 : 2, -1);
    func_0014DCB0(sub, "ON/OFF");
    func_0014DCB0(sub, "色設定");
    if (sel < 3)
        func_0014DCB0(sub, "向き設定");
    r = func_0014DDF8(sub, 0);
    func_0014DC50(sub);
    switch (r) {
    case 0:
        c->use[sel] = !c->use[sel];
        func_00185930(c);
        goto redraw;
    case 1:
        func_001874F8(c->color[sel].v);
        break;
    case 2:
        base = c->base;
        bpos = *(ViewVecA *)base->pos;
        base->flags |= 0x440000;
        base->pos[1] = -0.9f;
        base->pos[2] = 0.0f;
        base->pos[0] = 0.0f;
        func_00187EC8(c, c->light[sel]);
        view_pos_set(c->base, (ViewVec *)&bpos);
        break;
    }
    goto next;
done:
    view_pos_set(cam, (ViewVec *)&pos);
    hhObjectEulerSet(cam, rot[0], rot[1], rot[2]);
    func_0014DC50(menu);
    D_00323D98 = save;
    func_00185BF8(c, 0);
}

/* Edits a colour's red, green and blue in thousandths. */
void func_001874F8(float *col)
{
    float *p[3];
    int menu;
    int sel = 0;
    int in;

    p[0] = col;
    p[1] = col + 1;
    p[2] = col + 2;
    menu = func_0014DAB0(400, 20, 4, 3, -1);
    do {
        func_0014E3C0(menu);
        func_0014DD50(menu, "赤：%4d", MILLI(col[0]));
        func_0014DD50(menu, "緑：%4d", MILLI(col[1]));
        func_0014DD50(menu, "青：%4d", MILLI(col[2]));
        sel = func_0014DDF8(menu, sel);
        if (sel >= 0) {
            in = func_0014F398(400, 100);
            func_0014F5E8(in, 0);
            func_0014F610(in, 1000);
            func_0014F638(in, MILLI(*p[sel]));
            D_00323D9C = p[sel];
            func_0014F730(in, func_001876D0, 0);
            func_0014F758(in);
            func_0014F500(in);
        }
    } while (sel >= 0);
    func_0014DC50(menu);
}

/* Number input callback: a light value in thousandths. */
void func_001876D0(int value, void *arg)
{
    *D_00323D9C = value / 1000.0f;
    func_00185930(D_00323D98);
}

/* Loop menu: "no loop" or "loop". */
func_00187718(Viewer *c)
{
    int menu = func_0014DAB0(40, 60, 6, 2, -1);
    int r;

    func_0014DD50(menu, "ループしない\n");
    func_0014DD50(menu, "ループさせる\n");
    r = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    if (r >= 0)
        func_001229B8(c->model, 8, (~r & 1) << 3);
}

/* Number input callback: a motion's speed in thousandths. */
func_001877B8(int value, SpeedArg *a)
{
    Viewer *c = a->c;

    c->speed[a->no] = value / 1000.0f;
    func_00127828(c->model, c->speed[c->motionNo]);
    GM_NO_SIBCALL(value);
}

/* Motion speed menu: each motion's speed in thousandths. */
void func_00187818(Viewer *c)
{
    SpeedArg a;
    int menu, in, i;

    a.c = c;
    a.no = c->motionNo;
    while (1) {
        menu = func_0014DAB0(0x4000, 0x4000, 17, 10, -1);
        for (i = 0; i < c->motionCount; i++)
            func_0014DD50(menu, "モーション %2d：%5d", i, MILLI(c->speed[i]));
        a.no = func_0014DDF8(menu, a.no);
        func_0014DC50(menu);
        if (a.no < 0)
            break;
        D_001F15AC = a.no;
        in = func_0014F398(100, 100);
        func_0014F5E8(in, 0);
        func_0014F610(in, 100000);
        func_0014F638(in, MILLI(c->speed[a.no]));
        func_0014F730(in, func_001877B8, &a);
        func_0014F758(in);
        func_0014F500(in);
    }
}

/* Background menu: black, a colour of the viewer's choice, or one set by hand. */
void func_001879B8(Viewer *c)
{
    int state = 0;

    while (1) {
        state = func_00187DB8(D_001F15B0, 3, state);
        switch (state) {
        case 0:
            func_00189190(c, 0, 0, 0);
            break;
        case 1:
            func_00187C40(c);
            break;
        case 2:
            func_00187A90(c);
            break;
        default:
            return;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212040);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212050);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212060);

/* Background colour by red, green and blue. */
void func_00187A90(Viewer *c)
{
    unsigned char *p[3];
    int menu;
    int sel = 0;
    int in;

    p[0] = &c->bgColor[0];
    p[1] = &c->bgColor[1];
    p[2] = &c->bgColor[2];
    D_00323D98 = c;
    menu = func_0014DAB0(400, 20, 4, 3, -1);
    do {
        func_0014E3C0(menu);
        func_0014DD50(menu, "赤:%3d", c->bgColor[0]);
        func_0014DD50(menu, "緑:%3d", c->bgColor[1]);
        func_0014DD50(menu, "青:%3d", c->bgColor[2]);
        sel = func_0014DDF8(menu, sel);
        if (sel >= 0) {
            in = func_0014F398(400, 100);
            func_0014F5E8(in, 0);
            func_0014F610(in, 255);
            func_0014F638(in, *p[sel]);
            D_00323DA0 = p[sel];
            func_0014F730(in, func_00187C08, 0);
            func_0014F758(in);
            func_0014F500(in);
        }
    } while (sel >= 0);
    func_0014DC50(menu);
}

/* Number input callback: one background component. */
void func_00187C08(int value, void *arg)
{
    *D_00323DA0 = value;
    func_00189190(D_00323D98, D_00323D98->bgColor[0], D_00323D98->bgColor[1], D_00323D98->bgColor[2]);
}

/* Grey background: one number sets all three components. */
void func_00187C40(Viewer *c)
{
    int win, in, v;

    D_00323D98 = c;
    win = func_0014C5D0(400, 20, 4, 3, -1);
    D_00323DA4 = win;
    v = (c->bgColor[1] * 6 + c->bgColor[0] * 3 + c->bgColor[2]) / 10;
    in = func_0014F398(400, 100);
    func_0014F5E8(in, 0);
    func_0014F610(in, 255);
    func_0014F638(in, v);
    func_0014F730(in, func_00187D38, 0);
    func_0014F758(in);
    func_0014F500(in);
    func_0014C610(win);
}

void func_00187D38(int value, void *arg)
{
    D_00323D98->bgColor[0] = D_00323D98->bgColor[1] = D_00323D98->bgColor[2] = value;
    func_0014C760(D_00323DA4);
    func_0014C6B0(D_00323DA4, "赤:%3d\n緑:%3d\n青:%3d", D_00323D98->bgColor[0], D_00323D98->bgColor[1], D_00323D98->bgColor[2]);
    func_00189190(D_00323D98, D_00323D98->bgColor[0], D_00323D98->bgColor[1], D_00323D98->bgColor[2]);
}

/* A menu of n names at (20, 20); returns the item picked or -1. */
int func_00187DB8(const char **names, int n, int start)
{
    int w = 0;
    int i, len, menu, r;

    for (i = 0; i < n; i++) {
        len = func_001BE7EC(names[i]);
        if (w < len)
            w = len;
    }
    menu = func_0014DAB0(20, 20, (w + 1) / 2, n, -1);
    for (i = 0; i < n; i++)
        func_0014DD50(menu, "%s\n", names[i]);
    r = func_0014DDF8(menu, start);
    func_0014DC50(menu);
    return r;
}

int func_00187EB0(const char **names, int n)
{
    return func_00187DB8(names, n, 0);
}

/* Turns a light by hand: up/down tilt it, left/right turn it; two rings show the direction. */
void func_00187EC8(Viewer *c, HHLight *light)
{
    float dir[4];
    sceVu0FVECTOR raw;
    char buf[0x80];
    HHObject *ring1, *ring2;
    float scale, pitch, yaw, s;
    int win, pad;
    ViewVec *tilt;

    ring1 = func_001882D0();
    ring2 = func_001882D0();
    hhObjectEulerSet(ring2, 0x4000, 0, 0);
    scale = ring2->scale[0];
    win = func_0014C5D0(392, 20, 5, 3, -1);
    func_00117CD8(light, raw);
    func_00198988(dir, raw);
    pitch = func_001B5360(dir[1]);
    yaw = func_001B5378(dir[2], dir[0]);
    goto show;
    do {
        pad = func_0012A390(0);
        if (pad & 0x4000) {
            pitch += PI / 180.0f;
            if (PI / 2 < pitch)
                pitch = PI / 2;
        } else if (pad & 0x1000) {
            pitch -= PI / 180.0f;
            if (pitch < -PI / 2)
                pitch = -PI / 2;
        }
        if (pad & 0x2000) {
            yaw += PI / 180.0f;
            while (2.0f * PI <= yaw)
                yaw -= 2.0f * PI;
        } else if (pad & 0x8000) {
            yaw -= PI / 180.0f;
            while (yaw <= -2.0f * PI)
                yaw += 2.0f * PI;
        }
        hhObjectEulerSet(ring1, 0, (int)(-yaw * 32768.0f / PI) & 0xFFFF, 0);
        tilt = &D_001F15C0;
        tilt->v[1] = func_001B51E8(-pitch);
        view_pos_set(ring2, tilt);
        s = scale * func_001B5010(pitch);
        view_scale_set(ring2, s, s, s);
        if (pad & 0xF000) {
            dir[1] = func_001B51E8(pitch);
            dir[0] = func_001B5010(pitch) * func_001B5010(yaw);
            dir[2] = func_001B5010(pitch) * func_001B51E8(yaw);
            hhLightDirectionSet(light, dir);
            func_00185930(c);
        show:
            func_0014C760(win);
            func_001BE248(buf, "x:%+7.5f\ny:%+7.5f\nz:%+7.5f", dir[0], dir[1], dir[2]);
            func_0014C670(win, buf);
        }
        hhTaskTrans();
    } while (!(func_0012A358(0) & 0xF0));
    func_0014C610(win);
    func_00188490(ring1);
    func_00188490(ring2);
}

/* A ring of 30 points, for the light direction editor. */
HHObject *func_001882D0(void)
{
    short *pts = func_0014A420(30 * 4);
    HHObject *prim;
    float a;
    int i;

    for (i = 0; i < 30; i++) {
        a = (float)i * (2.0f * PI) / 29.0f;
        pts[i * 2] = func_001B5010(a) * 1000.0f;
        pts[i * 2 + 1] = func_001B51E8(a) * 1000.0f;
    }
    prim = hhPrimCreate(10);
    func_0012B458(prim);
    func_0012B7A0(prim);
    hhPrimAddFLines(prim, pts, 0x8000FF00, 30);
    func_0012B4A8(prim);
    func_00122A40(prim, 0);
    view_pos_set(prim, &D_001F15D0);
    hhObjectEulerSet(prim, 0, 0, 0);
    prim->scale[0] = prim->scale[1] = prim->scale[2] = 0.001f;
    prim->flags |= 0x440000;
    prim->flags = (prim->flags & ~0x200000) | 0x200000;
    func_001213D8(prim, 1);
    func_0014A530(pts);
    return prim;
}

void func_00188490(HHObject *obj)
{
    hhObjectDestroy(obj);
}

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_001884A8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212130);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188600);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188950);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212168);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212170);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188A98);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188F68);

void func_00189160(Viewer *c)
{
    func_00189200(c, 0x80000000);
}

void func_00189178(Viewer *c)
{
    func_00189268(c);
}

/* Sets the background colour. */
void func_00189190(Viewer *c, unsigned char r, unsigned char g, unsigned char b)
{
    if (c->bg)
        func_00189268(c);
    func_00189200(c, r | (b << 16 | g << 8) | 0x80000000);
}

void func_00189200(Viewer *c, unsigned int color)
{
    c->bg = hhPrimCreate(0x92);
    func_0012B7A0(c->bg);
    hhPrimAddFRect(c->bg, D_001F15E0, color);
    func_0012B4A8(c->bg);
    func_001213D8(c->bg, 1);
}

void func_00189268(Viewer *c)
{
    if (c->bg) {
        hhObjectDestroy(c->bg);
        c->bg = NULL;
    }
}
