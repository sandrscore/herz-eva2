#include "common.h"
#include "battle.h"
#include "desktop_pointer.h"

#ifdef EVA2_DESKTOP
static BtVunitInfo3 *panel;         /* what is under the map's cursor, while the map is open */
#endif

void func_battle_01F0A978(BtResWork *rw, BtEnv *env)
{
    void *w;
    *(int *) &rw->x0 = 0;
    btFlagOn((char *) &rw->x0, 0);
    rw->x28 = env->xEC;
    rw->xE4 = 0;
    rw->xE0 = env;
    rw->x2C = NULL;
    *(float *) &rw->x30 = 0.0f;
    w = (void *) func_battle_01F55E88(0x17, 1);
    ((void (*)(void *, int)) func_0014CC18)(w, 2);
    func_battle_01F55EE8(w, 0, 0x18, 0x3E);
    rw->x4 = w;
    func_battle_01F0AC90(rw);
    func_battle_01F51910((BtEnv *) ((char *) rw + 8), 0x120, 0xF0);
#ifdef EVA2_DESKTOP
    panel = (BtVunitInfo3 *) ((char *) rw + 8);
#endif
    func_battle_01F0AD60(rw);
    func_battle_01F0AB98(rw, env);
}

void func_battle_01F0AA30(BtUnitWork *uw)
{
#ifdef EVA2_DESKTOP
    panel = NULL;
#endif
    func_battle_01F51A48((BtEnv *) &uw->x8);
    func_battle_01F55ED0(uw->x4);
}

#ifdef EVA2_DESKTOP
#include "desktop_place.h"

extern float (*func_00111B20(HHCamera *self))[4];

/* The PS2's pixel where a point of the map is. */
static int map_pixel(BtEnv *env, const BtPos *at, float *x, float *y)
{
    float (*m)[4] = func_00111B20(env->x10.x8);
    float w = at->x * m[0][3] + at->y * m[1][3] + at->z * m[2][3] + m[3][3];

    if (w <= 0.0f)
        return 0;
    *x = (at->x * m[0][0] + at->y * m[1][0] + at->z * m[2][0] + m[3][0]) / w - 2048.0f + 256.0f;
    *y = (at->x * m[0][1] + at->y * m[1][1] + at->z * m[2][1] + m[3][1]) / w - 2048.0f + 224.0f;
    return 1;
}

/* And the other way, for the ground. Above the horizon it returns 0, and `at` lies opposite. */
static int map_ground(BtEnv *env, float x, float y, BtPos *at)
{
    float (*m)[4] = func_00111B20(env->x10.x8);
    float a, b, c, d, e, f, det;

    x += 2048.0f - 256.0f;
    y += 2048.0f - 224.0f;
    a = m[0][0] - x * m[0][3], b = m[2][0] - x * m[2][3], c = x * m[3][3] - m[3][0];
    d = m[0][1] - y * m[0][3], e = m[2][1] - y * m[2][3], f = y * m[3][3] - m[3][1];
    det = a * e - b * d;
    if (det == 0.0f)
        det = 1e-6f;
    *at = env->xA0->x60;
    at->x = (c * e - b * f) / det;
    at->z = (a * f - c * d) / det;
    return at->x * m[0][3] + at->z * m[2][3] + m[3][3] > 0.0f;
}

/* The Eva goes towards the pointer while the left button is down. */
static int steering;                /* the click that began on the field */

void desktop_steer_frame(void)
{
    desktop_walk(2);
    if (desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448) == 2)
        steering = desktop_click_held();
}

int desktop_steer(BtEnv *env, BtUnit *unit, int *angle, float *push)
{
    enum { NEAR = 10 };             /* on the Eva: no direction */
    int x, y, click = desktop_click_held();
    float at_x, at_y, d;
    BtPos at;

    if (func_battle_01F3E670((BtMapView *) angle, (int) push) != 0)
        return 1;
    if (click == 0 || click != steering || !desktop_pointer(&x, &y) || !map_pixel(env, &unit->x60, &at_x, &at_y)
        || (x - at_x) * (x - at_x) + (y - at_y) * (y - at_y) < NEAR * NEAR)
        return 0;
    if (map_ground(env, x, y, &at))
        func_battle_01F40518(&unit->x60, &at, angle, &d);
    else
        func_battle_01F40518(&at, &unit->x60, angle, &d);
    *push = 1.0f;
    return 1;
}

/* On the map the pointer is the cursor. The view then stays where it is instead of following the
 * cursor, and goes back to it when something else moves that. */
static struct {
    int loose;                      /* 1: the view stays at `centre`, 2: it goes back, still `off` away */
    int seen;                       /* the picture it was last used in */
    BtPos centre, off, put;         /* put: where the pointer left the cursor */
} view;

/* The PS2 has the panel at a fixed place beside the cursor, which is always in the middle there. */
static void panel_follow(BtEnv *env)
{
    enum { X = 0x120, Y = 0xF0, HIGH = 56 };
    float x, y, middle_x, middle_y, wide, at_x = X, at_y = Y;

    if (panel == NULL)
        return;
    if (view.loose && map_pixel(env, &env->xA0->x60, &x, &y) && map_pixel(env, &env->x10.x20, &middle_x, &middle_y)) {
        wide = panel->x14->pos[0] + 47.0f;      /* func_battle_01F51B18: its text is 42 left of the end, the shadow 5 right */
        at_x = (int) (x - middle_x + 2048.5f) - 2048 + X;
        at_y = (int) (y - middle_y + 2048.5f) - 2048 + Y;
        if (at_x + wide > 512 + desktop_margin())
            at_x -= wide + 2 * (X - 256) - 16;  /* on the cursor's other side */
        if (at_y + HIGH > 448)
            at_y -= HIGH + 2 * (Y - 224);
    }
    btObjPosSet(panel->x10, at_x, at_y);
}

int desktop_map_aim(BtEnv *env, BtUnit *mover)
{
    enum { EDGE = 10 };             /* the edges of the picture push the view */
    int x, y, right, down, angle, awake = desktop_pointer(&x, &y);
    float push, most_x = env->x60.x0 * 0.1f - 0.0901f, most_z = env->x60.x4 * 0.1f - 0.0901f;
    BtPos at;

    desktop_hot(HOT_MAP, 0x20, -600, 0, 1712, 448);
    if (func_battle_01F3E670((BtMapView *) &angle, (int) &push) != 0 || desktop_using() != USING_MOUSE)
        return 0;
    if (!awake)                     /* outside the window */
        return view.loose == 1;
    if (view.loose != 1)
        view.centre = env->x10.x20;
    right = (x >= 512 + desktop_margin() - EDGE) - (x < -desktop_margin() + EDGE);
    down = (y >= 448 - EDGE) - (y < EDGE);
    if (right != 0 || down != 0) {  /* as the stick would, with its speed and limits */
        at = mover->x60;
        func_battle_01F36ED8(mover, &view.centre);
        func_battle_01F38118(mover, (int) env, (int) (atan2f(down, right) * 32768.0f / PI) & 0xFFFF, 1.0f);
        view.centre = mover->x60;
        func_battle_01F36ED8(mover, &at);
    }
    if (map_ground(env, x, y, &at)) {
        at.x = at.x < 0.0901f ? 0.0901f : at.x > most_x ? most_x : at.x;
        at.z = at.z < 0.0901f ? 0.0901f : at.z > most_z ? most_z : at.z;
        if (mover->x9C == NULL || !func_battle_01F50F58((void *) mover->x9C, at.x, at.z))
            func_battle_01F36ED8(mover, &at);
    }
    view.put = mover->x60;
    view.loose = 1;
    panel_follow(env);
    return 1;
}

void desktop_map_view(BtEnv *env, BtPos *pos)
{
    if (D_001D3A38 - view.seen > 30)
        view.loose = 0;
    view.seen = D_001D3A38;
    if (view.loose == 1 && (desktop_using() != USING_MOUSE || pos->x != view.put.x || pos->z != view.put.z)) {
        view.off.x = view.centre.x - pos->x, view.off.z = view.centre.z - pos->z;
        view.loose = 2;
    }
    if (view.loose == 2) {
        view.off.x *= 0.85f, view.off.z *= 0.85f;
        if (view.off.x * view.off.x + view.off.z * view.off.z < 0.0001f)
            view.loose = 0;
    }
    panel_follow(env);
    if (view.loose == 1)
        *pos = view.centre;
    else if (view.loose == 2)
        pos->x += view.off.x, pos->z += view.off.z;
}
#endif

void func_battle_01F0AA60(BtResWork *rw, BtEnv *env)
{
    BtPos p;
    int a;
    float f;
    if (func_battle_01F3E770(0x202C) != 0) {
        func_battle_01F0AED0(rw, (int) env);
        return;
    }
    if (func_battle_01F3E770(0x8080) != 0) {
        func_battle_01F0B010(rw, env, 1);
        btFlagOn(&rw->x0, 4);
        return;
    }
    if (func_battle_01F3E770(0x1010) != 0) {
        func_battle_01F0B010(rw, env, 2);
        btFlagOn(&rw->x0, 4);
        return;
    }
    if (MAP_AIM(env, env->xA0)) {
        btFlagOff(&rw->x0, 4);
    } else if (func_battle_01F3E670((BtMapView *) &a, (int) &f) != 0) {
        btFlagOff(&rw->x0, 4);
        func_battle_01F38118(env->xA0, (int) env, a, f);
    } else if (btFlagGet(&rw->x0, 4)) {
        if (rw->x2C != NULL) {
            p = rw->x2C->x60;
            func_battle_01F36ED8(env->xA0, &p);
        }
    }
    func_battle_01F0AB98(rw, env);
    func_battle_01F51D08((void *) ((char *) rw + 8));
}

void func_battle_01F0AB98(BtResWork *rw, BtEnv *env)
{
    BtUnit *u;
    switch (rw->xE4) {
    case 1:
        u = func_battle_01F0F788(env, 1);
        break;
    case 2:
        u = func_battle_01F0F788(env, 2);
        break;
    default:
        goto def;
    }
    if (u == NULL) {
def:
        u = func_battle_01F0F788(env, 0x1F);
    }
    rw->x2C = u;
    if (rw->x30 == (int) u) {
        return;
    }
    rw->x30 = (int) u;
    func_battle_01F0AD60(rw);
    if (env->x0 != 4) {
        func_battle_01F0AC90(rw);
        return;
    }
    func_battle_01F04548((void *) rw, env);
}

void func_battle_01F0AC78(BtUnitWork *uw, int b)
{
    uw->x30 = 0;
    func_battle_01F0AB98(uw, (BtEnv *) b);
}

void func_battle_01F0AC90(BtResWork *rw)
{
    char *ptr;
    BtEnv *env;
    char *ptr2;

    env = rw->xE0;
    if (func_battle_01F0AD28(rw->x2C) != 0) {
        ptr2 = "\026\001詳細情報 \026\002終了";
    } else {
        ptr2 = "\026\002終了";
    }
    if (env->xE4 != 0) {
        ptr = "\026\003エヴァへ \026\004国連軍へ";
    } else {
        ptr = "\026\003エヴァへ";
    }
    func_0014C760(rw->x4);
    func_0014C6B0(rw->x4, "%s %s", ptr2, ptr);
}

int func_battle_01F0AD28(BtUnit *unit)
{
    if (unit != NULL) {
        if (btFlagGet(unit->flag, 3)) {
            return 1;
        }
        if (unit->x4 == 0x16) {
            return 2;
        }
    }
    return 0;
}

void func_battle_01F0AD60(BtResWork *rw)
{
    BtUnit *unit;

    unit = rw->x2C;
    if ((unit == NULL) || !btFlagGet(unit->flag, 17)) {
        func_battle_01F0AE78(rw, 0);
        return;
    }
    func_battle_01F0AE78(rw, 1);
    func_battle_01F51B18(&*(int *) ((char *) rw + 0x8), (BtVunitInfo2 *) unit);
}

void func_battle_01F0ADD0(BtResWork *rw, int b)
{
    if (b != 0) {
        rw->x0 |= 2;
    } else {
        rw->x0 &= ~2;
    }
    func_battle_01F0AE30(rw);
}

void func_battle_01F0AE00(BtResWork *rw, int b)
{
    char n;

    if (b != 0) {
        rw->x0 |= 1;
    } else {
        rw->x0 &= ~0x1;
    }
    func_battle_01F0AE30(rw);
}

void func_battle_01F0AE30(BtResWork *rw)
{
    int n;
    char n2;

    func_battle_01F0AE78(rw, btFlagGet(&rw->x0, 2));
    n2 = rw->x0;
    n = (n2 & 2) && (n2 & 1);
    func_battle_01F55F28(rw->x4, n);
}

void func_battle_01F0AE78(BtResWork *rw, int b)
{
    int n;
    char n2;
    char n3;

    if (b != 0) {
        rw->x0 |= 4;
    } else {
        rw->x0 &= ~0x4;
    }
    n = 0;
    if (b != 0) {
        n2 = rw->x0;
        if (n2 & 2) {
            n = (btBit(n2, 1)) != 0;
        }
    }
    func_battle_01F51A98((BtEnv *) &*(int *) ((char *) rw + 0x8), n);
}

void func_battle_01F0AED0(BtResWork *rw, int b)
{
    int *v = (int *) rw->x2C;
    switch (((int (*)(int *)) func_battle_01F0AD28)(v)) {
    default:
        func_001051D0("btviewer.c", 0x162, "0");
    case 1:
        ((void (*)(int *)) func_battle_01F0AF80)(v);
        func_battle_01F0AC90(rw);
        return;
    case 2:
        ((void (*)(int *)) func_battle_01F0AFC8)(v);
        func_battle_01F0AC90(rw);
    case 0:
        break;
    }
}

void func_battle_01F0AF80(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FC00(env, 0);
    func_battle_01F2D898(unit);
    func_battle_01F0FC00(env, 1);
}

void func_battle_01F0AFC8(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FC00(env, 0);
    func_battle_01F2EB68(unit);
    func_battle_01F0FC00(env, 1);
}

void func_battle_01F0B010(BtResWork *rw, BtEnv *env, int c)
{
    int *l = (int *) ((char *) rw + 0x34);
    BtUnit *u;
    BtUnit *t;
    rw->xE4 = c;
    func_battle_01F0AC78(rw, (int) env);
    func_battle_01F0E078(env, rw->x2C);
    u = env->xA0;
    func_battle_01F45A28((void *) l, env, c);
    if (l[0] != 0) {
        t = func_battle_01F45E30((void *) l, rw->x2C, u);
        if (t != NULL) {
            func_battle_01F55F28(rw->x4, 0);
            func_battle_01F0B0D8(rw, env, t, -1);
            func_battle_01F55F28(rw->x4, 1);
        }
        rw->xE4 = 0;
    }
}

void func_battle_01F0B0D8(BtUnitWork *uw, BtEnv *env, BtUnit *unit, int d)
{
    func_battle_01F0F598((int) env, (int) unit, d, (int) func_battle_01F0AB98, (int) uw);
}
