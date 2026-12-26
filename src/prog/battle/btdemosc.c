#include "common.h"
#include "desktop_place.h"
#include "battle.h"

void func_battle_01F4FF60(int a, int b, int c)
{
    func_battle_01F4FFD0(D_battle_01FE2130, a, b, c);
}

void func_battle_01F4FF90(int a)
{
    func_battle_01F50128(D_battle_01FE2130, a);
}

void func_battle_01F4FFB0(void)
{
    func_battle_01F500F8(D_battle_01FE2130);
}

void func_battle_01F4FFD0(BtDemoscInfo *self, int b, int c2, int d)
{
    self->x8 = func_00130BF8("demo.hpt", 0);
    self->x0 = hhObjectCreate();
    self->xC = func_battle_01F50140();
    hhObjectGroupMasterSet((HHObject *) self->xC, self->x0);
    self->x10 = func_battle_01F501A0();
    self->x14 = NULL;
    switch (b) {
    default:
        func_001051D0("btdemosc.c", 0x6A, "0");
    case 0:
        func_battle_01F50230(self->x10, c2, d);
        break;
    case 1:
        self->x14 = func_battle_01F502F8(self->x10, 0);
        break;
    case 2:
        self->x14 = func_battle_01F502F8(self->x10, 1);
        break;
    }
    hhObjectGroupMasterSet(self->x10, self->x0);
    if (self->x14 != NULL) {
        hhObjectGroupMasterSet(self->x14, self->x0);
    }
}

void func_battle_01F500F8(BtDemoscInfo *self)
{
    hhObjectDestroy(self->x0);
    func_00130728((HHTex *) self->x8);
}

void func_battle_01F50128(BtDemoscInfo *self, int b)
{
    func_001213D8(self->x0, b);
}

int func_battle_01F50140(void)
{
    HHObject *obj;

    PLACE(HUD_LEFT);
    obj = func_battle_01F573C0(0x72, "demo_liv", 0, 0x80808080);
    PLACE(MIDDLE);
    obj->pos[0] = 15.0f;
    obj->pos[1] = 24.0f;
    obj->flags |= 0x440000;
    return (int) obj;
}

HHObject *func_battle_01F501A0(void)
{
    HHObject *o = func_battle_01F573C0(0x72, "demo_p00", 0, 0x80808080);
    int x = 0x1F6 - func_battle_01F57518(o);
    int y = 0x1AC - func_battle_01F57538(o);
    PLACE_OBJECT(o, HUD_RIGHT);
    btObjPosSet(o, x, y);
    return o;
}

void func_battle_01F50230(HHObject *obj, int b2, int c2)
{
    char b[16];
    short r[4];
    int i;
    func_0012B7A0(obj);
    r[0] = 4;
    r[1] = 3;
    func_001BE248(b, "%c-%02d", b2 + 'A', c2);
    for (i = 0; b[i] != 0; i++) {
        func_battle_01F57558(obj, func_battle_01F54840(b[i]), (void *) r, 0x80808080);
        r[0] = r[2] + 2;
    }
    func_0012B4A8(obj);
}

HHObject *func_battle_01F502F8(HHObject *obj, int b)
{
    HHObject *n;

    n = func_battle_01F573C0(0x71, (char *) D_battle_01F64240, b, 0x80808080);
    n->pos[0] = 0.0f;
    n->pos[1] = 0.0f;
    n->flags |= 0x440000;
    func_001214E0(n, obj);
    return n;
}

HHObject *func_battle_01F50368(void)
{
    HHObject *o = hhPrimCreate(0x73);
    int x, y;
    int w;
#ifdef EVA2_DESKTOP
    int more = (desktop_margin() + 49) / 50 * 50;               /* the same grid further out */
#else
    enum { more = 0 };
#endif
    func_0012B7A0(o);
    for (w = 0, y = -75; y < 448; w += 50, y += 100) {
        hhPrimAddFLine(o, 0 - more, y, 512 + more, y, 0x20808080);
        hhPrimAddFLine(o, 0 - more, y + 1, 512 + more, y + 1, 0x20808080);
    }
    y -= 100;
    w -= 50;
    for (x = 13 - w - more; x < 512 + w + more; x += 50) {
        if (x >= 13 - more && x < 512 + more) {
            hhPrimAddFLine(o, x, 0, x, 448, 0x20808080);
            hhPrimAddFLine(o, x + 1, 0, x + 1, 448, 0x20808080);
        }
        hhPrimAddFLine(o, x, -75, x + w, y, 0x20808080);
        hhPrimAddFLine(o, x + 1, -75, x + w + 1, y, 0x20808080);
        hhPrimAddFLine(o, x, -75, x - w, y, 0x20808080);
        hhPrimAddFLine(o, x + 1, -75, x - w + 1, y, 0x20808080);
    }
    func_0012B4A8(o);
    return o;
}

HHObject *func_battle_01F50538(int a)
{
    HHObject *n;

    n = func_battle_01F50368();
    hhObjectDrawPrioSet(n, a);
    return n;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemosc", D_battle_01F75B90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemosc", D_battle_01F75BA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemosc", D_battle_01F75BB8);

void func_battle_01F50578(void)
{
    int cur = 0, day = 1, map = 0, area = 0;
    int m = func_0014DAB0(0x4000, 0x4000, 0xF, 4, -1);
    while (1) {
        func_0014E3C0(m);
        func_0014DD50(m, "●表示");
        func_0014DD50(m, "　マップ:%s", ((int *) D_battle_01F63F78)[map]);
        func_0014DD50(m, "　エリア１:%c", area + 'A');
        func_0014DD50(m, "　エリア２:%d", day);
        cur = func_0014DDF8(m, cur);
        switch (cur) {
        case 0:
            func_0014E4A0(m);
            func_battle_01F4FF60(map, area, day);
            func_battle_01F3E7E8();
            func_battle_01F4FFB0();
            func_0014E438(m);
            break;
        case 1:
            if (++map >= 3) {
                map = 0;
            }
            break;
        case 2:
            if (++area >= 8) {
                area = 0;
            }
            break;
        case 3:
            if (++day >= 16) {
                day = 1;
            }
            break;
        default:
            goto end;
        }
    }
end:
    func_0014DC50(m);
}
