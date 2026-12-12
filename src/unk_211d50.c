#include "common.h"
#include "game/viewer.h"

#ifndef NULL
#define NULL 0
#endif

/* The character viewer's main loop and menus (lights, colours, motions, positions). */

#define PI 3.1415926f
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }
#define ANG2RAD(a) ((float)((((a) + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f)

/* ANG2RAD as a function: each use keeps its own 0x8000 (an immediate, as in the original). */
static inline float view_ang2rad(int a)
{
    return ANG2RAD(a);
}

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
extern void sceVu0Normalize(float *v0, float *v1);                /* sceVu0Normalize */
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
extern HHObject *D_00323DAC;                                    /* guide grid */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void hhPrimAddFLine(HHObject *prim, int x0, int y0, int x1, int y1, unsigned int col);
extern HHObject *func_00132968(void *font, int cols, int rows, int prio); /* text create */
extern void *func_00113968(void);                               /* debug font */
extern void func_00132BC8(HHObject *self, int v);
extern void func_00112DA0(HHObject *camera, HHObject *target);  /* camera target */
extern void hhTextCls(HHObject *self);
extern void hhTextPrintf(HHObject *self, const char *fmt, ...);
extern unsigned char D_001D3914;                                /* whose debug output */
extern int D_001D8140;                                          /* motion interpolation: spline or linear */
extern int D_001D7DA8;
extern struct PadWork D_00215800;
#define PAD_TRG (((unsigned short *)&D_00215800)[2])
extern void func_001137C8(int a, int line, const char *fmt, ...); /* debug print at line */
extern int func_0015B610(const char **names, int x, int y);    /* pick from a list */
extern void func_00144188(void (*func)(void *buf, int size));   /* start the host receiver */
extern int hhFileArchiveLoad(const char *path);
extern void hhTaskSleep(int frames);
extern void func_001857A0(Viewer *src, Viewer *dst);            /* viewer copy */
extern void func_001858E8(Viewer *v);                           /* viewer select */
extern void func_00185EE8(Viewer *c, const char *path);         /* character load from a file */
extern void func_00186508(Viewer *v);                           /* draw the slots */
void func_00186BD8(void *data, int size);
void func_001884A8(int win, Viewer *c, int slot);
void func_00188950(Viewer *c);
extern Viewer *D_00323DB0;                                      /* the running viewer */
extern int func_00127308(HHObject *self);                       /* interpolation step */
extern void func_00106D80(int a, int b, int c, int d);
extern int func_001BE594(const char *a, const char *b);         /* strcmp */
extern void func_0014C868(int win);                             /* window show */
extern void func_0014C8C0(int win);                             /* window hide */
extern void func_001855A0(Viewer *v);                           /* viewer create */
extern void func_00185728(Viewer *v);                           /* viewer delete */
extern void func_00185E90(Viewer *c, const char *name);         /* character load */
extern void func_001860C8(Viewer *c);                           /* character unload */
extern int func_001863D0(Viewer *c);
extern int func_00186418(Viewer *c);
void func_00186CE8(Viewer *c);
void func_00186E80(Viewer *c);
void func_00186F40(Viewer *c);
func_00187050(Viewer *c);
void func_001870C0(Viewer *c);
int func_001870C8(Viewer *c);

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

/* The character viewer's debug mode: sixteen character slots. With the select button (0x40)
 * held, left/right pick a slot and circle jumps to the next loaded one. A character sent over
 * the host link replaces the current slot. */
void func_00186768(void)
{
    Viewer v[16];
    Viewer *cur;
    int host, slot, pad, trig, win, changed, found, i, k, sel;

    if (D_001D3914 == 3 || D_001D3914 == 5)
        host = 0;
    else
        host = 1;
    D_001D8140 = 1;
    hhTaskTrans();
    func_001855A0(v);
    for (i = 1; i < 16; i++)
        func_001857A0(v, &v[i]);
    D_00323DA8 = v;
    cur = v;
    func_001858E8(v);
    slot = 0;
    func_00106D80(0, 0x800, 0x20, 0x40);
    if (host)
        func_00144188(func_00186BD8);
    D_00323DB0 = v;
    v[0].i130 = 0;
    hhFileArchiveLoad("chara/kage.har");
    v[0].loaded = 0;
    D_001D7DA8 = 0;
    if (D_001D3914 != 0 && D_001D3914 != 2 && D_001D3914 != 1) {
        if (D_001D3914 == 3) {
            const char *names[] = {
                "dev/shinji00.har", "dev/asuka00.har", "dev/rei00.har", "dev/misato00.har",
                "dev/gendo01.har", "dev/rituko01.har", "dev/penpen00.har", "dev/aoba01.har", NULL,
            };

            do {
                sel = func_0015B610(names, 10, 10);
            } while (sel < 0);
            func_00185EE8(cur, names[sel]);
        } else {
            func_00185EE8(v, "dev/asuka00.har");
        }
    }
    func_00189190(cur, 0x80, 0x80, 0x80);
    func_00188950(cur);
    func_00185BF8(cur, 0);
    for (;;) {
        win = func_0014C5D0(20, 20, 6, 3, -1);
        for (;;) {
            func_00186BF8(cur);
            func_001884A8(win, cur, slot);
            pad = func_0012A390(0);
            trig = func_0012A358(0);
            if (cur->loaded && !(pad & 0x40)) {
                func_00186F40(cur);
                func_00186CE8(cur);
                func_00186E80(cur);
                func_00187050(cur);
                func_00187000(cur);
            }
            func_00186508(v);
            func_0014C8C0(win);
            func_001870C8(cur);
            func_0014C868(win);
            if (cur->i130)
                break;
            if (D_001D3914 == 2) {
                if (PAD_TRG & 0x400)
                    D_001D8140 = !D_001D8140;
                if (D_001D8140)
                    func_001137C8(1, 25, "Spline");
                else
                    func_001137C8(1, 25, "Liner");
            }
            func_001137C8(1, 26, cur->motionName);
            cur->count++;
            if (pad & 0x40) {
                changed = 0;
                if (trig & 0x2000) {
                    slot++;
                    changed = 1;
                    if (slot >= 16)
                        slot = 0;
                }
                if (trig & 0x8000) {
                    slot--;
                    changed = 1;
                    if (slot < 0)
                        slot = 15;
                }
                if (trig & 0x100) {
                    found = -1;
                    for (i = 1; i < 16; i++) {
                        k = (slot + i) % 16;
                        if (v[k].loaded) {
                            found = k;
                            break;
                        }
                    }
                    if (found >= 0) {
                        func_001860C8(cur);
                        slot = found;
                        changed = 1;
                    }
                }
                if (changed) {
                    cur = &v[slot];
                    func_001858E8(cur);
                    D_00323DB0 = cur;
                }
            }
            hhTaskTrans();
        }
        cur->i130 = 0;
        func_0014C610(win);
        func_001860C8(cur);
        hhTaskSleep(60);
        func_00185E90(cur, NULL);
    }
}

/* Host link callback: a character file arrived. */
void func_00186BD8(void *data, int size)
{
    D_00323DB0->harData = data;
    D_00323DB0->harSize = size;
    D_00323DB0->i130 = 1;
}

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

void func_001870C0(Viewer *c) {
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
    sceVu0Normalize(dir, raw);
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

/* The info window: slot, frame and motion. */
void func_001884A8(int win, Viewer *c, int slot)
{
    int n;

    GM_NO_SIBCALL(n);

    func_0014C760(win);
    func_0014C6B0(win, "スロット：%2d\n", slot);
    if (c->loaded) {
        if (c->i30 && c->i34 > 0) {
            n = func_00127308(c->model);
            if (n) {
                ViewSeq *seq = &c->seq[c->i38];
                int t = n * seq->rate / 65536;

                func_0014C6B0(win, "Inter :%5d", t);
            } else
                func_0014C6B0(win, "Frame :%5d", func_001272F0(c->model) / 65536);
            func_0014C6B0(win, "\nMotion:%2dx%2d", c->motionNo, c->i3C);
        } else {
            func_0014C6B0(win, "Frame :%5d\nMotion:%2d/%2d", func_001272F0(c->model) / 65536,
                          c->motionNo, c->motionCount);
        }
    }
}


/* A debug print compiled out of the release build; its strings stay in rodata. */
static inline void view_dprint(const char *fmt) {}

/* The character viewer: shows chara/NAME.har until "end" is picked from the menu. */
void func_00188600(const char *name)
{
    sceVu0FVECTOR pos = { 0.0f, -5.0f, -12.0f, 0.0f };
    sceVu0FVECTOR dir;
    Viewer v;
    int win, frame;

    func_001855A0(&v);
    func_00106D80(0, 0x800, 0x20, 0x40);
    D_00323DB0 = &v;
    v.i130 = 0;
    v.use[0] = 1;
    v.use[1] = 0;
    v.use[2] = 1;
    v.use[3] = 1;
    dir[0] = -0.49843f;
    dir[1] = -0.50562f;
    dir[2] = -0.70421f;
    hhLightDirectionSet(v.light[0], dir);
    dir[0] = -0.21566f;
    dir[1] = 0.10429f;
    dir[2] = -0.97088f;
    hhLightDirectionSet(v.light[1], dir);
    dir[0] = -0.73172f;
    dir[1] = 0.62752f;
    dir[2] = 0.26608f;
    hhLightDirectionSet(v.light[2], dir);
    v.color[0].v[2] = v.color[0].v[1] = v.color[0].v[0] = 0.45f;
    v.color[1].v[2] = v.color[1].v[1] = v.color[1].v[0] = 0.1f;
    v.color[2].v[0] = 0.0f;
    v.color[2].v[1] = 0.15f;
    v.color[2].v[2] = 0.25f;
    v.color[3].v[0] = func_001BE594(name, "eva00") ? 0.07f : 0.19f;
    v.color[3].v[1] = func_001BE594(name, "eva00") ? 0.1f : 0.13f;
    v.color[3].v[2] = func_001BE594(name, "eva00") ? 0.23f : 0.16f;
    func_00185930(&v);
    func_00189190(&v, 0x20, 0x20, 0x20);
    func_00185E90(&v, name);
    view_pos_set(v.base, (ViewVec *)pos);
    win = func_0014C5D0(20, 20, 6, 2, -1);
    for (;;) {
        func_0014C760(win);
        frame = func_001863D0(&v);
        func_0014C6B0(win, "Frame: %5d\nMtn  : %5d\n", frame, func_00186418(&v));
        func_0012A358(0);
        func_00186F40(&v);
        func_00186CE8(&v);
        func_00186E80(&v);
        func_00187050(&v);
        func_001870C0(&v);
        func_0014C8C0(win);
        if (func_001870C8(&v))
            break;
        func_0014C868(win);
        v.count++;
        hhTaskTrans();
    }
    view_dprint("\n");
    func_0014C610(win);
    func_001860C8(&v);
    func_00185728(&v);
}

/* Preset: three white-ish lights from the front and an ambient light. */
void func_00188950(Viewer *c)
{
    float dir[4];

    dir[0] = 0.81460f;
    dir[1] = -0.33172f;
    dir[2] = -0.47581f;
    hhLightDirectionSet(c->light[0], dir);
    dir[0] = -0.93648f;
    dir[1] = -0.15667f;
    dir[2] = -0.31377f;
    hhLightDirectionSet(c->light[1], dir);
    dir[0] = 0.70877f;
    dir[1] = -0.34419f;
    dir[2] = -0.61578f;
    hhLightDirectionSet(c->light[2], dir);
    c->color[0].v[0] = 0.2f;
    c->color[0].v[1] = 0.2f;
    c->color[0].v[2] = 0.2f;
    c->color[1].v[0] = 0.2f;
    c->color[1].v[1] = 0.2f;
    c->color[1].v[2] = 0.2f;
    c->color[2].v[0] = 0.4f;
    c->color[2].v[1] = 0.4f;
    c->color[2].v[2] = 0.4f;
    c->color[3].v[0] = 0.7f;
    c->color[3].v[1] = 0.7f;
    c->color[3].v[2] = 0.7f;
    c->use[0] = 1;
    c->use[1] = 1;
    c->use[2] = 1;
    c->use[3] = 1;
    func_00185930(c);
}

/* The rectangle template below is 8-aligned; the C version of func_00188A98 aligns it itself. */
#ifndef NON_MATCHING
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.align 3\n# EVA2-ASM-END\n");
#endif
INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212168);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212170);

#ifdef NON_MATCHING /* the original also hoists the format string's %hi out of the loop (into s6); ours stays "not desirable" to loop.c */
/* Free camera: the pad moves and turns it until L1/R1 (0x600); START-like 0x100 resets it. */
void func_00188A98(Viewer *c)
{
    ViewVecA pos;
    int rot[4];
    HHObject *cam, *text, *bg;
    int pad, ang, move;

    func_001BD148(&pos, 0, sizeof(pos));
    pos.v[1] = 1.0f;
    func_001BD148(rot, 0, sizeof(rot));
    cam = c->camera;
    {
    short rect[4] = { 0, 0, 200, 40 };

    pos = *(ViewVecA *)cam->pos;
    func_001218B0(cam, rot);
    func_00112DA0(cam, NULL);
    text = func_00132968(func_00113968(), 25, 2, 10);
    text->pos[0] = 300.0f;
    text->pos[1] = 20.0f;
    text->flags |= 0x440000;
    func_00132BC8(text, -1);
    func_001213D8(text, 1);
    bg = hhPrimCreate(11);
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
            pos.v[2] += func_001B5010(view_ang2rad(rot[1] + ang)) * 0.05f;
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
            static const ViewVecA home = { { 0.0f, 0.0f, 3.0f, 1.0f } };

            pos = home;
            rot[1] = 0x8000;
            rot[0] = 0;
            rot[2] = 0;
        }
        view_pos_set(cam, (ViewVec *)&pos);
        hhObjectEulerSet(cam, rot[0], rot[1], rot[2]);
        hhTextCls(text);
        hhTextPrintf(text, "Pos (%5d,%5d,%5d)\nRot (%5d,%5d,%5d)\n",
                     (int)-func_001B5110(-(pos.v[0] * 100.0f)),
                     (int)-func_001B5110(-(pos.v[1] * 100.0f)),
                     (int)-func_001B5110(-(pos.v[2] * 100.0f)),
                     (unsigned short)rot[0] * 360 / 65536,
                     (unsigned short)rot[1] * 360 / 65536,
                     (unsigned short)rot[2] * 360 / 65536);
        hhTaskTrans();
    }
    hhObjectDestroy(text);
    hhObjectDestroy(bg);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188A98);
#endif

/* Toggles a guide grid over the screen. */
void func_00188F68(Viewer *c)
{
    unsigned int col;
    int i;

    if (D_00323DAC == NULL) {
        D_00323DAC = hhPrimCreate(1);
        func_0012B7A0(D_00323DAC);
        for (i = 0; i < 0x200; i += 20) {
            col = 0x20FF0000;
            if (i % 100 == 0)
                col = 0x40FF0000;
            hhPrimAddFLine(D_00323DAC, i, 0, i, 0x1C0, col);
        }
        for (i = 0; i < 0x1E0; i += 20) {
            col = 0x20FF0000;
            if (i % 100 == 0)
                col = 0x40FF0000;
            hhPrimAddFLine(D_00323DAC, 0, i, 0x200, i, col);
        }
        hhPrimAddFLine(D_00323DAC, 0, 0xE0, 0x200, 0xE0, 0x400000FF);
        hhPrimAddFLine(D_00323DAC, 0x100, 0, 0x100, 0x1C0, 0x400000FF);
        hhPrimAddFLine(D_00323DAC, 0x10, 0x10, 0x10, 0x1B0, 0x400000FF);
        hhPrimAddFLine(D_00323DAC, 0x10, 0x1B0, 0x1F0, 0x1B0, 0x400000FF);
        hhPrimAddFLine(D_00323DAC, 0x1F0, 0x1B0, 0x1F0, 0x10, 0x400000FF);
        hhPrimAddFLine(D_00323DAC, 0x1F0, 0x10, 0x10, 0x10, 0x400000FF);
        func_0012B4A8(D_00323DAC);
        func_001213D8(D_00323DAC, 1);
    } else {
        hhObjectDestroy(D_00323DAC);
        D_00323DAC = NULL;
    }
}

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
