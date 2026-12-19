#include "common.h"
#include "im.h"

/* Puts people in fixed places, next to each other when the place is taken. */
Place D_free_01F85AA0[] = {
    { 2, {}, { -3.46f, 0, 1.12f, 1 }, 0x8000 },
    { 2, {}, { -6.3f, 0, 0.32f, 1 }, 0xDF3C },
    { 0x13, {}, { -0.65f, 0, -2.55f, 1 }, 0x8000 },
    { 0x13, {}, { -0.65f, 0, -2.05f, 1 }, 0xC000 },
    { 2, {}, { -2.4f, 0, -1.9f, 1 }, 0x8000 },
};

/* Moves a person, unless that is off the map or within 30 cm of somebody. */
int func_free_01F3CDE0(int cid, float dx, float dz)
{
    Vec4 pos;
    Vec4 other;
    int i;
    int map = func_00159538(cid);

    fmCharaPosGet(cid, &pos);
    pos.x += dx;
    pos.z += dz;
    if (func_free_01F6C938(map, &pos) < 0)
        return 0;
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (cid != i && map == func_free_01F4D128(i)) {
            fmCharaPosGet(i, &other);
            if ((other.x - pos.x) * (other.x - pos.x) + (other.z - pos.z) * (other.z - pos.z) < 0.3f * 0.3f)
                return 0;
        }
    }
    fmCharaPosSet(cid, &pos);
    return 1;
}

/* Finds the nearest free spot, up to ten metres away. */
void func_free_01F3CEE8(int cid)
{
    int i;

    if (func_free_01F3CDE0(cid, 0, 0))
        return;
    i = 1;
    while (1) {
        if (i >= 100)
            break;
        func_001433A8("posfix: %dcm  cid:(%d)\n", i * 10, cid);
        if (func_free_01F3CDE0(cid, -i * 0.1f, -i * 0.1f))
            break;
        if (func_free_01F3CDE0(cid, 0, -i * 0.1f))
            break;
        if (func_free_01F3CDE0(cid, i * 0.1f, -i * 0.1f))
            break;
        if (func_free_01F3CDE0(cid, -i * 0.1f, 0))
            break;
        if (func_free_01F3CDE0(cid, i * 0.1f, 0))
            break;
        if (func_free_01F3CDE0(cid, -i * 0.1f, i * 0.1f))
            break;
        if (func_free_01F3CDE0(cid, 0, i * 0.1f))
            break;
        if (func_free_01F3CDE0(cid, i * 0.1f, i * 0.1f))
            break;
        i++;
    }
}

Place *func_free_01F3D058(int n)
{
    return &D_free_01F85AA0[n];
}

void func_free_01F3D078(int cid, int n)
{
    int map = D_free_01F85AA0[n].map;
    Vec4 *pos = &D_free_01F85AA0[n].pos;

    fmCharaWarp(cid, map, pos, D_free_01F85AA0[n].rot);
    if (cid == func_00159D20() && func_free_01F58F50(map))
        func_free_01F5A378(func_free_01F6D1B0(map, pos));
    func_free_01F3CEE8(cid);
}

void func_free_01F3D118(int cid, int n)
{
    func_free_01F4C498(cid, D_free_01F85AA0[n].map, &D_free_01F85AA0[n].pos, 1);
    func_free_01F4BF08(cid, D_free_01F85AA0[n].rot);
    func_free_01F4EF60(cid);
}

void func_free_01F3D188(int cid, int n)
{
    func_free_01F3D078(cid, n);
}
