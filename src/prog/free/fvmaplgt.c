#include "common.h"
#include "fmmap.h"

/* Each map has one ambient light and three directional lights. */
struct MapLights {
    int count;
    unsigned char mode;
    char pad5[7];
    HHObject *object[64];
    HHLight *ambient[48];
    HHLight *directional[48][3];
    int on[48];
    int level[48];
};

typedef struct LightColor {
    float r, g, b, a;
} LightColor;

typedef struct LightData {
    float dir[4];
    LightColor color;
    float power;
} LightData;

struct HHLight {
    char pad[0xE4];
    LightData *work;
};

struct LightEdit {
    HHLight *light;
    LightColor *color;
};

extern struct MapLights D_free_01FD94C8;
extern unsigned char D_free_01FD94CC;
extern HHLight *D_free_01FD95D4[], *D_free_01FD9694[][3];
extern int D_free_01FD98D4[], D_free_01FD9994[];
extern HHObject *D_free_01FD9A58;
extern int D_free_01F8AED0[8][2], D_free_01F8AF10[];

static inline void map_light_set_callback(HHObject *self, void (*callback)(HHObject *, void *, int, int))
{
    if (self->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    self->note_func = callback;
    self->notemask |= 2;
}

#define SET_LIGHT_COMPONENT(edit, component, value) do { \
    *(edit)->color = (edit)->light->work->color; \
    (edit)->color->component = (value) / 1000.0f; \
    hhLightColorSet((edit)->light, &(edit)->color->r); \
} while (0)

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C120);

void func_free_01F5C390(HHObject *self, void *param, int mask, int arg)
{
    if (mask != 2)
        return;
    if (self->userparam)
        func_0014A530(self->userparam);
}

void func_free_01F5C3C0(HHObject *self)
{
    D_free_01FD94C8.object[D_free_01FD94C8.count++] = self;
    if (!self->userparam) {
        self->userparam = func_0014A740(0xA00, 1);
        map_light_set_callback(self, func_free_01F5C390);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0E90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0EA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0EB0);

HHObject *func_free_01F5C450(int index)
{
    if (index < 0 || index >= D_free_01FD94C8.count)
        func_001051D0("fvmaplgt.c", 0x16D, "index >= 0 && index < _env.DirchrNum");
    return D_free_01FD94C8.object[index];
}

void func_free_01F5C4C8(int map, int on)
{
    int i;

    D_free_01FD94C8.on[map] = on;
    for (i = 0; i < 8; i++)
        if (D_free_01F8AED0[i][0] == map)
            D_free_01FD94C8.on[D_free_01F8AED0[i][1]] = on;
}

int func_free_01F5C528(int map)
{
    return D_free_01FD98D4[map];
}

void func_free_01F5C540(void)
{
    int i;

    for (i = 47; i >= 0; i--)
        D_free_01FD94C8.on[i] = 0;
}

void func_free_01F5C578(int mode)
{
    D_free_01FD94CC = mode;
}

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5C588(HHObject *model)
{
    func_free_01F5C5B8(model, func_free_01F59880());
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C588);
#endif

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5C5B8(HHObject *model, int map)
{
    map = func_free_01F5D0C8(func_free_01F6FAE8(map));
    func_0011E130((HHModel *)model, 3, D_free_01FD95D4[map]);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C5B8);
#endif

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5C608(float *r, float *g, float *b)
{
    func_free_01F5C658(func_free_01F59880(), r, g, b);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C608);
#endif

void func_free_01F5C658(int map, float *r, float *g, float *b)
{
    LightColor color = D_free_01FD95D4[map]->work->color;

    *r = color.r;
    *g = color.g;
    *b = color.b;
}

/* Old EE as corrupts the HI16 at 0x01F5C6CC after the colour copy above. */
__asm__(".align 3");

void func_free_01F5C6B0(HHLight *light, int map)
{
    LightColor color;

    if (map == 15)
        map = 14;
    color = D_free_01FD95D4[map]->work->color;
    hhLightColorSet(light, &color.r);
}

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5C710(HHObject *model)
{
    func_free_01F5C740(model, func_free_01F59880());
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C710);
#endif

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5C740(HHObject *model, int map)
{
    map = func_free_01F5D0C8(func_free_01F6FAE8(map));
    func_0011E130((HHModel *)model, 0, D_free_01FD94C8.directional[map][0]);
    func_0011E130((HHModel *)model, 1, D_free_01FD94C8.directional[map][1]);
    func_0011E130((HHModel *)model, 2, D_free_01FD94C8.directional[map][2]);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C740);
#endif

void func_free_01F5C7D8(HHLight *light, int map, int index)
{
    LightColor color = D_free_01FD9694[map][index]->work->color;
    float dir[4], power;

    func_00117CD8(D_free_01FD9694[map][index], dir);
    power = D_free_01FD9694[map][index]->work->power;
    hhLightColorSet(light, &color.r);
    hhLightDirectionSet(light, dir);
    func_00117DB0(light, power);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C890);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0EF8);

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5C968(void)
{
    func_0012E410("Free3DUpdate");
    func_free_01F5C9B8();
    func_free_01F5CA40();
    func_free_01F5CBA8();
    func_0012E5E0("Free3DUpdate");
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5C968);
#endif

void func_free_01F5C9B8(void)
{
    int i;

    for (i = 1; i < 48; i++) {
        int delta = D_free_01FD94C8.on[i] ? 66 : -66;

        D_free_01FD94C8.level[i] += delta;
        D_free_01FD94C8.level[i] = func_001523D8(D_free_01FD94C8.level[i], 0, 1000);
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5CA40);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5CBA8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5CE40);

int func_free_01F5CF98(int map, int kind)
{
    int level;

    if (D_free_01F8AF10[map])
        return kind == 4 ? 1000 : 0;
    level = func_free_01F6D6D8(kind);
    if (kind == 0)
        level = level * (1000 - D_free_01FD9994[map]) / 1000;
    if (kind == 4)
        level = level * D_free_01FD9994[map] / 1000;
    return level;
}

int func_free_01F5D068(int map)
{
    if (map == 35) {
        int current = func_free_01F59880();

        switch (current) {
        case 3:
        case 4:
        case 5:
            map = 37;
            break;
        case 6:
            map = 36;
            break;
        }
    }
    return func_free_01F5D0C8(map);
}

int func_free_01F5D0C8(int map)
{
    switch (map) {
    case 15:
        map = 14;
        break;
    case 27:
        map = 10;
        break;
    case 44:
        map = 45;
        break;
    }
    return map;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5D110);

void func_free_01F5D1D8(int value, LightEdit *edit)
{
    SET_LIGHT_COMPONENT(edit, r, value);
}

void func_free_01F5D240(int value, LightEdit *edit)
{
    SET_LIGHT_COMPONENT(edit, g, value);
}

void func_free_01F5D2A8(int value, LightEdit *edit)
{
    SET_LIGHT_COMPONENT(edit, b, value);
}

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5D310(int value, LightEdit *edit)
{
    func_00117DB0(edit->light, value / 1000.0f);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5D310);
#endif

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F30);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5D350);

void func_free_01F5D698(HHLight *light)
{
    func_free_01F5D350(light, NULL);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5D6B0);

void func_free_01F5E060(void)
{
    func_free_01F5D6B0(D_free_01FD94C8.object, D_free_01FD94C8.count);
}

void func_free_01F5E080(int value, float *out)
{
    *out = value / 1000.0f;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0FC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0FC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0FE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1000);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1020);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1050);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1060);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1078);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1088);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1098);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1108);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1118);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1128);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1140);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1150);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1168);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1180);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1198);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1200);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1218);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1228);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1240);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1258);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1270);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1288);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1308);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1310);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1320);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1330);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5E0A8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5E8E0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5ED80);

void func_free_01F5EF60(HHObject *self)
{
    hhObjectDestroy(self);
}

void func_free_01F5EF78(void)
{
    D_free_01FD9A58 = NULL;
}

#ifdef NON_MATCHING /* The last call compiles as a sibling call. */
void func_free_01F5EF88(void)
{
    func_free_01F5F078();
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmaplgt", func_free_01F5EF88);
#endif
