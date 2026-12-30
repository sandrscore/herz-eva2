#include "common.h"
#include "hahig/hhobject.h"
#include "prog.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

/* The Jet Alone chase: EVA-01 runs after JA on a scrolling map until it catches up, runs out of
 * power or JA escapes. Positions are in 1/256 dots; y falls as both run up the map. */

#define PI 3.1415926f

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define MAP_LEFT 0x1400
#define MAP_RIGHT 0x1EC00
#define POWER_MAX 4200                      /* frames of internal battery */

enum { JA_STOPPED = 6, JA_ESCAPED = 18 };
enum { DIR_LEFT = 1, DIR_RIGHT = 2 };

typedef struct HHFontSet HHFontSet;
typedef struct HHTex HHTex;
typedef struct HHMaterial HHMaterial;

typedef struct Runner {
    HHObject *obj;
    int x, y;
} Runner;

/* The arrow that turns around EVA-01 and points at JA. */
typedef struct Guide {
    HHObject *base;
    HHObject *arrow;
    Runner *from, *to;
} Guide;

/* Battery time: minutes and seconds, and small hundredths. */
typedef struct PowerPanel {
    HHObject *base;
    HHObject *num;                          /* +0x04 */
    HHObject *num2;                         /* +0x08 */
    HHFontSet *font;                        /* +0x0C */
    HHTex *tex;                             /* +0x10 */
    int x, y;                               /* +0x14 */
} PowerPanel;

/* Distance to JA. */
typedef struct DistPanel {
    HHObject *base;
    HHObject *num;                          /* +0x04 */
    HHFontSet *font;                        /* +0x08 */
    HHTex *tex;                             /* +0x0C */
    int x, y;                               /* +0x10 */
    int on;                                 /* +0x18 */
} DistPanel;

typedef struct Status {
    HHObject *base;
    int unk4;
    HHFontSet *font;                        /* +0x08 */
    HHTex *tex;                             /* +0x0C */
} Status;

/* The battle screen's frame at the top and the bottom. */
typedef struct Side {
    HHObject *frame;
    Status st;                              /* +0x04 */
} Side;

typedef struct Event {
    int type;                               /* +0x00 */
    int id;                                 /* +0x04 */
    int unk8;
    void *msg;                              /* +0x0C */
    int sub;                                /* +0x10 */
    int unk14[24];
} Event;

typedef struct EvRes {
    int v[7];
} EvRes;

typedef struct UnitData {
    int stamina;                            /* +0x00 */
    float hayflick;                         /* +0x04 */
} UnitData;

extern Runner ja_eva;
extern Guide ja_guide;
extern Runner ja_ja;
extern int ja_timer;                                            /* frames to JA's next turn */
extern int ja_dir;
extern Runner *ja_center;                                       /* the camera follows it */
extern PowerPanel ja_power;
extern DistPanel ja_dist;
extern Side ja_side[2];
extern HHObject *ja_map[8];                                     /* two columns of four tiles */

extern unsigned short D_00215804[];                             /* pad: trigger */

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern float func_001B5378(float y, float x);                   /* atan2f */
extern float sqrtf(float x);
extern int abs(int x);
extern void func_001063F8(short cfg);                           /* pad configuration */
extern int func_0010CC00(int n);                                /* random number below n */
extern void func_0010F818(int blk);
extern void func_0010FA30(void);
extern int func_0010FEE0(int se);                               /* stop a sound */
extern int hhFileArchiveLoad(const char *name);
extern void func_00114F88(int arc);
extern void func_00116708(HHFontSet *font);                     /* free */
extern HHFontSet *func_00116920(void);
extern void func_00116FB8(HHFontSet *font, const char *name);
extern void hhObjectEulerSet(HHObject *self, int x, int y, int z);
extern void hhObjectGroupMasterSet(HHObject *self, HHObject *master);
extern void func_001229B8(HHObject *self, int mask, int f);
extern void func_00123280(HHObject *self, int on);
extern int func_00127560(HHObject *self, const char *name);     /* motion */
extern void func_00127648(HHObject *self);
extern int func_0012A3C8(int port, int which);                  /* stick magnitude */
extern int func_0012A3F8(int port, int which);                  /* stick angle */
extern int func_0012A5B0(int port, int act, int value);         /* vibration */
extern HHObject *func_0012FB68(int prio);                       /* sprite */
extern void func_0012FBE8(HHObject *self, const char *tex, int b);
extern void func_0012FBB8(HHObject *self, int n);
extern void func_0012FA80(HHObject *self, int u, int v);        /* its centre */
extern int func_00130728(HHTex *t);
extern HHTex *func_00130BF8(const char *name, int i24);
extern HHObject *func_00132968(HHFontSet *font, int cols, int rows, int prio);  /* text */
extern void hhTextPrintf(HHObject *self, const char *fmt, ...);
extern void func_00133F68(HHMaterial *m, int uvset);
extern void func_00134048(HHMaterial *m, short *uv);
extern void func_001340A8(HHMaterial *m, const char *name, int b);
extern void hhPrimAddGRect(HHObject *self, short *rect, int *col);
extern void hhPrimAddTRect(HHObject *self, int uvset, short *rect, unsigned int col);
extern void func_00138318(int id, int lev);                     /* fade level */
extern void func_001386E0(int id);                              /* wait for a fade */
extern void hhFadeStart(int id, int lev, int time);
extern int func_001509E0(const char *name);                     /* open an archive */
extern void func_00150A50(int har);
extern int func_00152BC8(int id);                               /* a character's value */
extern void func_00152ED8(int cid);
extern int func_001579A8(int cid, unsigned int time, unsigned char sub, int who, int what,
                         unsigned short tag, unsigned char kind, int power);    /* a memory */
extern UnitData *func_0015CDC8(int uid);
extern int func_0015D150(int uid);
extern int func_0015D170(int uid);
extern void func_00161CF8(int face, const char *s);             /* message */
extern void func_00162480(int person, int a, int b, int c, const char *fmt, int who, int voice);
extern int func_00164CA0(int id);                               /* event flag */
extern void func_00169B08(int id, int time, int from, int to);
extern int func_0016FDE8(Event *ev, EvRes *res);                /* run an event */
extern void func_0017ABA0(void);
extern void func_0017AC88(void);
extern int func_0017C2B8(void);                                 /* option screen */
extern int func_0017C548(int type);                             /* option setting */
extern void func_00181C38(void);
extern void func_mini_01F00048(void);

void func_mini_01F004F8(void);
void func_mini_01F005E8(int result);
void func_mini_01F00720(void);
int func_mini_01F00758(void);
void func_mini_01F008E0(void);
void func_mini_01F00910(void);
void func_mini_01F00B20(void);
void func_mini_01F00BF0(void);
int func_mini_01F00D48(int which, int *ang, float *mag);
int func_mini_01F00DF0(void);
void func_mini_01F00ED0(int *x, int *y);
void func_mini_01F00F40(Runner *r, int dx, int dy);
void func_mini_01F00FA0(Runner *r, int x, int y);
void func_mini_01F00FB0(Runner *r, int on);
void func_mini_01F00FC8(Runner *r, int eva);
void func_mini_01F010B0(Runner *r);
void func_mini_01F010C8(void);
void func_mini_01F01188(void);
void func_mini_01F011A8(Runner *from, Runner *to);
void func_mini_01F011F0(void);
void func_mini_01F012C0(int on);
void func_mini_01F017A8(int *w);
void func_mini_01F018B8(void);
void func_mini_01F01908(void);
void func_mini_01F01948(int on);
void func_mini_01F019A8(void);
void func_mini_01F01B20(void);
void func_mini_01F01B58(int power);
void func_mini_01F01C48(int on);
void func_mini_01F01C68(void);
void func_mini_01F01D78(void);
void func_mini_01F01DB0(int dist);
void func_mini_01F01E00(int on);
HHObject *func_mini_01F01E20(HHObject *parent, int prio, const char *name, int uvset, int x, int y);
HHObject *func_mini_01F01EB0(HHObject *parent, int prio, int x, int y);
void func_mini_01F01F38(HHObject *obj, HHObject *parent);
HHFontSet *func_mini_01F01F70(const char *name);
HHObject *func_mini_01F01FB0(int prio, const char *name, int uvset);
HHObject *func_mini_01F02008(int prio, const char *name);
void func_mini_01F02060(HHObject *prim, int uvset, unsigned int col);
void func_mini_01F021B8(int y, float scale);
void func_mini_01F02290(int on);
void func_mini_01F022E8(void);
void func_mini_01F02368(void);
int func_mini_01F023B0(void);

/* A 16-bit angle in radians. */
static inline float ja_ang2rad(int a)
{
    return (float)(((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}

static __inline__ void ja_pos_set(HHObject *obj, float x, float y)
{
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->flags |= 0x440000;
}

static __inline__ void ja_pos_seti(HHObject *obj, int x, int y)
{
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->flags |= 0x440000;
}

static __inline__ void ja_scale_set(HHObject *obj, float s)
{
    obj->scale[0] = obj->scale[1] = obj->scale[2] = s;
    obj->flags |= 0x440000;
    obj->flags = (obj->flags & ~0x200000) | 0x200000;
}

int func_mini_01F00118(void)
{
    int x = 0, y = 0;
    int time = 4200;
    int result = JA_ESCAPED;
    int power, har, arc, no, dist;

    power = func_mini_01F023B0();
    func_0017ABA0();
    har = func_001509E0("game/ja.har");
    func_00110600(4);
    arc = hhFileArchiveLoad("sound/btlse09.har");
    func_0010F818(12);
    func_00114F88(arc);
    func_0017AC88();
    func_00169BB0(4);
    func_00152ED8(1);
    func_001063F8(0);
    func_mini_01F022E8();
    func_mini_01F018B8();
    func_mini_01F01C68();
    func_mini_01F010C8();
    func_mini_01F019A8();
    func_mini_01F01B58(power);
    func_mini_01F00FC8(&ja_eva, 1);
    func_mini_01F00FA0(&ja_eva, 0x10000, 0);
    func_mini_01F00FC8(&ja_ja, 0);
    func_mini_01F00FA0(&ja_ja, 0x10000, -0x14800);
    ja_center = &ja_eva;
    func_mini_01F00ED0(&x, &y);
    func_mini_01F00DF0();
    func_mini_01F021B8(y, 1.0f);
    func_00110780();
    func_00169BE0("mgJA_shinji", 4, 48);
    func_mini_01F008E0();
    func_mini_01F011A8(&ja_eva, &ja_ja);
    ja_dir = func_0010CC00(2) ? DIR_LEFT : DIR_RIGHT;
    ja_timer = func_0010CC00(15) + 5;
    while (time-- != 0) {
        if (power != -1)
            power--;
        func_mini_01F00BF0();
        func_mini_01F00910();
        func_mini_01F00B20();
        func_mini_01F01B58(power);
        func_mini_01F011F0();
        func_mini_01F00ED0(&x, &y);
        func_mini_01F021B8(y, 1.0f);
        dist = func_mini_01F00DF0();
        if (power == 0)
            break;
        func_mini_01F004F8();
        hhTaskTrans();
        if (dist == 0) {
            result = JA_STOPPED;
            break;
        }
    }
    if (result == JA_STOPPED) {
#ifdef EVA2_DESKTOP
        desktop_notice(NOTICE_DEED, DEED_JET_ALONE);
#endif
        no = func_0014B898("f013_13a", 0x4000, 0x4000, 0x31);
        func_0010FBB0(0x105D);
        func_0010FBB0(0x105E);
        func_00138318(0x30, 0xFF);
        func_0014B410(no);
        hhFadeStart(0x30, 0, 16);
        if (func_0017C548(2) == 0) {
            func_0012A5B0(0, 1, 0xFF);
            func_001386E0(0x30);
            func_0012A5B0(0, 1, 0);
        } else {
            func_001386E0(0x30);
        }
        hhTaskSleep(60);
        func_00110A88(30);
        func_00110708();
        func_00169C48(4, 48);
        func_0014B988(no);
    } else {
        if (power == 0)
            func_mini_01F00720();
        func_00110A88(30);
        func_00110708();
        no = func_mini_01F00758();
        func_00169C48(4, 48);
        func_0014B988(no);
        func_00169BC8(0x34);
        hhTaskSleep(180);
    }
    func_mini_01F01188();
    func_mini_01F010B0(&ja_eva);
    func_mini_01F010B0(&ja_ja);
    func_mini_01F01D78();
    func_mini_01F01B20();
    func_mini_01F01908();
    func_mini_01F02368();
    func_00150A50(har);
    func_0010FA30();
    func_00169BC8(4);
    func_mini_01F005E8(result);
    return 2;
}

/* Start or select: hide the game and open the option screen. */
void func_mini_01F004F8(void)
{
    if (D_00215804[0] & 0x900) {
        func_mini_01F01C48(0);
        func_mini_01F01948(0);
        func_mini_01F01E00(0);
        func_mini_01F02290(0);
        func_mini_01F00FB0(&ja_eva, 0);
        func_mini_01F00FB0(&ja_ja, 0);
        func_mini_01F012C0(0);
        func_001063F8(9);
        func_0017C2B8();
        func_001063F8(0);
        func_mini_01F012C0(1);
        func_mini_01F00FB0(&ja_eva, 1);
        func_mini_01F00FB0(&ja_ja, 1);
        func_mini_01F02290(1);
        func_mini_01F01948(1);
        func_mini_01F01C48(1);
        func_mini_01F01E00(1);
    }
}

/* Shinji and Misato remember how it went; then the closing event. */
void func_mini_01F005E8(int result)
{
    Event ev;
    EvRes res;
    char msg[0x4C];

    if (result == JA_STOPPED) {
#ifdef EVA2_DESKTOP
        notice_enemy(30);
#endif
        func_001579A8(1, -1, 0x1F, 2, 16, 0, 9, 500);
        func_001579A8(4, -1, 0x1F, 16, 2, 0, 18, 500);
    } else {
        func_001579A8(1, -1, 0x1F, 2, 16, 0, 53, 500);
        func_001579A8(4, -1, 0x1F, 16, 2, 0, 53, 500);
    }
    func_001BD148(&ev, 0, sizeof(ev));
    func_001BD148(&res, 0, sizeof(res));
    func_001BD148(msg, 0, sizeof(msg));
    ev.type = 5;
    ev.id = 13;
    ev.msg = msg;
    ev.sub = result;
    func_0016FDE8(&ev, &res);
    func_00181C38();
    func_mini_01F00048();
}

void func_mini_01F00720(void)
{
    func_00162480(18, 18, 0, 0, "エヴァ初号機の予備電源終了。\n活動限界です。\n", -1, 0x6E40);
}

/* JA gets away: two pairs of pictures, flickering. */
int func_mini_01F00758(void)
{
    int spr[4];
    char name[64];
    signed char order[8] = {0, 1, 0, 1, 2, 3, 2, 3};
    int i, n, cur, se;

    for (i = 0; i < 4; i++) {
        func_001BE248(name, "f013_11%c", 'a' + i);
        spr[i] = func_0014B898(name, 0x4000, 0x4000, 0x33);
    }
    se = func_0010FBB0(0x8041);
    i = 0;
    cur = order[i++];
    func_0014B410(spr[cur]);
    func_00169B08(0x34, 8, 0, 0x80);
    func_0014B738(spr[cur], 8);
    i = 1;
    for (n = 2; n >= 0; n--) {
        for (; i < 8; i++) {
            if (cur != -1)
                func_0014B458(spr[cur]);
            cur = order[i];
            func_0014B410(spr[cur]);
            hhTaskSleep(8);
        }
        i = 0;
    }
    func_0010FEE0(se);
    for (i = 0; i < 4; i++)
        if (cur != i)
            func_0014B988(spr[i]);
    return spr[cur];
}

void func_mini_01F008E0(void)
{
    func_00161CF8(0, "暴走しているΘΑに\n内蔵電源が切れる前に\n追いついて下さい。");
    func_00161CF8(0, "ΘΑは矢印の方向にいます。\n暴走するΘΑを正面にとらえるほど\n早く追いつくことができます。");
}

const char *D_mini_01F02480[3] = {"前", "左", "右"};            /* names of the directions, unused */

/* JA picks a direction: away from EVA-01 when it is near, off the map's edges otherwise. */
void func_mini_01F00910(void)
{
    int d = ja_eva.x - ja_ja.x;
    int left = ja_ja.x - MAP_LEFT;
    int right = MAP_RIGHT - ja_ja.x;

    if (ja_timer <= 0) {
        if (ABS(d) >= 0xAA00) {
            ja_timer = func_0010CC00(15) + 5;
            switch (func_0010CC00(5)) {
            case 0:
                ja_dir = DIR_LEFT;
                break;
            case 1:
                ja_dir = DIR_RIGHT;
                break;
            default:
                ja_timer = func_0010CC00(15) + 60;
                if (ja_ja.x >= 0x10000)
                    ja_dir = DIR_LEFT;
                else
                    ja_dir = DIR_RIGHT;
                break;
            }
        } else {
            ja_timer = func_0010CC00(15) + 30;
            if (d > -0x4600 && d < 0x4600) {
                ja_timer = func_0010CC00(35) + 20;
                if (right - left <= -0x5000 || right - left >= 0x5000) {
                    if (left >= right * 3 / 2)
                        ja_dir = DIR_LEFT;
                    else if (right > left * 3 / 2)
                        ja_dir = DIR_RIGHT;
                    else
                        ja_dir = func_0010CC00(2) ? DIR_LEFT : DIR_RIGHT;
                }
            } else if (d >= 0) {
                ja_dir = DIR_LEFT;
                if (left < 0x3700)
                    ja_dir = DIR_RIGHT;
            } else {
                ja_dir = DIR_RIGHT;
                if (right < 0x3700)
                    ja_dir = DIR_LEFT;
            }
        }
    }
    ja_timer--;
}

/* JA moves; it runs faster the less EVA-01 faces it. */
void func_mini_01F00B20(void)
{
    int d = abs(ja_eva.x - ja_ja.x);
    int step = 0x333;

    switch (ja_dir) {
    case DIR_LEFT:
        ja_ja.x -= 0x111;
        break;
    case DIR_RIGHT:
        ja_ja.x += 0x111;
        break;
    }
    if (ja_ja.x < MAP_LEFT)
        ja_ja.x = MAP_LEFT;
    if (ja_ja.x >= MAP_RIGHT)
        ja_ja.x = MAP_RIGHT;
    step += d * 640 / (MAP_RIGHT - MAP_LEFT);
    ja_ja.y -= step;
}

/* EVA-01 moves with either stick. */
void func_mini_01F00BF0(void)
{
    int ang;
    float mag, c, s;

    if (func_mini_01F00D48(0, &ang, &mag) || func_mini_01F00D48(1, &ang, &mag)) {
        c = cosf(ja_ang2rad(ang));
        ja_eva.x += mag * 1024.0f * 0.5f * c;
        s = func_001B51E8(ja_ang2rad(ang));
        ja_eva.y += mag * 1024.0f * s;
        if (ja_eva.x < MAP_LEFT)
            ja_eva.x = MAP_LEFT;
        if (ja_eva.x >= MAP_RIGHT)
            ja_eva.x = MAP_RIGHT;
    }
}

/* A stick's angle and tilt (0 to 1), if it is tilted enough. */
int func_mini_01F00D48(int which, int *ang, float *mag)
{
    int m = func_0012A3C8(0, which);

    if (m < 50)
        return 0;
    if (m > 0x80)
        m = 0x80;
    *ang = func_0012A3F8(0, which);
    *mag = (m - 50) / 78.0f;
    return 1;
}

/* Distance left to JA, also on the panel. */
int func_mini_01F00DF0(void)
{
    float dx = ja_ja.x - ja_eva.x;
    float dy = ja_ja.y - ja_eva.y;
    float d = sqrtf(dx * dx + dy * dy) - 7168.0f;
    int n;

    if (d < 0.0f)
        d = 0.0f;
    d = (int)(d * 10.0f / 256.0f);
    n = d;
    func_mini_01F01DB0(n);
    return n;
}

void func_mini_01F00ED0(int *x, int *y)
{
    *x = 0;
    *y = 0x12AAA - ja_center->y;
    func_mini_01F00F40(&ja_eva, *x, *y);
    func_mini_01F00F40(&ja_ja, *x, *y);
}

void func_mini_01F00F40(Runner *r, int dx, int dy)
{
    ja_pos_set(r->obj, (r->x + dx) / 256, (r->y + dy) / 256);
}

void func_mini_01F00FA0(Runner *r, int x, int y)
{
    r->x = x;
    r->y = y;
}

void func_mini_01F00FB0(Runner *r, int on)
{
    func_00123280(r->obj, on);
}

void func_mini_01F00FC8(Runner *r, int eva)
{
    HHObject *s;

    if (eva) {
        s = func_0012FB68(0x3F);
        func_0012FBE8(s, "unit", 0);
        func_0012FBB8(s, 3);
        func_00127560(s, "eunit.hmn");
    } else {
        s = func_0012FB68(0x40);
        func_0012FBE8(s, "unit", 0);
        func_0012FBB8(s, 3);
        func_00127560(s, "junit.hmn");
    }
    func_001229B8(s, 2, 2);
    func_0012FA80(s, 16, 20);
    func_00127648(s);
    r->obj = s;
    func_001213D8(s, 1);
}

void func_mini_01F010B0(Runner *r)
{
    hhObjectDestroy(r->obj);
}

void func_mini_01F010C8(void)
{
    ja_guide.from = NULL;
    ja_guide.to = NULL;
    ja_guide.base = hhObjectCreate();
    func_00122A40(ja_guide.base, 0x700);
    ja_pos_set(ja_guide.base, 0.0f, 0.0f);
    ja_guide.arrow = func_0012FB68(0x3F);
    func_0012FBE8(ja_guide.arrow, "guide", 0);
    func_0012FA80(ja_guide.arrow, 16, 20);
    ja_pos_set(ja_guide.arrow, 0.0f, -64.0f);
    func_mini_01F01F38(ja_guide.arrow, ja_guide.base);
}

void func_mini_01F01188(void)
{
    hhObjectDestroy(ja_guide.base);
}

void func_mini_01F011A8(Runner *from, Runner *to)
{
    ja_guide.from = from;
    func_001214E0(ja_guide.base, from->obj);
    ja_guide.to = to;
}

void func_mini_01F011F0(void)
{
    Guide *g = &ja_guide;

    if (g->to != NULL && g->from != NULL) {
        float dy = (float)g->to->y - (float)g->from->y;
        float dx = (float)g->to->x - (float)g->from->x;
        int ang = func_001B5378(dx, -dy) * 32768.0f / PI;

        hhObjectEulerSet(g->base, 0, 0, ang & 0xFFFF);
        func_001213D8(g->base, 1);
    } else {
        func_001213D8(g->base, 0);
    }
}

void func_mini_01F012C0(int on)
{
    func_00123280(ja_guide.base, on);
}

void func_mini_01F012E0(Side *s, int top)
{
    if (top) {
        s->frame = func_mini_01F01FB0(0x36, "b_a00", 0);
        ja_pos_set(s->frame, 0.0f, 0.0f);
        func_mini_01F01E20(s->frame, 0x35, "b_ja", 0, 0, 0);
        func_mini_01F01E20(s->frame, 0x35, "b_f01", 15, 78, 12);
    } else {
        s->frame = func_mini_01F01FB0(0x36, "b_e", 0);
        ja_pos_set(s->frame, 0.0f, 392.0f);
        func_mini_01F01E20(s->frame, 0x35, "b_e01", 0, 340, 0);
    }
    func_001213D8(s->frame, 1);
}

void func_mini_01F013E0(Side *s)
{
    hhObjectDestroy(s->frame);
}

/* The parts of the bar: a colour per corner. */
int D_mini_01F02490[3][4] = {
    {0x201F3E3F, 0x807DFBFC, 0x201F3E3F, 0x807DFBFC},
    {0x2027392A, 0x809FE5A9, 0x2027392A, 0x809FE5A9},
    {0x20182B3E, 0x8062AFF8, 0x20182B3E, 0x8062AFF8},
};

void func_mini_01F013F8(Status *s, int top)
{
    short rect[4];
    int w[3];
    HHObject *prim, *text;
    int i, v;

    rect[0] = 0;
    rect[1] = 0;
    rect[3] = 14;
    if (top) {
        s->base = func_mini_01F01FB0(0x38, "b_status", 1);
        ja_pos_set(s->base, 0.0f, 10.0f);
        func_mini_01F01E20(s->base, 0x3A, "b_stat0", 0, 132, 8);
        func_mini_01F01E20(s->base, 0x38, "b_f02", 0, 408, 4);
        func_mini_01F01E20(s->base, 0x37, "b_f00", 53, 138, 24);
        prim = func_mini_01F01EB0(s->base, 0x39, 156, 8);
        func_0012B458(prim);
        func_0012B7A0(prim);
        rect[2] = rect[0] + 175;
        hhPrimAddGRect(prim, rect, D_mini_01F02490[0]);
        func_0012B4A8(prim);
        s->font = NULL;
        s->tex = NULL;
    } else {
        s->base = func_mini_01F01FB0(0x38, "b_status", 2);
        ja_pos_set(s->base, 0.0f, 392.0f);
        func_mini_01F01E20(s->base, 0x3A, "b_stat1", 0, 166, 7);
        func_mini_01F01E20(s->base, 0x37, "b_f00", 12, 8, 4);
        func_mini_01F01E20(s->base, 0x37, "b_f00", 54, 90, 24);
        func_mini_01F01E20(s->base, 0x37, "b_f00", 57, 143, 24);
        func_mini_01F01E20(s->base, 0x37, "b_f00", 53, 171, 25);
        prim = func_mini_01F01EB0(s->base, 0x39, 190, 6);
        func_mini_01F017A8(w);
        func_0012B458(prim);
        func_0012B7A0(prim);
        for (i = 0; i < 3; i++) {
            rect[2] = rect[0] + w[i];
            hhPrimAddGRect(prim, rect, D_mini_01F02490[i]);
            rect[0] = rect[2];
        }
        func_0012B4A8(prim);
        s->tex = func_00130BF8("b_f00", 0);
        s->font = func_mini_01F01F70("b_f00");
        text = func_00132968(s->font, 3, 1, 0x37);
        func_mini_01F01F38(text, s->base);
        ja_pos_set(text, 123.0f, 6.0f);
        v = func_00152BC8(1);
        if (v > 100)
            v = 100;
        if (v < 15)
            v = 15;
        hhTextPrintf(text, "%l%3d", v);
    }
    func_001213D8(s->base, 1);
}

void func_mini_01F01750(Status *s)
{
    hhObjectDestroy(s->base);
    if (s->font != NULL)
        func_00116708(s->font);
    if (s->tex != NULL)
        func_00130728(s->tex);
}

/* Widths of the bar's three parts: the unit, its bonus and the pilot. */
void func_mini_01F017A8(int *w)
{
    int v[3];
    UnitData *unit = func_0015CDC8(2);
    int hp = func_00152BC8(1);
    int i, total;

    if (func_00164CA0(0xA20))
        hp = hp * 12 / 10;
    if (hp > 100)
        hp = 100;
    if (hp < 15)
        hp = 15;
    v[0] = func_0015D170(2);
    v[1] = func_0015D150(2) * unit->hayflick;
    v[2] = hp;
    total = v[0] + v[1] + 100;
    for (i = 0; i < 3; i++)
        w[i] = v[i] * 175 / total;
}

void func_mini_01F018B8(void)
{
    func_mini_01F012E0(&ja_side[0], 1);
    func_mini_01F012E0(&ja_side[1], 0);
    func_mini_01F013F8(&ja_side[0].st, 1);
    func_mini_01F013F8(&ja_side[1].st, 0);
}

void func_mini_01F01908(void)
{
    func_mini_01F013E0(&ja_side[0]);
    func_mini_01F013E0(&ja_side[1]);
    func_mini_01F01750(&ja_side[0].st);
    func_mini_01F01750(&ja_side[1].st);
}

void func_mini_01F01948(int on)
{
    func_00123280(ja_side[0].frame, on);
    func_00123280(ja_side[0].st.base, on);
    func_00123280(ja_side[1].frame, on);
    func_00123280(ja_side[1].st.base, on);
}

void func_mini_01F019A8(void)
{
    ja_power.x = 360;
    ja_power.y = 320;
    ja_power.tex = func_00130BF8("numpower", 0);
    ja_power.font = func_mini_01F01F70("numpower");
    ja_power.base = func_mini_01F01FB0(0x3E, "power0", 0);
    ja_pos_seti(ja_power.base, ja_power.x, ja_power.y);
    ja_power.num = func_00132968(ja_power.font, 5, 1, 0x3D);
    func_mini_01F01F38(ja_power.num, ja_power.base);
    ja_pos_set(ja_power.num, 50.0f, 20.0f);
    ja_power.num2 = func_00132968(ja_power.font, 2, 1, 0x3D);
    func_mini_01F01F38(ja_power.num2, ja_power.base);
    ja_scale_set(ja_power.num2, 0.5f);
    ja_pos_set(ja_power.num2, 120.0f, 20.0f);
    func_001213D8(ja_power.base, 1);
}

void func_mini_01F01B20(void)
{
    hhObjectDestroy(ja_power.base);
    func_00116708(ja_power.font);
    func_00130728(ja_power.tex);
}

/* Battery display: 4200 frames stand for ten minutes; 8:88 without a limit. */
void func_mini_01F01B58(int power)
{
    PowerPanel *p = &ja_power;
    int m, s, c;

    if (power == -1) {
        m = 8;
        s = 88;
        c = 88;
    } else if (power >= POWER_MAX) {
        m = 9;
        s = 59;
        c = 99;
    } else {
        m = power / 420;
        s = (power - m * 420) / 7;
        c = power % 7 * 100 / 7;
    }
    hhTextPrintf(p->num, "%l%d:%02d", m, s);
    hhTextPrintf(p->num2, "%l%02d", c);
}

void func_mini_01F01C48(int on)
{
    func_00123280(ja_power.base, on);
}

void func_mini_01F01C68(void)
{
    ja_dist.x = 16;
    ja_dist.y = 64;
    ja_dist.tex = func_00130BF8("ja01", 0);
    ja_dist.font = func_mini_01F01F70("ja01");
    ja_dist.base = func_mini_01F01FB0(0x3E, "ja02", 0);
    ja_pos_seti(ja_dist.base, ja_dist.x, ja_dist.y);
    ja_dist.num = func_00132968(ja_dist.font, 5, 1, 0x3D);
    func_mini_01F01F38(ja_dist.num, ja_dist.base);
    ja_pos_set(ja_dist.num, 46.0f, 24.0f);
    func_001213D8(ja_dist.base, 1);
    ja_dist.on = 1;
}

void func_mini_01F01D78(void)
{
    hhObjectDestroy(ja_dist.base);
    func_00116708(ja_dist.font);
    func_00130728(ja_dist.tex);
}

void func_mini_01F01DB0(int dist)
{
    dist = (dist + 3) / 4;
    hhTextPrintf(ja_dist.num, "%l%05d", dist > 99999 ? 99999 : dist);
}

void func_mini_01F01E00(int on)
{
    func_00123280(ja_dist.base, on);
}

/* A picture attached to parent. */
HHObject *func_mini_01F01E20(HHObject *parent, int prio, const char *name, int uvset, int x, int y)
{
    HHObject *prim = func_mini_01F01FB0(prio, name, uvset);

    func_mini_01F01F38(prim, parent);
    ja_pos_set(prim, x, y);
    return prim;
}

/* An empty primitive attached to parent. */
HHObject *func_mini_01F01EB0(HHObject *parent, int prio, int x, int y)
{
    HHObject *prim = hhPrimCreate(prio);

    func_mini_01F01F38(prim, parent);
    ja_pos_set(prim, x, y);
    return prim;
}

void func_mini_01F01F38(HHObject *obj, HHObject *parent)
{
    func_001214E0(obj, parent);
    hhObjectGroupMasterSet(obj, parent);
}

HHFontSet *func_mini_01F01F70(const char *name)
{
    HHFontSet *font = func_00116920();

    func_00116FB8(font, name);
    return font;
}

HHObject *func_mini_01F01FB0(int prio, const char *name, int uvset)
{
    HHObject *prim = func_mini_01F02008(prio, name);

    func_0012B7A0(prim);
    func_mini_01F02060(prim, uvset, 0x80808080);
    func_0012B4A8(prim);
    return prim;
}

HHObject *func_mini_01F02008(int prio, const char *name)
{
    HHObject *prim = hhPrimCreate(prio);

    func_001229B8(prim, 2, 2);
    func_001340A8(*(HHMaterial **)prim->work, name, 0);
    return prim;
}

/* Add the part uvset at its own size. */
void func_mini_01F02060(HHObject *prim, int uvset, unsigned int col)
{
    static short rect[4] = {0, 0, 0, 0};
    HHMaterial *m = *(HHMaterial **)prim->work;
    short uv[4];

    func_00133F68(m, uvset);
    func_00134048(m, uv);
    rect[2] = rect[0] + uv[2];
    rect[3] = rect[1] + uv[3];
    hhPrimAddTRect(prim, uvset, rect, col);
}

/* The same, centred. */
void func_mini_01F020F8(HHObject *prim, int uvset, unsigned int col)
{
    static short rect[4] = {0, 0, 0, 0};
    HHMaterial *m = *(HHMaterial **)prim->work;
    short uv[4];

    func_00133F68(m, uvset);
    func_00134048(m, uv);
    rect[0] = -uv[2] / 2;
    rect[1] = -uv[3] / 2;
    rect[2] = rect[0] + uv[2];
    rect[3] = rect[1] + uv[3];
    hhPrimAddTRect(prim, uvset, rect, col);
}

/* Scroll the map: the two tiles of each row follow each other upwards. */
void func_mini_01F021B8(int y, float scale)
{
    int pos = y / 256 & 0xFFFF;
    int row, k, i, top;

    top = pos % 256;
    k = ~(pos / 256 * 2) & 6;
    for (i = 0; i < 8; i += 2) {
        ja_pos_set(ja_map[k], 0.0f, top - 256);
        ja_pos_set(ja_map[k + 1], 256.0f, top - 256);
        k = (k + 2) % 8;
        top = top + 256.0f;
    }
}

void func_mini_01F02290(int on)
{
    int i;

    for (i = 0; i < 8; i++)
        func_00123280(ja_map[i], on);
}

void func_mini_01F022E8(void)
{
    char name[80];
    int i;

    for (i = 0; i < 8; i++) {
        func_001BE248(name, "ja_map%02d", i);
        ja_map[i] = func_mini_01F01FB0(0x41, name, 0);
        func_001213D8(ja_map[i], 1);
    }
}

void func_mini_01F02368(void)
{
    int i;

    for (i = 0; i < 8; i++)
        hhObjectDestroy(ja_map[i]);
}

/* Battery at the start: none needed with flag 0xA02, doubled by flag 0xA21. */
int func_mini_01F023B0(void)
{
    int power;

    if (func_00164CA0(0xA02))
        power = -1;
    else
        power = func_00164CA0(0xA21) ? POWER_MAX : POWER_MAX / 2;
    return power;
}
