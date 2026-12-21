#include "common.h"
#include "fmmap.h"
#include "gmgame.h"
#include "fcevent.h"
#include "fm3dpath.h"
#include "spim.h"
#include "hahig/hhmem.h"

extern char D_free_01FA36D0[], D_free_01FA3B00[];
extern char D_free_01FA36D8[];
extern char D_free_01FA3678[], D_free_01FA3688[], D_free_01FA36B8[], D_free_01FA36C0[], D_free_01FA36C8[];
extern int D_free_01F7EE40, D_free_01F7EE44, D_free_01F7EE48;

struct CpHead {
    int total, sum, count, n, pct, x14[3];
};

struct JudgeStats {
    int tried[32], passed[32], count, total;
};

extern char D_free_01FA36F8[], D_free_01FA3AF8[];
extern int D_free_01F81130[];

/* The part of a camera's work that limits its angles. */
struct CameraLimit {
    char pad0[0x1D0];
    unsigned short x, z;
    unsigned short width, depth;    /* +0x1D4 */
};

typedef struct ColorPoint {
    short x, z;
    unsigned char r, g, b, a;
} ColorPoint;

extern int D_free_01F7EE3C;
extern HHObject *D_free_01F7EE34, *D_free_01F7EE38;
#include "dbgmenu.h"

/* The status pages drawn over the game (free_debug_freestatusjob). */

static inline void set_debug_objects(int on)
{
    D_free_01F7EE3C = on;
    if (D_free_01F7EE34)
        func_001213D8(D_free_01F7EE34, on);
    if (D_free_01F7EE38)
        func_001213D8(D_free_01F7EE38, on);
}

void func_free_01F2D438(int on)
{
    set_debug_objects(on);
    return;
}

struct DebugPage {
    int page;
    void (*draw)(void);
};

extern struct DebugPage D_free_01F81090[];

void func_free_01F2D498(HHObject *object, void *work)
{
    func_free_01F2D560();
    if (D_free_01F7EE34) {
        int page = (unsigned)D_free_01F7EE48 % 6;
        int i;
        hhTextCls(D_free_01F7EE34);
        hhTextPrintf(D_free_01F7EE34, "                   %8d <Page %2d/%2d>\n", D_001D3A38, page + 1, 6);
        for (i = 0; i < 20; i++) {
            if (page == D_free_01F81090[i].page) {
                D_free_01F81090[i].draw();
                break;
            }
        }
    }
}

#ifdef NON_MATCHING /* The slid column is computed in a different register. */
static inline void debug_text_place(int x)
{
    int text = x + 20, panel = x + 17;
    D_free_01F7EE34->pos[0] = text;
    D_free_01F7EE34->pos[1] = 90.0f;
    D_free_01F7EE34->flags |= 0x440000;
    if (D_free_01F7EE38) {
        D_free_01F7EE38->pos[0] = panel;
        D_free_01F7EE38->pos[1] = 87.0f;
        D_free_01F7EE38->flags |= 0x440000;
    }
}

void func_free_01F2D560(void)
{
    switch (D_free_01F7EE40) {
    case 0:
        D_free_01F7EE44++;
        debug_text_place(-((5 - D_free_01F7EE44) * 80));
        if (D_free_01F7EE44 >= 5)
            D_free_01F7EE40 = 1;
        break;
    case 1:
        if (func_0012A358(0) & 1) {
            D_free_01F7EE40 = 2;
            D_free_01F7EE44 = 0;
        }
        if (func_0012A358(0) & 2) {
            D_free_01F7EE40 = 4;
            D_free_01F7EE44 = 0;
        }
        break;
    case 2:
        D_free_01F7EE44++;
        debug_text_place(-(D_free_01F7EE44 * 80));
        if (D_free_01F7EE44 >= 5) {
            D_free_01F7EE40 = 3;
            D_free_01F7EE44 = 0;
        }
        break;
    case 4:
        D_free_01F7EE44++;
        debug_text_place(-(D_free_01F7EE44 * 80));
        if (D_free_01F7EE44 >= 5) {
            D_free_01F7EE40 = 5;
            D_free_01F7EE44 = 0;
            D_free_01F7EE48++;
        }
        break;
    case 5:
        D_free_01F7EE44++;
        if (D_free_01F7EE44 >= 3) {
            D_free_01F7EE44 = 0;
            D_free_01F7EE40 = 0;
        }
        break;
    case 3:
        if (func_0012A358(0) & 1) {
            D_free_01F7EE40 = 0;
            D_free_01F7EE44 = 0;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgstat", func_free_01F2D560);
#endif

static inline int to_degrees(int angle)
{
    return (angle & 0xFFFF) * 360 / 65536;
}

void free_debug_freestatusjob_geom(void)
{
    Vec4 pos;
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Geometric Status.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID]MapPoint       Ang\n");
    for (cid = 1; cid <= 16; cid++) {
        int map;
        GeomEnv *env;
        PathState *path;
        fmCharaPosGet(cid, &pos);
        map = func_free_01F4D128(cid);
        _fcAIStateIMArgGet(cid, __FUNCTION__);
        env = func_free_01F30240(cid, __FUNCTION__);
        path = frShellGeomPathenvGet(cid);
        hhTextPrintf(D_free_01F7EE34, "[%2d]%2d(%5d,%5d)%3d:%d,%d:%2d/%2d,%5d,%d\n", cid, map,
              (int)(pos.x * 100.0f), (int)(pos.z * 100.0f), to_degrees(func_free_01F65E18(cid)), env->move.state,
              path->phase, path->point, path->count, path->progress, fmCharaMoveCheck(cid) != 0);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA3678);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA3688);

struct DebugHistory {
    char pad0[0x20];
    unsigned char action[10], count, next;
};

void free_debug_freestatusjob_ai(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3678);
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3688);
    for (cid = 1; cid <= 16; cid++) {
        struct DebugHistory *data = (struct DebugHistory *)func_001596F8(cid);
        int last = data->action[(data->next + 9) % 10];
        AIEnv *env = func_free_01F301E8(cid, __FUNCTION__);
        int action = fcAIStateActionGet(cid);
        const char *state = fcAIStateTrapped(cid) ? D_free_01FA36B8 : D_free_01FA36C0;
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36D8, cid, env->x11E, last, action, state, fcAIStateDebugTaskAlive(cid) ? D_free_01FA36C8 : D_free_01FA36D0);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA36B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA36C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA36C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA36D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA36D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA36F8);

void free_debug_freestatusjob_automove(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3678);
    hhTextPrintf(D_free_01F7EE34, D_free_01FA3688);
    for (cid = 1; cid <= 16; cid++) {
        int action = fcAIStateActionGet(cid);
        const char *state = fcAIStateTrapped(cid) ? D_free_01FA36B8 : D_free_01FA36C0;
        hhTextPrintf(D_free_01F7EE34, "[%2d] IM %3d %s %s", cid, action, state, fcAIStateDebugTaskAlive(cid) ? D_free_01FA36C8 : D_free_01FA36D0);
        if (fcAIStateActionGet(cid) == 1)
            hhTextPrintf(D_free_01F7EE34, "dest %d", _fcAIStateIMArgGet(cid, __FUNCTION__)->go.map);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void func_free_01F2DC90(void)
{
    Vec4 pos, color;
    char buf[64];
    int i, map;
    hhTextPrintf(D_free_01F7EE34, "Light Effect Status.\n");
    hhTextPrintf(D_free_01F7EE34, "dayofmin %5d\n", func_0015AF80());
    for (i = 0; i < 5; i++)
        hhTextPrintf(D_free_01F7EE34, "term %2d: %5d\n", i, func_free_01F5CF98(func_free_01F4D128(func_00159D20()), i));
    fmCharaPosGet(func_00159D20(), &pos);
    for (map = 1; map < 8; map++) {
        func_free_01F647A0(func_00159D20(), map, map, &pos, &color);
        func_001BE248(buf, "map %2d: %7.4f %7.4f %7.4f\n", map, color.x, color.y, color.z);
        hhTextPrintf(D_free_01F7EE34, buf);
    }
}

static inline void show_gateways(void)
{
    Vec4 pos;
    int map, cid, area;
    hhTextPrintf(D_free_01F7EE34, "Gateway Condition.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID] Gateway\n");
    map = func_free_01F4D128(func_00159D20());
    for (cid = 1; cid <= 16; cid++) {
        int current = func_free_01F4D128(cid);
        if (current == map) {
            int gate;
            fmCharaPosGet(cid, &pos);
            gate = func_free_01F6D228(current, &pos);
            if (gate < 0)
                hhTextPrintf(D_free_01F7EE34, "[%2d] in Map\n", cid, gate);
            else
                hhTextPrintf(D_free_01F7EE34, "[%2d] Gate %d\n", cid, gate);
        } else {
            hhTextPrintf(D_free_01F7EE34, "[%2d] Other Map\n", cid);
        }
    }
    fmCharaPosGet(func_00159D20(), &pos);
    area = func_free_01F6D158(func_free_01F4D128(func_00159D20()), &pos, -1);
    hhTextPrintf(D_free_01F7EE34, "\nCamere Area Condition.\n");
    hhTextPrintf(D_free_01F7EE34, "Player %2d (%4d,%4d) in %2d\n", area, (int)(pos.x * 100.0f), (int)(pos.z * 100.0f), func_free_01F4D128(func_00159D20()));
}

void func_free_01F2DDF0(void)
{
    show_gateways();
    return;
}

static inline void show_pad_status(void)
{
    int current, trigger, level;
    hhTextPrintf(D_free_01F7EE34, "KeyInput Condition.\n");
    current = func_0012A390(0);
    trigger = func_0012A358(0);
    level = func_0012A3C8(0, 0);
    hhTextPrintf(D_free_01F7EE34, "Pad 1:\nCurrent:   %08x\nTrig     : %08x\nAnalog(L):\nLevel %3d, Angle %6d\n", current, trigger, level, func_0012A3F8(0, 0));
}

void func_free_01F2DFA8(void)
{
    show_pad_status();
    return;
}

void func_free_01F2E048(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Physical Condition. map=%d\n", func_free_01F59880());
    hhTextPrintf(D_free_01F7EE34, "ID: AT:ST,WT,SL,EX,PL:Act Ds:Map\n");
    hhTextPrintf(D_free_01F7EE34, "--+---+--------------+------+-----+\n");
    func_free_01F2E0F8(func_00159D20());
    hhTextPrintf(D_free_01F7EE34, "--+---+--------------+------+-----+\n");
    for (cid = 1; cid <= 16; cid++)
        func_free_01F2E0F8(cid);
}

void func_free_01F2E0F8(int cid)
{
    const char *name = "print0";
    AIEnv *env = func_free_01F301E8(cid, name);
    _fcAIStateIMArgGet(cid, name);
    hhTextPrintf(D_free_01F7EE34, "%2d:%3d:%2d,%2d,%2d,%2d,%2d:%3d,%2d:%2d,%2d\n", cid, func_00152BC8(cid),
                 func_00159880(cid) >= 100 ? 99 : func_00159880(cid),
                 func_001598F8(cid) >= 100 ? 99 : func_001598F8(cid),
                 func_00159970(cid) >= 100 ? 99 : func_00159970(cid),
                 func_001599E8(cid) >= 100 ? 99 : func_001599E8(cid),
                 func_00159A60(cid) >= 100 ? 99 : func_00159A60(cid),
                 fcAIStateActionGet(cid), env->desire, func_free_01F4D128(cid), fcAIStateTrapIgnoreGet(cid));
}

static inline int rad2deg(float rad)
{
    return rad * 180.0f / PI;
}

static inline int deg_wrap(int deg)
{
    deg -= 180;
    if (deg < -180)
        deg += 360;
    return deg;
}

void func_free_01F2E290(void)
{
    Vec4 pos, angles, original;
    int region, ax, ay, ox, oy;
    struct CameraLimit *limit;
    fmCharaPosGet(func_00159D20(), &pos);
    func_free_01F5A790(&angles, &original);
    region = func_free_01F6D158(func_free_01F4D128(func_00159D20()), &pos, -1);
    ax = 90 - rad2deg(angles.x);
    ay = deg_wrap(rad2deg(angles.y));
    ox = 90 - rad2deg(original.x);
    oy = deg_wrap(rad2deg(original.y));
    limit = ((struct { HHObject *camera; } *)func_00139138())->camera->work;
    hhTextPrintf(D_free_01F7EE34, "Camera Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Area: %2d / %2d\n- %5d %5d\n- %5d %5d\n\nLimiter\nx=(%4d - %4d)\nz=(%4d - %4d\n",
                 region, func_free_01F5A348(), ax, ay, ox, oy,
                 (unsigned short)(limit->x - limit->width), (unsigned short)(limit->x + limit->width),
                 (unsigned short)(limit->z - limit->depth), (unsigned short)(limit->z + limit->depth));
}

void func_free_01F2E470(void)
{
    Vec4 pos;
    MapMesh mesh;
    int x, z, i;
    ColorPoint *pt;
    MapTri *tri;
    hhTextPrintf(D_free_01F7EE34, "Ambient Condition.\n");
    if (func_free_01F6C8B0(func_free_01F4D128(func_00159D20()), &mesh))
        return;
    fmCharaPosGet(func_00159D20(), &pos);
    x = pos.x * 100.0f;
    z = pos.z * 100.0f;
    tri = mesh.tri;
    pt = (ColorPoint *)mesh.pt;
    for (i = 0; i < mesh.count; i++) {
        MapTri *tri = &mesh.tri[i];
        int bx = pt[tri->pt[1]].x - pt[tri->pt[0]].x, cx = pt[tri->pt[2]].x - pt[tri->pt[0]].x, dx = x - pt[tri->pt[0]].x;
        int bz = pt[tri->pt[1]].z - pt[tri->pt[0]].z, cz = pt[tri->pt[2]].z - pt[tri->pt[0]].z, dz = z - pt[tri->pt[0]].z;
        int denom = bx * cz - cx * bz;
        float u, v;
        if (!denom)
            continue;
        u = (float)(dx * cz - cx * dz) / denom;
        v = (float)(-dx * bz + bx * dz) / denom;
        if (u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f && u + v <= 1.0f) {
            float r = (pt[tri->pt[0]].r + (pt[tri->pt[1]].r - pt[tri->pt[0]].r) * u + (pt[tri->pt[2]].r - pt[tri->pt[0]].r) * v) / 255.0f;
            float g = (pt[tri->pt[0]].g + (pt[tri->pt[1]].g - pt[tri->pt[0]].g) * u + (pt[tri->pt[2]].g - pt[tri->pt[0]].g) * v) / 255.0f;
            float b = (pt[tri->pt[0]].b + (pt[tri->pt[1]].b - pt[tri->pt[0]].b) * u + (pt[tri->pt[2]].b - pt[tri->pt[0]].b) * v) / 255.0f;
            hhTextPrintf(D_free_01F7EE34, "Color0 : (%3d,%3d,%3d)\nColor1 : (%3d,%3d,%3d)\nColor2 : (%3d,%3d,%3d)\nResult : (%3d,%3d,%3d)\nS,T    : %4d/%4d\n",
                         pt[tri->pt[0]].r, pt[tri->pt[0]].g, pt[tri->pt[0]].b,
                         pt[tri->pt[1]].r, pt[tri->pt[1]].g, pt[tri->pt[1]].b,
                         pt[tri->pt[2]].r, pt[tri->pt[2]].g, pt[tri->pt[2]].b,
                         (int)(r * 255.0f), (int)(g * 255.0f), (int)(b * 255.0f),
                         (int)(u * 1000.0f), (int)(v * 1000.0f));
            return;
        }
    }
}

#ifdef NON_MATCHING /* The table pointer and index use different registers. */
void func_free_01F2E7A8(void)
{
    struct TextStats {
        short (*values)[2];
        char pad4[20];
        int count;
    } *stats = (struct TextStats *)func_00131BD8();
    int i;
    for (i = 0; i < stats->count; i++) {
        int value = stats->values[i][1];
        if (value > 0)
            hhTextPrintf(D_free_01F7EE34, "%4d ", value);
        else
            hhTextPrintf(D_free_01F7EE34, "---- ", value);
        if ((i + 1) % 6 == 0)
            hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgstat", func_free_01F2E7A8);
#endif

void free_debug_freestatusjob_motion(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Motion Status.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID]:Ordered :<Status>\n");
    for (cid = 1; cid <= 16; cid++) {
        func_free_01F30240(cid, __FUNCTION__);
        hhTextPrintf(D_free_01F7EE34, "[%2d] %3d", cid, fmCharaAlphaGet(cid));
        if (func_free_01F62730(cid)) {
            CharaEnv *env = func_free_01F62A88(cid);
            float speed = func_001277E8(env->parts[0]);
            hhTextPrintf(D_free_01F7EE34, "<%4d/%4d> %4d", func_001272F0(env->parts[0]) / 32768, func_001277C8(env->parts[0]), (int)(speed * 1000.0f));
            hhTextPrintf(D_free_01F7EE34, "<%4d/%4d> %4d", func_001272F0(env->parts[1]) / 32768, func_001277C8(env->parts[1]), (int)(speed * 1000.0f));
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void free_debug_freestatusjob_task(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Task Status.\n");
    hhTextPrintf(D_free_01F7EE34, "[ID] PC      SP      Use   ID\n");
    for (cid = 1; cid <= 16; cid++) {
        AIEnv *env = func_free_01F301E8(cid, __FUNCTION__);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA3AF8, cid);
        if (env->task) {
            u_long pc = func_00137678(env->task);
            long sp = func_00137680(env->task);
            long used = func_00137688(env->task);
            hhTextPrintf(D_free_01F7EE34, D_free_01FA3B00, pc, sp, used, func_00137600(env->task));
        } else {
            hhTextPrintf(D_free_01F7EE34, D_free_01FA36D0);
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA3AF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/dbgstat", D_free_01FA3B00);

void func_free_01F2EB80(void)
{
    int ids[3], count, i;
    hhTextPrintf(D_free_01F7EE34, "Event Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Annomode  %d\n", func_00167EE0());
    hhTextPrintf(D_free_01F7EE34, "AngelTime %d\n", func_free_01F38BC0());
    if (func_00164CA0(0xA17)) {
        int start = func_free_01F30700();
        hhTextPrintf(D_free_01F7EE34, "YroulMode (%d min. spend)\n", func_0015ABD0() - start);
    } else {
        hhTextPrintf(D_free_01F7EE34, "NormalMode\n");
    }
    count = func_free_01F3DF80(ids, 3);
    for (i = 0; i < count; i++)
        hhTextPrintf(D_free_01F7EE34, "EventEntry %d - %3d\n", i, ids[i]);
    for (; i < 3; i++)
        hhTextPrintf(D_free_01F7EE34, "EventEntry %d - \n", i);
    hhTextPrintf(D_free_01F7EE34, "\ntotal   - %3d/%3d\n", func_free_01F3E680(-1), func_free_01F3E630(-1));
    for (i = 1; i <= 10; i++)
        hhTextPrintf(D_free_01F7EE34, "mode %2d - %3d/%3d\n", i, func_free_01F3E680(i), func_free_01F3E630(i));
}

void func_free_01F2ED38(void)
{
    struct JudgeStats *stats = func_free_01F31E58();
    int i;
    hhTextPrintf(D_free_01F7EE34, "SP Select Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Total %d\n", stats->total);
    for (i = 0; i < stats->count; i++) {
        int percent = 0;
        if (stats->tried[i])
            percent = stats->passed[i] * 100 / stats->tried[i];
        hhTextPrintf(D_free_01F7EE34, "%2d:%8d/%8d - %3d\n", i, stats->passed[i], stats->tried[i], percent);
    }
}

#ifdef NON_MATCHING /* Model status loop layout and angle scheduling differ. */
static inline int angle_degrees(int angle)
{
    return (angle & 0xFFFF) * 360 / 65536;
}

void func_free_01F2EE48(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Model Status.\n");
    hhTextPrintf(D_free_01F7EE34, "     Body    Head    Spine\n");
    for (cid = 1; cid < CP_MAX; cid++) {
        hhTextPrintf(D_free_01F7EE34, D_free_01FA3AF8, cid);
        if (func_free_01F62730(cid)) {
            CharaEnv *env = func_free_01F62A88(cid);
            if (env) {
                hhTextPrintf(D_free_01F7EE34, "%3d/%3d %3d/%3d %3d/%3d",
                      angle_degrees(env->yaw),
                      angle_degrees(env->desired_yaw),
                      angle_degrees(env->joint[0].axis[0].current),
                      angle_degrees(env->joint[0].axis[0].target),
                      angle_degrees(env->joint[1].axis[0].current),
                      angle_degrees(env->joint[1].axis[0].target));
            }
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/dbgstat", func_free_01F2EE48);
#endif

void func_free_01F2F068(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "AT Status.\n");
    hhTextPrintf(D_free_01F7EE34, "PID/AT\n");
    for (cid = 1; cid <= 16; cid++) {
        CpHead *head = func_00153C40(cid);
        int at = func_001523D8(func_00152BC8(cid), 0, 99);
        hhTextPrintf(D_free_01F7EE34, "%2d:%2d %8d/%4d(%2d) %8d/%4d:%2d\n", cid, at, head->total, head->n,
                     head->pct, head->sum, head->count, func_00153A88(cid));
    }
}

void func_free_01F2F148(void)
{
    int map, i, count;
    signed char maps[8];
    float r, g, b;
    hhTextPrintf(D_free_01F7EE34, "Map Status.\n");
    hhTextPrintf(D_free_01F7EE34, "Ambient.\n");
    hhTextPrintf(D_free_01F7EE34, "[Map] <Status>\n");
    map = func_free_01F59880();
    if (map >= 0) {
        count = func_free_01F58FD0(map, maps, 8);
        for (i = 0; i < count; i++) {
            func_free_01F5C658(maps[i], &r, &g, &b);
            hhTextPrintf(D_free_01F7EE34, "[%3d] %5d,%5d,%5d\n", maps[i], (int)(r * 1000), (int)(g * 1000), (int)(b * 1000));
        }
    }
}

static inline void show_performance(void)
{
    int i;
    hhTextPrintf(D_free_01F7EE34, "Performance Status.\n");
    for (i = 0; i < 16; i++) {
        int total = func_free_01F2FE38(i);
        const char *name = func_free_01F2FE90(i);
        int count = func_free_01F2FEE8(i);
        hhTextPrintf(D_free_01F7EE34, "[%2d:%-16s] %5d/%4d %5d\n", i, name, total, count, func_free_01F2FF40(i));
    }
    func_free_01F2FCA0();
}

void func_free_01F2F268(void)
{
    show_performance();
    return;
}

void func_free_01F2F330(void)
{
    int cid;
    Vec4 pos;
    hhTextPrintf(D_free_01F7EE34, "AutoMoveDestination Status.\n");
    for (cid = 1; cid <= 16; cid++) {
        hhTextPrintf(D_free_01F7EE34, D_free_01FA3AF8, cid);
        if (fmCharaMoveCheck(cid)) {
            PathState *state = frShellGeomPathenvGet(cid);
            hhTextPrintf(D_free_01F7EE34, "map %2d ", state->request.map);
            if (func_free_01F54748(cid, (PathPoint *)&pos))
                hhTextPrintf(D_free_01F7EE34, "pos %5d,%5d ", (int)(pos.x * 100), (int)(pos.z * 100));
        }
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void free_debug_freestatusjob_dispstate(void)
{
    int cid;
    hhTextPrintf(D_free_01F7EE34, "Disp Status.\n");
    for (cid = 1; cid <= 16; cid++) {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        hhTextPrintf(D_free_01F7EE34, "[%2d] (%4d, %4d)", cid, env->x44, env->display_action);
        if (func_free_01F62730(cid))
            hhTextPrintf(D_free_01F7EE34, "<%4d>", func_free_01F62A88(cid)->visible);
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}

void func_free_01F2F530(void)
{
    int i, cid;
    hhTextPrintf(D_free_01F7EE34, "SPTest.\n");
    for (i = 0; i < 18; i++) {
        hhTextPrintf(D_free_01F7EE34, "[%3d]", D_free_01F81130[i]);
        for (cid = 1; cid <= 16; cid++)
            hhTextPrintf(D_free_01F7EE34, "%c", func_free_01F320B8(D_free_01F81130[i], cid, func_00159D20()) ? 'O' : '-');
        hhTextPrintf(D_free_01F7EE34, D_free_01FA36F8);
    }
}
