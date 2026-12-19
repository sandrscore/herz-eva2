#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 586 to 588: eating at school, by taste, hunger and time of day. */

#define FOOD_TRACE() func_001433A8("../im/im0586.c-%d\n", __LINE__)

typedef struct Food {
    int v[6];                       /* by stat: 1 food, 2 water, 3 sleep */
} Food;

/* A thing that stands on the map (unk). */
typedef struct Thing {
    int x0;
    struct {
        short x, z;
    } pos[23];                      /* +0x04 by person */
    unsigned short id;              /* +0x60 */
} Thing;

int D_free_01F7D330[3][5] = {{0, 1, 2, 3, 4}, {2, 2, 3, 3, 4}, {2, 3, 4, 4, 4}};
int D_free_01F7D370[3][5] = {{1, 2, 3, 0, 3}, {2, 3, 4, 1, 4}, {3, 4, 4, 2, 4}};
Food D_free_01F7D3B0[5] = {{0, 70, 40, 20}, {0, 65, 40, 15}, {0, 60, 40, 10}, {0, 50, 40, 10}, {0, 45, 40, 10}};

int func_free_01F133B0(void)
{
    int h = func_0015AFE0();

    if (h >= 6 && h <= 10)
        return 0;
    if (h >= 11 && h <= 13)
        return 1;
    if (h >= 14 && h <= 17)
        return 2;
    if (h >= 18 && h <= 21)
        return 3;
    return 4;
}

int func_free_01F13418(int v)
{
    if (v <= 30)
        return 0;
    if (v <= 50)
        return 1;
    return 2;
}

int func_free_01F13440(int cid)
{
    if (cid == CP_SHINJI)
        return 0;
    return cid == CP_ASUKA ? 1 : 2;
}

int func_free_01F13460(int cid)
{
    int v = func_00180300(cid, 1);
    int chr = func_free_01F13440(cid);
    int satis = func_free_01F13418(v);
    int zone = func_free_01F133B0();
    int menu = D_free_01F7D370[satis][zone];

    func_001433A8("chrindex   =%d\nSatisIndex =%d\nTimeZone   =%d\niMenu      =%d\nFood       =%d\n",
                  chr, satis, zone, menu, D_free_01F7D330[chr][menu]);
    return D_free_01F7D330[chr][menu];
}

void func_free_01F13510(int cid, int food)
{
    func_00180388(cid, 1, D_free_01F7D3B0[food].v[1]);
    func_00180388(cid, 2, D_free_01F7D3B0[food].v[2]);
    func_001804A8(cid, 3, D_free_01F7D3B0[food].v[3]);
}

#ifdef NON_MATCHING /* register and order of the two-step selection of the line */
void func_free_01F13588(Im *im)
{
    int v, n, k;

    im->food = func_free_01F13460(im->act);
    func_free_01F13810(im->act, im->food);
    if (im->kind) {
        int act;

        v = func_00180300(im->act, 1);
        act = im->act;
        n = v >= 50 ? 1 : 2;
        if (v < 20)
            n = 3;
        func_free_01F02C38(im, act, n, act, 0);
    }
    imMotionAuto(im->act, 0x1000390);
    func_free_01F052D0(im->act, 0x1000390);
    func_free_01F02098(im, 180);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    func_free_01F13510(im->act, im->food);
    imFadeIn(im);
    func_free_01F052E8(im->act, 0x5000390);
    imMotionAuto(im->act, 0x1000360);
    if (im->kind) {
        v = func_00180300(im->act, 1);
        k = v >= 70 ? 4 : 5;
        if (v < 40)
            k = 6;
        func_free_01F02C38(im, im->act, k, im->act, 0);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im0586", func_free_01F13588);
#endif

/* Eating together. */
void func_free_01F136D0(Im *im)
{
    int n;

    imFadeInTrap(im);
    func_free_01F038B0(im, 0);
    func_free_01F02C38(im, im->act, 1, im->act, im->pas);
    func_free_01F052E8(im->pas, 0x4000390);
    func_free_01F038B0(im, 1);
    func_free_01F02C38(im, im->pas, 2, im->pas, im->act);
    func_free_01F038E8(im, 0);
    func_free_01F02C38(im, im->act, 3, im->act, 0);
    func_free_01F038E8(im, 1);
    func_free_01F13810(im->act, im->food);
    imMotionAuto(im->act, 0x2000390);
    func_free_01F052E8(im->pas, 0x2000390);
    func_free_01F02098(im, 180);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    func_free_01F13510(im->act, im->food);
    func_free_01F13510(im->pas, im->food);
    imFadeIn(im);
    func_free_01F05488(im->act, im->pas, 0x5000390);
    n = im->food + 4;
    func_free_01F02C38(im, im->act, n, im->act, 0);
}

/* Show the food in the hand and on the nearest table. */
void func_free_01F13810(int cid, int food)
{
    Thing *list[16];
    Vec4 pos;
    int left = 0;
    int table;
    int i, n, x, z, d, min, no;
    Thing *near;

    fmCharaGimmickRewriteClear(cid);
    func_001433A8("FoodGimick(%d,%d)\n", cid, food);
    switch (food) {
    case 0:
    case 1:
    case 2:
    case 3:
        left = 0x7C;
        break;
    case 4:
        left = 0x7A;
        break;
    }
    func_001433A8("LeftHandObj = %d\n", left);
    fmCharaGimmickRewriteSet(cid, 0x7C, left);
#line 480
    FOOD_TRACE();
    table = 0;
    n = func_free_01F494F8(cid, 0x2E1, list, 16);
    if (n > 0) {
#line 488
        FOOD_TRACE();
        near = 0;
        min = 0x7FFFFFFF;
        fmCharaPosGet(cid, &pos);
        x = pos.x * 100.0f;
        z = pos.z * 100.0f;
        for (i = 0; i < n; i++) {
            int dx = list[i]->pos[cid].x - x;
            int dz = list[i]->pos[cid].z - z;

            d = dx * dx + dz * dz;
            if (d < min) {
                min = d;
                near = list[i];
            }
        }
#line 505
        FOOD_TRACE();
        if (near) {
#line 509
            FOOD_TRACE();
            if (near->id >= 0xF6 && near->id <= 0xFD) {
#line 521
                FOOD_TRACE();
                no = near->id - 0xF6;
                func_001433A8("テーブル%d番\n", no);
                switch (food) {
                case 0:
                    table = no + 0xFE;
                    break;
                case 1:
                    table = no + 0xF6;
                    break;
                case 2:
                    table = no + 0x106;
                    break;
                case 3:
                    table = no + 0x10E;
                    break;
                case 4:
                default:
                    table = 0;
                    break;
                }
            }
        }
    }
    func_001433A8("TableObj = %d\n", table);
    fmCharaGimmickRewriteSet(cid, 0xF6, table);
}
