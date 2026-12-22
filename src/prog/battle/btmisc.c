#include "common.h"
#include "battle.h"

void func_battle_01F3FCD0(void)
{
    HHObject *o;
    o = hhObjectCreate();
    D_battle_01FA0C38 = o;
}

void func_battle_01F3FCF8(void)
{
    hhObjectDestroy((HHObject *) D_battle_01FA0C38);
}

void *func_battle_01F3FD18(int a)
{
    func_001BE248((char *) D_battle_01FA0C18, "btl/%s", a);
    return D_battle_01FA0C18;
}

BtUnitData *func_battle_01F3FD58(int a, char *buf, int c2, int d)
{
    char *p;
    for (p = buf; p < buf + c2; p += d) {
        if (*(int *) p == a) {
            return (BtUnitData *) p;
        }
    }
    func_001051D0("btmisc.c", 0x3F, "0");
}

int func_battle_01F3FDC8(int a, float f)
{
int r;
if (!(a >= -0x8000 && a < 0x8000)) {
        func_001051D0("btmisc.c", 0x4F, "da>=-HHANGLE_180 && da<HHANGLE_180");
    }
if (f < 0.256f) {
r = 1;
if (f < 0.128f) {
r = 0;
}
if (a <= -0x7D3 || a >= 0x7D2) {
if (a >= -0x2000 && a < 0x2000) {
r += 2;
} else {
if (a < -0x6000 || a >= 0x6000) {
goto bad;
}
r += 4;
}
}
return r;
}
bad:
return -1;

}

int func_battle_01F3FE98(BtUnitInfo3 *self, int b, float f)
{
    int n;
    int n2;
    int n4;

    if ((unsigned int) (b + 0x8000) > 0xFFFFU) {
        func_001051D0("btmisc.c", 0x6C, "da>=-HHANGLE_180 && da<HHANGLE_180");
    }
    n4 = 0;
    if ((f < self->x4) && ((n = self->x0, n2 = -n, ((b < ((int) (n2 + ((unsigned int) n2 >> 0x1F)) >> 1)) != 0)) || (n4 = 1, ((b < ((int) (n + ((unsigned int) n >> 0x1F)) >> 1)) == 0)))) {
        n4 = 0;
    }
    return n4;
}

void func_battle_01F3FF48(HHObject *obj, int b, float f)
{
    struct { float x0; int x4; } sp0;

    sp0.x4 = b;
    sp0.x0 = f;
    func_00122D88(obj, 0x4F4DU, (void (*)(HHObject *, void *)) func_battle_01F3FF78, &sp0);
}

void func_battle_01F3FF78(HHModel *model, BtMiscInfo3 *self)
{
    int i;
    int n = hhModelTextureCountGet(model);
    for (i = 0; i < n; i++) {
        ((void (*)(void *, float, int)) func_0010BA90)(*(void **) hhModelTextureGet(model, i), *(float *) &self->x0, *(int *) &self->x4);
    }
}

void func_battle_01F3FFF8(HHObject *obj, void *p)
{
    func_00122D88(obj, 0x4F4DU, (void (*)(HHObject *, void *)) func_battle_01F40020, p);
}

void func_battle_01F40020(void *p, int b)
{
    int i;
    int n = hhModelTextureCountGet((HHModel *) p);
    for (i = 0; i < n; i++) {
        func_0010BC38(*(TexInfo **) hhModelTextureGet((HHModel *) p, i), b);
    }
}

void func_battle_01F40098(HHObject *obj, float f, float f3)
{
    float buf[4];

    buf[0] = f;
    buf[1] = f3;
    func_00122D88(obj, 0x4F4DU, (void (*)(HHObject *, void *)) func_battle_01F400C8, buf);
}

void func_battle_01F400C8(void *p, BtPos *pos)
{
    hhModelUVOffsetSet((HHModel *) p, -1, pos->x, pos->y);
}

static inline void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}
int *func_battle_01F400F0(int *arg0, int arg1)
{
    int i;
    for (i = 0; i < arg1; i++) {
        swap(&arg0[i], &arg0[func_0010CC00(arg1)]);
    }
    return arg0;
}

void func_battle_01F40170(BtUnit *unit)
{
    func_0015D020((EvaSlots *) unit);
}

void func_battle_01F40188(int *p, int b)
{
    int n;

    n = (*p + 1) & 0xF;
    *p = n;
    *(char *) ((char *) ((int *) ((char *) p + n)) + 0x4) = b;
}

int func_battle_01F401A8(unsigned char *p, int b)
{
    int n = 0;
    int i = 0;
    int r;
    unsigned char *t = p + 4;
    do {
        if (t[i] == b) {
            n++;
        }
    } while (++i < 0x10);

    switch (n) {
    case 0:
        goto yes;
    case 1:
        r = 0x32;
        break;
    case 2:
        r = 0x19;
        break;
    default:
        goto no;
    }
    if (func_0010CC00(0x64) < r) {
yes:
        return 1;
    }
no:
    return 0;
}

int func_battle_01F40250(int a, int b)
{
    return (btBit(D_001DC368, 0x40)) == 0;
}

int func_battle_01F40268(int a)
{
    UnitData *ptr;

    ptr = func_0015CDC8(a);
    if (ptr->x1C <= 0) {
        func_001051D0("btmisc.c", 0x14A, "ud->str>0");
    }
    return (int) (short) (unsigned short) ptr->x1C;
}

int func_battle_01F402C0(int a)
{
    UnitData *ptr;

    ptr = func_0015CDC8(a);
    if (ptr->x1E <= 0) {
        func_001051D0("btmisc.c", 0x157, "ud->dmg>0");
    }
    return (int) (short) (unsigned short) ptr->x1E;
}

float func_battle_01F40318(BtPos *pos, BtPos *pos2)
{
    float dx = pos2->x - pos->x;
    float dz = pos2->z - pos->z;
    return sqrtf(dx * dx + dz * dz);
}

float func_battle_01F40370(BtMiscInfo *self, BtMiscInfo *info)
{
    int dx = info->x0 - self->x0;
    int dz = info->x2 - self->x2;
    return sqrtf(dx * dx + dz * dz);
}

float func_battle_01F403D0(int a, int b)
{
    return func_battle_01F40370((BtMiscInfo *) a, (BtMiscInfo *) b) * 0.1f;
}

float func_battle_01F40400(BtPos *pos, BtPos *pos2)
{
    float val;
    float val2;

    val2 = pos2->x - pos->x;
    if (val2 < 0.0f) {
        val2 = -val2;
    }
    val = pos2->z - pos->z;
    if (val < 0.0f) {
        val = -val;
    }
    return val2 + val;
}

int func_battle_01F40440(BtPos *pos, BtPos *pos2)
{
    float dx = pos2->x - pos->x;
    float dz = pos2->z - pos->z;
    return (int) (atan2f(dz, dx) * 32768.0f / PI) & 0xFFFF;
}

int func_battle_01F404A0(BtMiscInfo5 *self, BtMiscInfo4 *info)
{
    float dx = info->x0 - self->x0;
    float dz = info->x2 - self->x2;
    return (int) (atan2f(dz, dx) * 32768.0f / PI) & 0xFFFF;
}

void func_battle_01F40518(BtPos *pos, BtPos *pos2, int *p, float *p2)
{
    float dx = pos2->x - pos->x;
    float dz = pos2->z - pos->z;
    *p2 = sqrtf(dx * dx + dz * dz);
    *p = (int) (atan2f(dz, dx) * 32768.0f / PI) & 0xFFFF;
}

void func_battle_01F405D8(BtPos *pos)
{
    pos->x = (float) ((int) (pos->x / 0.1f) | 1) * 0.1f;
    pos->z = (float) ((int) (pos->z / 0.1f) | 1) * 0.1f;
}

BtPos *func_battle_01F40640(BtMiscInfo *self)
{
    D_battle_01F619D0->x = (float) self->x0 * 0.1f;
    D_battle_01F619D0->z = (float) self->x2 * 0.1f;
    return D_battle_01F619D0;
}

void func_battle_01F40688(int a2, void (*arg1)(int *, void *), void *p2)
{
    int *a = (int *) func_0014A420((a2 * 2 + 1) * 4);
    int *p = a + a2;
    int i, j, t;
    for (j = 0; j < a2; j++) {
        a[j] = j;
    }
    for (j = 1; j <= a2; j++) {
        p[j] = j;
    }
    i = 1;
    while (i < a2) {
        j = (i & 1) ? p[i] : 0;
        t = a[i];
        a[i] = a[j];
        a[j] = t;
        arg1(a, p2);
        for (i = 1; p[i] == 0; i++) {
            p[i] = i;
        }
        p[i]--;
    }
    func_0014A530(a);
}

void *func_battle_01F407F0(int a)
{
    HHFont *n;

    n = func_00116920();
    func_00116FB8(n, a);
    return n;
}

float func_battle_01F40830(float f, float f4, int a, int b)
{
    return (float) func_0014FAF8((int) (f * 128.0f), (int) (f4 * 128.0f), a, b) * 0.0078125f;
}

float func_battle_01F40888(float f, float f4, int a, int b)
{
    return (float) func_0014FAA0((int) (f * 128.0f), (int) (f4 * 128.0f), a, b) * 0.0078125f;
}

int func_battle_01F408E0(float f)
{
    int n;
    int n2;

    n = (int) (f / 3.2f);
    n2 = (n < 0) ? 0 : n;
    return (n2 >= 8) ? 7 : n2;
}

int func_battle_01F40918(float f)
{
    int v = 0xF - (int) (f / 2.7999998f);
    if (v <= 0) v = 1;
    if (v > 0xF) v = 0xF;
    return v;
}

int func_battle_01F40958(BtPos *pos)
{
    float p[4];
    btObjPosVec((HHObject *) D_battle_01FA0C38, pos);
    func_00123AB8((HHObject *) D_battle_01FA0C38, p);
    return p[0] >= 96.0f && p[0] < 416.0f && p[1] >= 48.0f && p[1] < 400.0f;
}
