#include "common.h"
#include "battle.h"

void func_battle_01F48978(void)
{
    HHTex *ret_6;
    int n;

    n = func_00130BF8((char *) D_battle_01F64270, 0);
    D_battle_01FDE328 = n;
    D_battle_01FDE32C = func_00130DE8((HHTex *) n, 0);
    D_battle_01FDE330 = func_00130E10((HHTex *) D_battle_01FDE328, 0);
    ret_6 = func_00130BF8((char *) D_battle_01F642B0, 0);
    D_battle_01FDE324 = ret_6;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F489F0);

void func_battle_01F48A20(BtUobj *uobj)
{
    func_001BD148(uobj, 0, 0x1C);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F48A40);

void func_battle_01F48C78(Bt104Info *self)
{
    int n;
    int n2;
    int n3;

    n3 = self->x18;
    if (n3 != 0) {
        func_battle_01F498D8((void *) n3);
    }
    n = self->x14;
    if (n != 0) {
        func_battle_01F498D8((void *) n);
    }
    n2 = self->x8;
    if (n2 != 0) {
        hhObjectDestroy((HHObject *) n2);
    }
}

void func_battle_01F48CD8(BtUobj *uobj, HHObject *obj)
{
    BtGaugeInfo3 *info;
    BtGaugeInfo3 *info2;

    if (uobj->x0 & 0x20) {
        func_001214E0(uobj->xC, obj);
        func_001214E0(uobj->x10, obj);
    } else {
        func_001214E0(uobj->x8, obj);
        info2 = uobj->x14;
        if (info2 != NULL) {
            func_battle_01F498F0(info2, obj);
        }
        info = uobj->x18;
        if (info != NULL) {
            func_battle_01F498F0(info, obj);
        }
    }
}

void func_battle_01F48D78(BtUobj *uobj, int b)
{
    func_001525E8(&uobj->x4, b);
    func_battle_01F48DA8(uobj);
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
void func_battle_01F48DA8(BtUobj *arg0)
{
    float s = btSin(arg0->x4);
    float c = btCos(arg0->x4);
    int x, y;
    if (arg0->x0 & 0x20) {
        x = c * 24.0f;
        x -= 8;
        y = s * 24.0f;
        y -= 8;
        btObjPosSet(arg0->xC, x, y);
        x = c * 63.0f;
        x -= 0x1F;
        y = s * 43.0f;
        y -= 0xB;
        btObjPosSet(arg0->x10, x, y);
    } else {
    x = c * 57.0f;
    x -= 0x1B;
    y = s * 45.0f;
    y -= 0xF;
    btObjPosSet(arg0->x8, x, y);
    y += D_battle_01FDE330 + 2;
    if (arg0->x14 != NULL) {
        func_battle_01F49930((BtGaugeInfo4 *) arg0->x14, x, y);
    }
    if (arg0->x18 != NULL) {
        func_battle_01F49930((BtGaugeInfo4 *) arg0->x18, x, y);
    }
    }
}

void func_battle_01F48FD8(BtUobj *uobj, float g0)
{
    BtGaugeInfo3 *info;

    info = uobj->x14;
    if (info != NULL) {
        func_battle_01F499A8((BtGaugeInfo *) info, g0);
    }
}

void func_battle_01F49008(BtUobj *uobj, float g0)
{
    func_battle_01F499A8((BtGaugeInfo *) uobj->x18, g0);
}

void func_battle_01F49020(BtUobj *uobj, int b)
{
    int n;

    if (b != 0) {
        uobj->x0 = uobj->x0 | 2;
    } else {
        uobj->x0 = uobj->x0 & ~2;
    }
    func_battle_01F490C8(uobj);
}

void func_battle_01F49058(BtUobj *uobj, int b)
{
    int n;

    if (b != 0) {
        uobj->x0 = uobj->x0 | 4;
    } else {
        uobj->x0 = uobj->x0 & ~4;
    }
    func_battle_01F490C8(uobj);
}

void func_battle_01F49090(BtUobj *uobj, int b)
{
    int n;

    if (b != 0) {
        uobj->x0 = uobj->x0 | 1;
    } else {
        uobj->x0 = uobj->x0 & ~1;
    }
    func_battle_01F490C8(uobj);
}

void func_battle_01F490C8(BtUobj *uobj)
{
    BtGaugeInfo3 *info;
    BtGaugeInfo3 *info2;
    HHObject *obj;
    int n;
    int n2;
    int n3;

    obj = uobj->x8;
    n = uobj->x0 & 1;
    if (obj != NULL) {
        func_001213D8(obj, n);
    }
    info = uobj->x14;
    if (info != NULL) {
        n2 = 0;
        if (n != 0) {
            n2 = (uobj->x0 & 6) == 2;
        }
        func_battle_01F49978((BtGaugeInfo *) info, n2);
    }
    info2 = uobj->x18;
    if (info2 == NULL) {
        return;
    }
    n3 = (n != 0) && (uobj->x0 & 4);
    func_battle_01F49978((BtGaugeInfo *) info2, n3);
}

void func_battle_01F49168(BtUobj *uobj, HHObject *obj)
{
    BtGaugeInfo3 *info;
    BtGaugeInfo3 *info2;
    HHObject *obj2;
    HHObject *obj3;

    obj2 = uobj->xC;
    if (obj2 != NULL) {
        func_00134038(*(void **) obj2->work, (unsigned int) obj);
    }
    obj3 = uobj->x10;
    if (obj3 != NULL) {
        func_00134038(*(void **) obj3->work, (unsigned int) obj);
    }
    info = uobj->x14;
    if (info != NULL) {
        func_battle_01F499B0((BtGaugeInfo6 *) info, obj);
    }
    info2 = uobj->x18;
    if (info2 != NULL) {
        func_battle_01F499B0((BtGaugeInfo6 *) info2, obj);
    }
}

void func_battle_01F491F8(BtUobj *uobj, int b)
{
    int n;
    int n2;

    func_00123280(uobj->x8, b);
    n2 = uobj->x14;
    if (n2 != 0) {
        func_battle_01F49990((HHObject *) n2, b);
    }
    n = uobj->x18;
    if (n != 0) {
        func_battle_01F49990((HHObject *) n, b);
    }
}

void func_battle_01F49268(int a, int b)
{

}

void func_battle_01F49270(void)
{
    func_battle_01F49488();
    func_battle_01F48978();
    func_battle_01F492A8();
    func_battle_01F489F0();
    func_battle_01F49520();
}

void func_battle_01F492A8(void)
{
    struct Uo { int x[8]; } s;
    int ang, b;
    HHObject *o;
    float x, y;
    int i, k;
    x = 256.0f;
    y = 224.0f;
    o = hhObjectCreate();
    func_00122A40(o, 0x700);
    btObjPosSet(o, x, y);
    for (i = 0; i < 14; i++) {
        func_battle_01F48A40((BtUobj *) &s, ((int *) D_battle_01F63BA0)[i], func_0010CC00(9));
        func_battle_01F48CD8((BtUobj *) &s, o);
        func_battle_01F49090((BtUobj *) &s, 1);
        do {
            hhTaskTrans();
            if (func_battle_01F3E670(&ang, &b) != 0) {
                x += btCos(ang);
                y += btSin(ang);
                btObjPosSet(o, (int) x, (int) y);
                func_battle_01F48D78((BtUobj *) &s, ang);
            }
            k = func_battle_01F3E770(0x60);
        } while (k == 0);
        func_battle_01F48C78((Bt104Info *) &s);
        if (k & 0x40) {
            break;
        }
    }
    hhObjectDestroy(o);
}
