#include "common.h"
#include "fmmap.h"

/* Walking as in a field of forces: the target attracts, the other people repel. */
struct Potential {
    Vec4 pos[CP_MAX];               /* where each person was */
    int dir[CP_MAX];                /* +0x110 the side on which to pass */
    unsigned char known[CP_MAX];             /* +0x154 */
};

struct PotentialMove {
    int x0;
    Vec4 from;                      /* +0x10 */
    Vec4 to;                        /* +0x20 */
};

/* Someone who walks to a person on purpose. */
typedef struct PathEnv {
    char pad0[0x83C];
    int flags;
    int x840;
    int goal;                       /* +0x844 */
} PathEnv;

static inline int deg2ang(int a)
{
    return a * 65536 / 360;
}

static inline float ang2rad(int a)
{
    return (float)a * PI / 32768.0f;
}

/* Walls where nobody is pushed against: centimetres. */
typedef struct Wall {
    int map;
    int x0, z0, x1, z1;
    int width;
} Wall;

int D_free_01F86078 = 0;

Wall D_free_01F86080[23] = {
    { 14, -300, 330, 420, 330, 100 },
    { 14, -500, 430, -810, 430, 30 },
    { 14, -500, 560, -810, 560, 30 },
    { 9, 60, -235, -60, -235, 40 },
    { 11, -280, -245, -280, 10, 50 },
    { 11, -280, 195, -280, 560, 50 },
    { 11, -110, -245, -110, 10, 50 },
    { 11, -110, 195, -110, 560, 50 },
    { 11, 30, -245, 30, 10, 50 },
    { 11, 30, 195, 30, 560, 50 },
    { 11, 200, -245, 200, 10, 50 },
    { 11, 200, 195, 200, 560, 50 },
    { 11, 340, -245, 340, 10, 50 },
    { 11, 340, 195, 340, 560, 50 },
    { 11, 510, -245, 510, 10, 50 },
    { 11, 510, 195, 510, 560, 50 },
    { 1, 80, -120, 80, 60, 40 },
    { 1, 215, -120, 215, 60, 40 },
    { 1, 80, 60, 215, 60, 40 },
    { 1, 80, -120, 215, -120, 40 },
    { 19, -60, -1000, -60, -240, 20 },
    { 23, 120, 550, 120, 1000, 40 },
    { 23, 250, 550, 250, 1000, 40 },
};

void func_free_01F41E20(Potential *pot)
{
    int end;

    func_001BD148(pot, 0, sizeof(*pot));
    GM_NO_SIBCALL(end);
}

void func_free_01F41E40(int v)
{
    D_free_01F86078 = v;
}

int func_free_01F41E50(void)
{
    return D_free_01F86078;
}

void func_free_01F41E60(int cid, PotentialMove *move, Potential *pot, Vec4 *out)
{
    Vec4 pull, push;
    float len1, len2, c;

    func_free_01F41FF8(cid, move->x0, &move->from, &move->to, &pull);
    func_free_01F42178(cid, move, pot, &push);
    len1 = sqrtf(pull.x * pull.x + pull.z * pull.z);
    len2 = sqrtf(push.x * push.x + push.z * push.z);
    if (len1 > 0.0f && len2 > 0.0f) {
        c = (pull.x * push.x + pull.z * push.z) / (len1 * len2);
        if (c < cosf(ang2rad(deg2ang(170)))) {
            push.z = 0.0f;
            push.x = 0.0f;
        }
    }
    out->x = pull.x + push.x;
    out->z = pull.z + push.z;
}

int func_free_01F41FF8(int cid, int x0, Vec4 *from, Vec4 *to, Vec4 *out)
{
    float len;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    len = sqrtf(out->x * out->x + out->z * out->z);
    if (len > 0.0f) {
        out->x = out->x / len;
        out->z = out->z / len;
    } else if (fabsf(out->x) > 10000.0f || fabsf(out->z) > 10000.0f) {
        func_001433A8("ものすごいポテンシャル！ %d(%.3f,%.3f) - (%.3f,%.3f) %.6f\n",
                      cid, from->x, from->z, to->x, to->z, len);
    }
    return 0;
}

static inline void vecSub(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
    d->w = a->w - b->w;
}

static inline void vecAdd(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
    d->w = a->w + b->w;
}

static inline void vecScale(Vec4 *d, Vec4 *a, float s)
{
    d->x = a->x * s;
    d->y = a->y * s;
    d->z = a->z * s;
    d->w = a->w * s;
}

static inline void vecNeg(Vec4 *d, Vec4 *a)
{
    d->x = -a->x;
    d->y = -a->y;
    d->z = -a->z;
    d->w = -a->w;
}

static inline float vecLen(Vec4 *a)
{
    return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
}

static inline float vecDist(Vec4 *a, Vec4 *b)
{
    float d[3];

    d[0] = a->x - b->x;
    d[1] = a->y - b->y;
    d[2] = a->z - b->z;
    return sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}

static inline void vecCopy(void *d, void *a)
{
    __builtin_memcpy(d, a, 16);
}

#ifdef NON_MATCHING /* the loads of from and to are scheduled after the stores to the stack vectors, which needs an unknown alias base */
int func_free_01F42178(int cid, PotentialMove *move, Potential *pot, Vec4 *out)
{
    Vec4 *from = &move->from, *to = &move->to;
    Vec4 d, e, head, pos, f, side;
    int list[CP_MAX];
    float near;
    PathEnv *env;
    int i, n, other;
    float len, dist, w;

    out->x = 0.0f;
    out->z = 0.0f;
    vecSub(&d, to, from);
    len = vecLen(&d);
    if (len <= 0.0f)
        return 0;
    n = func_free_01F42888(cid, list);
    env = frShellGeomPathenvGet(cid);
    for (i = 0; i < n; i++) {
        other = list[i];
        if (other == cid)
            continue;
        if ((env->flags & 8) && env->goal == other)
            continue;
        fmCharaPosGet(other, &pos);
        func_free_01F53A50(other, &head, "HEAD");
        vecSub(&e, from, &head);
        dist = vecLen(&e);
        if (dist < 0.1f)
            dist = 0.1f;
        vecSub(&e, to, &head);
        near = -(e.x * d.x + e.z * d.z) / len;
        w = 0.0f;
        if (!(dist > 1.0f))
            w = (1.0f - dist) / dist;
        vecScale(&f, &d, w * near / len);
        vecAdd(out, out, &f);
        side = d;
        func_free_01F58870(&side, 0x4000);
        if (func_free_01F427A8(from, to, &head, &near))
            continue;
        if (near < 0.1f)
            near = 0.1f;
        if (pot->known[cid]) {
            if (vecDist(&pot->pos[cid], &pos) > 0.01f)
                pot->dir[cid] = 0;
        }
        vecCopy(&pot->pos[cid], &pos);
        pot->known[cid] = 1;
        if (pot->dir[cid] == 0)
            pot->dir[cid] = e.x * side.x + e.z * side.z > 0.0f ? 1 : -1;
        w = 0.0f;
        if (!(dist > 1.0f))
            w = (1.0f - dist) * 20.0f;
        vecScale(&side, &side, pot->dir[cid] * w / near);
        if (func_free_01F42988(cid, &side)) {
            vecNeg(&side, &side);
        }
        vecAdd(out, out, &side);
    }
    len = vecLen(out);
    if (len > 1.0f)
        vecScale(out, out, 1.0f / len);
    return 0;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fmpotent", func_free_01F42178);
#endif

/* How far the point is from the way. */
int func_free_01F427A8(Vec4 *from, Vec4 *to, Vec4 *pt, float *dist)
{
    Vec4 d, e, f;
    float len, t;

    d.x = to->x - from->x;
    d.z = to->z - from->z;
    len = d.x * d.x + d.z * d.z;
    if (len <= 0.0f)
        return 1;
    e.x = pt->x - from->x;
    e.z = pt->z - from->z;
    t = (d.x * e.x + d.z * e.z) / len;
    f.x = t * d.x + (to->x + to->x);
    f.z = t * d.z + (to->z + to->z);
    *dist = sqrtf(f.x * f.x + f.z * f.z);
    return 0;
}

/* Who can be met. */
int func_free_01F42888(int cid, int *list)
{
    int i, n = 0;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (func_free_01F42908(cid, i)) {
            *list++ = i;
            n++;
        }
    }
    return n;
}

int func_free_01F42908(int cid, int other)
{
    int map = func_free_01F4D128(cid);

    if (func_free_01F590A0(map, func_free_01F4D128(other)) || (func_free_01F62730(cid) && func_free_01F62730(other)))
        return 1;
    return 0;
}

/* Would this push the person against a wall? */
int func_free_01F42988(int cid, Vec4 *dir)
{
    Vec4 pos, foot, d;
    short p[2], a[2], b[2];
    int i;
    float len;
    int map = func_free_01F4D128(cid);

    fmCharaPosGet(cid, &pos);
    p[0] = (int)(pos.x * 100.0f);
    p[1] = (int)(pos.z * 100.0f);
    for (i = 0; i < 23; i++) {
        if (map == D_free_01F86080[i].map) {
            a[0] = D_free_01F86080[i].x0;
            a[1] = D_free_01F86080[i].z0;
            b[0] = D_free_01F86080[i].x1;
            b[1] = D_free_01F86080[i].z1;
            len = func_free_01F6E2F0(p, a, b, &foot);
            if (!(len < 0.0f) && !(len > D_free_01F86080[i].width * D_free_01F86080[i].width))
                break;
        }
    }
    if (i == 23)
        return 0;
    d.x = pos.x - foot.x;
    d.y = pos.y - foot.y;
    d.z = pos.z - foot.z;
    d.w = pos.w - foot.w;
    return d.x * dir->x + d.z * dir->z < 0.0f;
}
