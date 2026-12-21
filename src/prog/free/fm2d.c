#include "common.h"
#include "shell.h"
#include "fmmap.h"

extern ModelSet *D_free_01FEA098;

void func_free_01F79D18(void)
{
    D_free_01FEA098 = NULL;
}

static inline void close_map_view(void)
{
    func_free_01F79E10();
}

void func_free_01F79D28(void)
{
    close_map_view();
    return;
}

void func_free_01F79D48(int show)
{
    if (D_free_01FEA098)
        func_0016CBC8(D_free_01FEA098, show);
}

static inline void load_map_models(int map)
{
    char name[32];
    D_free_01FEA098 = NULL;
    func_001BE248(name, "map/map%02d.har", map);
    if (func_00114A30(name) > 0) {
        func_00138580(3, 1);
        D_free_01FEA098 = func_0016C8B0(name);
        func_free_01F41048();
        func_free_01F40D00(0);
        func_free_01F79D48(1);
        func_00138648(3, 20);
        func_free_01F74830();
    }
}

void func_free_01F79D80(int map)
{
    load_map_models(map);
    return;
}

static inline void release_map_models(void)
{
    func_free_01F748D0();
    func_00138580(3, 20);
    func_free_01F41048();
    if (D_free_01FEA098)
        func_0016CA90(D_free_01FEA098);
    D_free_01FEA098 = NULL;
    func_00138648(3, 1);
}

void func_free_01F79E10(void)
{
    release_map_models();
    return;
}

int func_free_01F79E78(int cid)
{
    int result = 0;
    int map = func_free_01F4D128(cid);
    int initial = fcAIStatePrevInitalIMGet(cid);
    int previous = fcAIStatePrevActselMap(cid);

    switch (map) {
    case 33:
        fm2DMyRoom(cid, 33);
        if (func_free_01F38D60()) {
            func_free_01F40AF8();
            hhTaskTrans();
        }
        return 31;
    case 34:
        fm2DMyRoom(cid, 34);
        if (func_free_01F38D60()) {
            func_free_01F40AF8();
            hhTaskTrans();
        }
        return 32;
    case 27:
    case 39:
        while (1) {
            func_free_01F40AF8();
            hhTaskTrans();
        }
    default:
        if (previous == map && initial == 1) {
            result = 32;
            fcAIStatePrevActselMapSet(cid, 32);
        }
    }
    return result;
}

static inline int use_gateway(int cid, int map, int destination)
{
    int gateway = func_free_01F439C8(map, destination, cid);
    int result = 0;
    if (gateway >= 0)
        result = func_free_01F43C18(cid, map, gateway);
    return result;
}

int func_free_01F79FC8(int cid, MovePlan *plan, int mode)
{
    int map = func_free_01F4D128(cid);
    if (plan->map == map)
        return 0;
    return use_gateway(cid, map, plan->map);
}

void func_free_01F7A048(int cid)
{
    return fmAutoMoveDone(cid, 0);
}

int func_free_01F7A060(int map)
{
    return 0;
}

int func_free_01F7A068(int map)
{
    return 1;
}

int func_free_01F7A070(int map)
{
    return 1;
}

void fm2DMyRoom(int cid, int map)
{
    Im *im = _fcAIStateIMArgGet(cid, __FUNCTION__);
    int number = im->number;
    int archive, sprite, i;

    im->number = 920;
    archive = func_001509E0("game/myroom.har");
    switch (map) {
    case 33:
        sprite = func_0014B898("myroom01", 0x4000, 0x4000, 48);
        break;
    case 34:
        sprite = func_0014B898("myroom02", 0x4000, 0x4000, 48);
        break;
    default:
        sprite = -1;
    }
    if (sprite != -1) {
        func_00169BB0(4);
        func_0014B410(sprite);
        func_00169BE0(__FUNCTION__, 4, 48);
        func_free_01F74830();
    }
    for (i = 1; i <= 5; i++)
        func_free_01F40530(cid, i, 0);
    func_free_01F3B170(im, 360);
    for (i = 1; i <= 5; i++)
        func_00180388(cid, i, 60);
    func_free_01F40580(cid);
    func_00152ED8(cid);
    func_free_01F4AF28();
    switch (map) {
    case 33:
        func_0014FC38(" しばらく、自宅ですごした　");
        break;
    case 34:
        func_0014FC38(" しばらく、自室ですごした　");
        break;
    default:
        func_0014FC38(" しばらく、どこかですごした　");
    }
    if (sprite != -1) {
        func_free_01F748D0();
        func_00169C48(4, 48);
        func_0014B988(sprite);
    }
    func_00150A50(archive);
    im->number = number;
    func_free_01F4AF58();
}
