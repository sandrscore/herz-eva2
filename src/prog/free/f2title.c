#include "common.h"
#include "fmmap.h"

static inline void show_at_requirement(void)
{
    char text[64];

    func_free_01F4AEC0();
    func_001507C8(text, "ΑΤを%D以上に上げてください。", func_free_01F401F8());
    func_0014FC38(text);
    func_free_01F4AEF0();
}

void func_free_01F75EB0(void)
{
    show_at_requirement();
    return;
}

void func_free_01F75EF8(void)
{
    int episode = func_0015C948();
    int scenario = func_0015C928();
    func_001433A8("Scenario %d Episode %d\n", scenario, episode);
    if (scenario && episode) {
        int archive = func_001509E0("game/subtitle.har");
        int day;
        fv2dTitleBack_main(scenario, episode);
        day = func_free_01F1E6A8();
        if (day > 0)
            func_free_01F762E8(day);
        func_00150A50(archive);
        if (scenario == 1)
            func_free_01F40A40(func_free_01F75EB0, 1);
        func_free_01F40230();
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2title", fv2dTitleBack_main);

void func_free_01F762E8(int day)
{
    int frame;
    int *sprites = func_00183338(day, 48);
    func_00183528(sprites);
    func_00169BE0("SkipDaysDisplay", 4, 48);
    frame = 0;
    do {
        frame++;
        hhTaskTrans();
    } while (frame < 180 && (frame < 60 || !(D_00215804 & 0xFF)));
    func_00169C48(4, 48);
    func_00183588(sprites);
}
