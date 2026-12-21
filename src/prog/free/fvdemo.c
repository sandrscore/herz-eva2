#include "common.h"
#include "fmmap.h"
#include "fvdemo.h"
#include "fvmap.h"
#include "game_assert.h"
#include "spim.h"

extern HHObject *D_free_01FE9BC0;

extern void func_001101D0(int bank);

/* A sound played by a motion note, with the pad vibration that goes with it. */
struct DemoSound {
    int se;
    int small, big, time;           /* +0x04 vibration */
    int x10;
    int loop;                       /* +0x14 keeps playing until note 0x109 */
};

extern struct DemoSound D_free_01F8D650[];

/* The caller ignores the result. */
#define set_vibration ((void (*)(int, int, int))func_0012A5B0)
extern int D_free_01FE9BB8, D_free_01FE9BBC;

static inline int object_visible(HHObject *obj)
{
    unsigned long long flags = *(unsigned long long *)&obj->i100;

    return (flags & (0x30ULL << 32)) == (0x10ULL << 32);
}

void func_free_01F70E28(HHObject *object, int *timer)
{
    if (--*timer <= 0) {
        func_0012A5B0(0, 0, 0);
        func_0012A5B0(0, 1, 0);
        hhObjectDestroy(object);
        D_free_01FE9BC0 = NULL;
    }
}

void func_free_01F70E90(HHObject *self, void *param, int mask)
{
    int i;
    if (!object_visible(self) || mask != 8)
        return;
    for (i = 0; i < hhObjectNoteCurrentCountGet(self); i++) {
        if (((unsigned short *)hhObjectNoteCurrentDataGet(self, i))[0] == 0x108) {
            int id = ((unsigned short *)hhObjectNoteCurrentDataGet(self, i))[1];
            if (!func_0017C548(2) && D_free_01F8D650[id].time) {
                if (!D_free_01FE9BC0)
                    D_free_01FE9BC0 = func_001171F8((void (*)(HHObject *, void *))func_free_01F70E28, NULL, &D_free_01FE9BBC);
                set_vibration(0, 0, D_free_01F8D650[id].small);
                set_vibration(0, 1, D_free_01F8D650[id].big);
                D_free_01FE9BBC = D_free_01F8D650[id].time;
            }
            if (D_free_01F8D650[id].loop)
                D_free_01FE9BB8 = func_0010FBB0(D_free_01F8D650[id].se | 0x8000);
            else
                func_0010FBB0(D_free_01F8D650[id].se);
        } else if (((unsigned short *)hhObjectNoteCurrentDataGet(self, i))[0] == 0x109) {
            if (D_free_01FE9BB8 != -1) {
                func_0010FEE0(D_free_01FE9BB8);
                D_free_01FE9BB8 = -1;
            }
        }
    }
}

/* The objects and motions of the demos, by number (1 to 5). */
extern struct DemoEntry {
    int object, motion;
} D_free_01F8E388[];
extern int D_001D7DA8;

/* The note callback is set on the object, or on what a motion link leads to. */
static inline void set_note_callback(HHObject *object, void (*callback)(), int mask)
{
    if (object->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    object->note_func = callback;
    object->notemask |= mask;
}

static inline void set_model_light(HHObject *node, int i, HHObject *light)
{
    func_0011E130(*(HHModel **)node->work, i, light);
}

int func_free_01F710B8(int index)
{
    HHObject *light[2];
    Vec4 first, second;
    int running;
    HHObject *object, *extra, *node, *map, *eva;
    int hidden, result;
    if (index < 1 || index > 5)
        return 1;
    D_free_01FE9BC0 = NULL;
    hidden = D_001D7DA8;
    D_001D7DA8 = 1;
    object = hhObjectGetByID(D_free_01F8E388[index].object);
#line 154 "fvdemo.c"
    ASSERT(object != NULL);
    if (!object)
        return 1;
    eva = hhObjectNodeFindByName(object, "EVA0");
    if (eva) {
        func_00135B10(eva, 0x802000);
        (*(HHObject **)eva->work)->i100 = 0x800000;
    } else {
        eva = hhObjectNodeFindByName(object, "EVD0");
        func_00135B10(eva, 0xA13000);
    }
    map = hhObjectNodeFindByName(object, "MAP0");
    if (map) {
        func_00135B10(map, 0x926000);
        set_model_light(map, 0, NULL);
        set_model_light(map, 1, NULL);
        set_model_light(map, 2, NULL);
        set_model_light(map, 3, NULL);
        func_0011F1A0(*(HHModel **)map->work, 1);
    }
    map = hhObjectNodeFindByName(object, "MAP1");
    if (map) {
        func_00135B10(map, 0x922000);
        set_model_light(map, 0, NULL);
        set_model_light(map, 1, NULL);
        set_model_light(map, 2, NULL);
        set_model_light(map, 3, NULL);
        func_0011F1A0(*(HHModel **)map->work, 0);
    }
    if (index == 2) {
        func_00127490(object, 0xEFF006);
        func_0013C838(0xFFFFFF);
        func_0013C858(200.0f, 5000.0f);
        hhLightColorRGBSet(func_00139138()->ambient, 0.17f, 0.17f, 0.14f);
    } else if (index == 3) {
        func_00127490(object, 0xEFF005);
        func_0013C838(0x1E1E1E);
        func_0013C858(1000.0f, 5000.0f);
        hhLightColorRGBSet(func_00139138()->ambient, 0.17f, 0.17f, 0.14f);
    } else {
        func_00127490(object, 0xEFF003);
        func_0013C838(0xFFFFFF);
        func_0013C858(200.0f, 5000.0f);
        hhLightColorRGBSet(func_00139138()->ambient, 0.17f, 0.17f, 0.14f);
    }
    result = func_00127490(object, D_free_01F8E388[index].motion);
#line 207
    ASSERT(result == TRUE);
    if (!result) {
        hhObjectDestroy(object);
        return 1;
    }
    light[0] = hhObjectNodeFindByName(object, "LI00");
    if (light[0] && eva)
        set_model_light(eva, 0, light[0]);
    light[1] = hhObjectNodeFindByName(object, "LI01");
    if (light[1] && eva)
        set_model_light(eva, 1, light[1]);
    extra = hhObjectNodeFindByName(object, "LI02");
    if (extra && eva)
        set_model_light(eva, 2, extra);
    extra = hhObjectNodeFindByName(object, "LI03");
    if (extra && eva)
        set_model_light(eva, 3, extra);
    running = 1;
    object->userparam = &running;
    set_note_callback(object, func_free_01F717E8, 1);
    for (node = func_00122A38(object); node != object; node = func_00122A38(node))
        set_note_callback(node->objtype == 0x4C4D ? *(HHObject **)node->work : node, func_free_01F70E90, 8);
    func_00127648(object);
    func_001213D8(object, 1);
    while (running) {
        if (index == 2) {
            float level;
            first.x = cosf(D_001D3A38 * PI * 2 / 10.0f);
            first.y = func_001B51E8(D_001D3A38 * PI * 2 / 10.0f);
            first.z = 0;
            hhLightDirectionSet((HHLight *)light[0], (float *)&first);
            second.x = -cosf(D_001D3A38 * PI * 2 / 10.0f);
            second.y = func_001B51E8(D_001D3A38 * PI * 2 / 10.0f);
            second.z = 0;
            hhLightDirectionSet((HHLight *)light[1], (float *)&second);
            level = first.x;
            if (level < 0)
                level = 0;
            hhLightColorRGBSet((HHLight *)light[0], level, level, level);
            hhLightColorRGBSet((HHLight *)light[1], level, level, level);
        }
        hhTaskTrans();
    }
    D_001D7DA8 = hidden;
    return 0;
}

static inline void stop_demo(HHObject *object)
{
    *(int *)object->userparam = 0;
    hhObjectDestroy(object);
    func_001213D8(object, 0);
    func_00139178(func_00139138(), 0);
    func_001382D8();
    func_001101D0(-1);
}

void func_free_01F717E8(HHObject *object)
{
    stop_demo(object);
    return;
}
