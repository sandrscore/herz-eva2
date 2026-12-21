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

/* Where a title picture puts its text, and how often it comes up in each chapter. */
extern struct TitleCard {
    signed char layout;             /* 1: bottom, 2: right, 4: vertical */
    signed char weight[11];
} D_free_01F8E530[];
extern signed char D_free_01F8E788[];

void fv2dTitleBack_main(int scenario, int episode)
{
    char name[80];
    int title = 0;
    int i, chapter, total, roll, layout, back, text, x, y, frame;
    if (episode == 1) {
        title = D_free_01F8E788[scenario];
    } else {
        switch (func_00167EE0()) {
        case 1:
            chapter = 0;
            break;
        case 2:
            chapter = 1;
            break;
        case 3:
            chapter = 2;
            break;
        case 4:
            chapter = 3;
            break;
        case 5:
            chapter = 4;
            break;
        case 6:
            chapter = 5;
            break;
        case 7:
            chapter = 6;
            break;
        case 8:
            chapter = 7;
            break;
        case 9:
            chapter = 8;
            break;
        case 10:
        default:
            chapter = 9;
            break;
        }
        total = 0;
        for (i = 11; i < 51; i++)
            if (!func_0015C848(i))
                total += D_free_01F8E530[i].weight[chapter];
        roll = func_0010CC00(total);
        for (i = 11; i < 51; i++) {
            if (func_0015C848(i))
                continue;
            roll -= D_free_01F8E530[i].weight[chapter];
            if (roll < 0) {
                title = i;
                break;
            }
        }
    }
    if (!title)
        title = func_0010CC00(39) + 11;
    layout = D_free_01F8E530[title - 1].layout;
    func_0015C868(title);
    func_001BE248(name, "st_t%02d", title);
    back = func_0014B898(name, 0, 0, 100);
    func_001BE248(name, "st_%c%02d", layout & 4 ? 'y' : 'x', episode);
    text = func_0014B898(name, 0, 0, 100);
    switch (layout) {
    case 1:
    case 5:
        x = 24;
        y = 424 - func_0014BA18(text);
        break;
    case 2:
    case 6:
        x = 488 - func_0014B9D8(text);
        y = 24;
        break;
    case 3:
    case 7:
        x = 488 - func_0014B9D8(text);
        y = 424 - func_0014BA18(text);
        break;
    case 0:
    case 4:
    default:
        y = 24;
        x = 24;
        break;
    }
    func_0014B5A0(text, x, y);
    func_0014B410(back);
    func_0014B410(text);
    func_00169BE0(__FUNCTION__, 4, 48);
    for (frame = 0; frame < 180; frame++) {
        hhTaskTrans();
        if (D_00215804 & 0xFF)
            break;
    }
    func_00169C48(4, 48);
    func_0014B988(text);
    func_0014B988(back);
}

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
