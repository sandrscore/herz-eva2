#include "common.h"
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

INCLUDE_ASM("asm/prog/free/nonmatchings/fm2d", func_free_01F79E78);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm2d", func_free_01F79FC8);

int func_free_01F7A048(int cid)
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

INCLUDE_ASM("asm/prog/free/nonmatchings/fm2d", fm2DMyRoom);

int func_free_01F7A268(int uid)
{
    if (func_0015CFF0(uid)) {
        int current = func_0015D170(uid);
        int maximum = func_0015D150(uid);
        func_001433A8("%s->%d/%d\n", func_0015D7F8(uid), current, maximum);
        return current * 100 / maximum;
    }
    return 0;
}

const char *func_free_01F7A300(void)
{
    switch (func_0015C830()) {
    case 1:
        return "軽微";
    case 2:
        return "中規模";
    case 3:
        return "甚大";
    case 4:
        return "壊滅的";
    default:
        return "未定義";
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm2d", func_free_01F7A380);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm2d", func_free_01F7A5A0);

void func_free_01F7A798(int sheet, int first, int last, int priority)
{
    func_0016A3D8(sheet, first, last, -1, priority);
}

void func_free_01F7A7B8(int id)
{
    int frame;
    func_00169B08(id, 36, 0, 112);
    for (frame = 1; frame <= 36; frame++) {
        func_0016A928(1, frame);
        hhTaskTrans();
    }
}

void func_free_01F7A810(int id)
{
    int frame;
    func_00169B08(id, 36, 112, 0);
    for (frame = 1; frame <= 36; frame++) {
        func_0016A928(0, frame);
        hhTaskTrans();
    }
}

void func_free_01F7A868(void)
{
    func_0016A4C8();
}
