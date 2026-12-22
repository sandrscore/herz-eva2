#include "common.h"
#include "battle.h"

void func_battle_01F43228(BtCity *city2, int b)
{
    int g;
    BtlMap *m;
    func_001BD148(city2, 0, 0x24);
    city2->x8 = func_battle_01F41768(b);
    if (func_battle_01F44BA8() != 0) {
        btFlagOn((char *) city2, 0);
        b |= 2;
    }
    g = b & 1;
    m = func_0017F800(b);
    city2->x14 = 0;
    city2->x18 = NULL;
    city2->x4 = m;
    city2->xC = ((unsigned short *) m)[0] * 2;
    city2->xE = ((unsigned short *) m)[1] * 2;
    if (!g) {
        city2->x10 = (int) D_battle_01FA0C90;
    } else {
        city2->x10 = (int) D_battle_01FBB5E0;
    }
    func_battle_01F433A8(city2, m);
    if (!g) {
        if (city2->x14 > 0x1F4) {
            func_001051D0("btcity.c", 0x59, "city->binfo_num<=NEWTOKYO_BINFO_SIZE");
        }
        city2->x18 = (BtRefInfo36 *) D_battle_01FBDFE0;
    } else {
        if (city2->x14 > 0x46) {
            func_001051D0("btcity.c", 0x5C, "city->binfo_num<=GEOFRONT_BINFO_SIZE");
        }
        city2->x18 = (BtRefInfo36 *) D_battle_01FBEB98;
    }
    func_battle_01F433A8(city2, m);
}

void func_battle_01F43360(BtCity *city)
{
    if (!btFlagGet(&city->x0, 0)) {
        city->x0 |= 1;
        func_battle_01F435F0(city, city->x4);
    }
}

void func_battle_01F433A8(BtCity *city, BtlMap *self)
{
    struct Bl { char k, r; short x, z; } *b = (struct Bl *) city->x18;
    char *s = *(char **) ((char *) self + 4);
    char *q;
    int x, z, k, c;
    for (z = 0; z < city->xE; z += 2) {
        for (x = 0; x < city->xC; x += 2) {
            c = *s++;
            switch (c & 0x70) {
            default:
                func_001051D0("btcity.c", 0x9C, "0");
            case 0x00:
            case 0x10:
                goto skip;
            case 0x20:
                k = 0x15;
                break;
            case 0x30:
                k = 0x16;
                break;
            case 0x40:
                k = 0x13;
                break;
            case 0x50:
                k = 0x14;
                break;
            case 0x60:
                k = 0x12;
                break;
            }
            if ((c & 8) && func_00164CA0(0xA24) == 0) {
                c &= ~3;
            } else if (!(c & 4)) {
                if (b == NULL) {
                    city->x14++;
                } else {
                    b->k = k;
                    b->r = 0;
                    if (k == 0x12) {
                        b->x = x;
                        b->z = z;
                    } else {
                        b->x = x + 1;
                        b->z = z + 1;
                    }
                    b++;
                }
            }
        skip:
            if (b != NULL) {
                q = (char *) city->x10 + (city->xC * z + x);
                if (c & 4) {
                    c &= ~3;
                }
                q[0] = q[1] = q[city->xC] = q[city->xC + 1] = c;
            }
        }
    }
}

void func_battle_01F435F0(BtCity *city, BtlMap *self)
{
    char *p = (char *) self->x4;
    int x, z;
    for (z = 0; z < city->xE; z += 2) {
        for (x = 0; x < city->xC; x += 2) {
            if (btFlagGet(&((char *) city->x10)[city->xC * z + x], 2)) {
                *p |= 4;
            }
            p++;
        }
    }
}

#define BT_CHK(c, l, s) ((c) ? 0 : func_001051D0("btcity.c", l, s))
int func_battle_01F43698(BtCityInfo2 *city, BtCityInfo *box)
{
    struct Bl { char k; short x, z; } *b;
    int *idx;
    int i, n;
    if (!(box->x2 >= 0 && box->x2 < city->xE)) {
        func_001051D0("btcity.c", 0x102, "box->top >=0 && box->top < city->hei");
    }
    if (!(box->x6 > 0 && box->x6 <= city->xE)) {
        func_001051D0("btcity.c", 0x103, "box->bottom> 0 && box->bottom<=city->hei");
    }
    if (!(box->x2 < box->x6)) {
        func_001051D0("btcity.c", 0x104, "box->top<box->bottom");
    }
    if (!(box->x0 >= 0 && box->x0 < city->xC)) {
        func_001051D0("btcity.c", 0x105, "box->left >=0 && box->left < city->wid");
    }
    if (!(box->x4 > 0 && box->x4 <= city->xC)) {
        func_001051D0("btcity.c", 0x106, "box->right >0 && box->right <=city->wid");
    }
    if (!(box->x0 < box->x4)) {
        func_001051D0("btcity.c", 0x107, "box->left<box->right");
    }
    idx = (int *) func_0014A420(city->x14 * 4);
    func_00152A90(idx, city->x14);
    for (i = 0; i < city->x14; i++) {
        n = idx[i];
        b = &((struct Bl *) city->x18)[n];
        if (b->k == 0x15 && b->x >= box->x0 && b->x < box->x4 && b->z >= box->x2 && b->z < box->x6) {
            goto found;
        }
    }
    n = -1;
found:
    func_0014A530(idx);
    return n;
}

int func_battle_01F438C8(BtCity *city, BtAuto1Info6 *self, int c)
{
    int n;
    int n2;
    int n3;
    int n4;
    int n5;
    int n6;
    int n7;
    int n8;
    int n10;
    void *ptr;

    n6 = 0;
    n10 = -1;
    n8 = 0x7FFFFFFF;
    if (city->x14 > 0) {
        n7 = 0;
        do {
            if (n6 != c) {
                ptr = (BtRefInfo36 *) ((char *) city->x18 + n7);
                if (*(char *) ((char *) ptr + 0x0) == 0x15) {
                    n = *(short *) ((char *) ptr + 0x2) - self->x0;
                    n4 = *(short *) ((char *) ptr + 0x4) - self->x2;
                    n2 = n + func_0010CC00(4);
                    n5 = n4 + func_0010CC00(4);
                    n3 = (n2 * n2) + (n5 * n5);
                    if (n3 < n8) {
                        n8 = n3;
                        n10 = n6;
                    }
                }
            }
            n6 += 1;
            n7 += 6;
        } while (n6 < city->x14);
    }
    return n10;
}

BtCityInfo3 *func_battle_01F439D0(BtCity *city, int b)
{
    return (BtCityInfo3 *) &city->x18[b];
}

int func_battle_01F439E8(BtCity *city, int b, int c)
{
    unsigned char *p;
    if (b <= 0 || b >= city->xC || c <= 0 || c >= city->xE) {
        return -1;
    }
    p = (unsigned char *) city->x10 + (city->xC * c + b);
    return (p[0] | p[-1] | p[-city->xC - 1] | p[-city->xC]) & 3;
}

void func_battle_01F43A58(BtCity *city, int b, int c2, BtMiscInfo *self)
{
    BtCityInfo3 *info;

    if ((unsigned int) c2 >= 8U) {
        func_001051D0("btcity.c", 0x173, "dir>=0 && dir<Arraysize(add)");
    }
    info = func_battle_01F439D0(city, b);
    self->x0 = info->x2 + D_battle_01F62758[c2];
    self->x2 = (unsigned short) info->x4 + *(unsigned short *) ((char *) &D_battle_01F62758[c2] + 0x2);
}

int func_battle_01F43B00(BtCity *city, BtOpera1Info8 *self, int *p, int d)
{
    BtRefInfo36 *info;
    int *ptr;
    int n;
    int n2;
    int n3;
    int n5;

    ptr = p;
    n3 = 0;
    info = city->x18;
    n5 = 0;
    if (city->x14 > 0) {
        do {
            if (info->x0 == 0x15) {
                n = info->x2 - self->x0;
                n2 = info->x4 - self->x2;
                if ((((n * n) + (n2 * n2)) < 0xA) && (n5 < d)) {
                    *ptr = n3;
                    ptr += 1;
                    n5 += 1;
                }
            }
            n3 += 1;
            info = (BtRefInfo36 *) ((char *) info + 6);
        } while (n3 < city->x14);
    }
    return n5;
}

void func_battle_01F43B90(BtCity *city)
{
    BtRefInfo36 *info;
    int n;

    n = 0;
    info = city->x18;
    if (city->x14 > 0) {
        do {
            n += 1;
            if (info->x0 == 0x14) {
                info->x0 = 0;
            }
            info = (BtRefInfo36 *) ((char *) info + 6);
        } while (n < city->x14);
    }
}

void func_battle_01F43BD8(BtCity *city)
{
    BtRefInfo36 *info;
    int n;

    n = 0;
    info = city->x18;
    if (city->x14 > 0) {
        do {
            if (info->x0 == 0x16) {
                info->x1 = (char) D_battle_01F62748[func_0010CC00(3)];
            }
            n += 1;
            info = (BtRefInfo36 *) ((char *) info + 6);
        } while (n < city->x14);
    }
}

struct Ref { char a; short x, z; };
int func_battle_01F43C70(BtCity *arg0)
{
    int k = func_0010CC00(arg0->x14);
    BtCity *c = arg0;
    int i;
    struct Ref *r;
    for (i = 0; i < c->x14; i++) {
        r = &((struct Ref *) arg0->x18)[k];
        k++;
        if (k >= arg0->x14) {
            k = 0;
        }
        if (r->a < 0x17) {
            if (r->a >= 0x13) {
                r->a = 0;
                func_battle_01F43D20(arg0, r->x - 1, r->z - 1);
                return 1;
            }
        }
    }
    return 0;
}

void func_battle_01F43D20(BtCity *city, int b, int c2)
{
    int dx, dz, x, z;
    unsigned char *c;
    for (dz = -18; dz <= 18; dz += 2) {
        z = c2 + dz;
        if (z < 0) {
            continue;
        }
        if (z >= city->xE) {
            break;
        }
        for (dx = -18; dx <= 18; dx += 2) {
            x = b + dx;
            if (x < 0) {
                continue;
            }
            if (x >= city->xC) {
                break;
            }
            if (dz * dz + dx * dx - 2 < func_0010CC00(0x21D)) {
                c = &((unsigned char *) city->x10)[city->xC * z + x];
                switch (*c & 0x70) {
                case 0x00:
                case 0x20:
                case 0x50:
                case 0x60:
                    break;
                default:
                    func_001051D0("btcity.c", 0x1F1, "0");
                    break;
                case 0x10:
                case 0x30:
                case 0x40:
                    c[0] |= 4;
                    c[1] |= 4;
                    c[city->xC] |= 4;
                    c[city->xC + 1] |= 4;
                    break;
                }
            }
        }
    }
}

int func_battle_01F43F10(BtCity *city)
{
    int good = 0, n = 0, x, z, k;
    for (z = 0; z < city->xE; z += 2) {
        for (x = 0; x < city->xC; x += 2) {
            k = ((char *) city->x10)[city->xC * z + x];
            switch (k & 0x70) {
            case 0x00:
            case 0x10:
            case 0x60:
                break;
            default:
                func_001051D0("btcity.c", 0x21A, "0");
                break;
            case 0x20:
            case 0x30:
            case 0x40:
            case 0x50:
                n++;
                if (!(k & 8) || func_00164CA0(0xA24) != 0) {
                    if (!(k & 4)) {
                        good++;
                    }
                }
                break;
            }
        }
    }
    return good * 100 / n;
}

void func_battle_01F440E8(BtCity *city, int *p, int *p2)
{
    int x, z;
    for (z = 0; z < city->xE; z += 2) {
        for (x = 0; x < city->xC; x += 2) {
            char c = (*(char **) &city->x10)[city->xC * z + x];
            if ((c & 0x70) == 0x10) {
                ++*p;
                if (c & 4) {
                    ++*p2;
                }
            }
        }
    }
}

BtCityInfo4 *func_battle_01F441A0(BtCity *city)
{
    struct Cb { char v[6]; } *p = (struct Cb *) city->x18;
    int i, n = city->x14;
    for (i = 0; i < city->x14; i++, p++) {
        if (p->v[0] == 0x12) {
            return (BtCityInfo4 *) p;
        }
    }
    return NULL;
}

int func_battle_01F441F0(BtCity *city, int b, int c, int d)
{
    city->x20 = 0x15;
    return func_battle_01F44210(city, (BtCityInfo5 *) b, c, d);
}

int func_battle_01F44210(BtCity *city, BtCityInfo5 *self, int c, int d)
{
    int n = func_battle_01F442F0(city, self, NULL);
    int *t = (int *) func_0014A420(n * 4);
    int i;
    func_battle_01F442F0(city, self, (void *) t);
    func_battle_01F400F0((void *) t, n);
    for (i = 0; i < d && i < n; i++) {
        ((int *) c)[i] = t[i];
    }
    func_0014A530(t);
    return i;
}

int func_battle_01F442F0(BtCity *arg0, short *arg1, int *arg2)
{
    int i;
    int n = 0;
    struct Ref *r = (struct Ref *) arg0->x18;
    for (i = 0; i < arg0->x14; i++, r++) {
        if (r->a == arg0->x20 && r->x >= arg1[0] && r->x < arg1[2] && r->z >= arg1[1] && r->z < arg1[3]) {
            if (arg2 != NULL) {
                arg2[n] = i;
            }
            n++;
        }
    }
    return n;
}

void func_battle_01F44390(BtCity *city2, float f)
{
    func_001433A8("btCityBreakWhole(city:%p,rate:%g\n", city2, f);
    func_battle_01F44460(city2, 1.0f - f, 2);
}

void func_battle_01F443F8(BtCity *city2, float f)
{
    func_001433A8("btCityDestroyWhole(city:%p,rate:%g\n", city2, f);
    func_battle_01F44460(city2, 1.0f - f, 1);
}

struct Bm { char pad[0x28]; short w, h; };
void func_battle_01F44460(BtCity *arg0, float arg2, int arg1)
{
    struct Bm *m = (struct Bm *) arg0->x8;
    int n = m->w * m->h;
    int *t = func_0014A420(n * 4);
    float a;
    int i, k, on, x, z;
    unsigned char *p;

    if (t != NULL) {
        func_00152A90(t, n);
    }
    a = 0.0f;
    for (i = 0; i < n; i++) {
        k = t != NULL ? t[i] : i;
        z = k / m->w;
        x = k % m->w;
        z *= 2;
        x *= 2;
        p = *(unsigned char **) &arg0->x10 + (arg0->xC * z + x);
        if (*p & 4) {
            continue;
        }
        switch (*p & 0x70) {
        default:
            func_001051D0("btcity.c", 0x2E3, "0");
            continue;
        case 0x10:
            on = arg1 & 1;
            break;
        case 0x20:
        case 0x30:
        case 0x40:
        case 0x50:
            on = arg1 & 2;
            break;
        case 0x00:
        case 0x60:
            continue;
        }
        if (!on) {
            continue;
        }
        a += arg2;
        if (a >= 1.0f) {
            a -= 1.0f;
        } else {
            p[0] |= 4;
            p[1] |= 4;
            p[arg0->xC] |= 4;
            p[arg0->xC + 1] |= 4;
        }
    }
    if (t != NULL) {
        func_0014A530(t);
    }
}
