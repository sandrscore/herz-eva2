#include "common.h"
#include "desktop_start.h"

/* The save file each scenario starts from, and its name. */

typedef struct OptionSet {
    int v[16];
} __attribute__((aligned(8))) OptionSet;

typedef struct Scenario {
    const char *file;
    const char *name;
} Scenario;

extern OptionSet D_0038DA78;                                    /* option.c: the settings */
extern void func_00159D40(const char *name);                    /* load a save */
extern void func_001051D0(const char *file, int line, const char *expr);

enum { eCompleteMax = 28 };

Scenario D_title_01F03B80[eCompleteMax] = {
    {"game/s000.dat", ""},
    {"game/s001.dat", "使徒、襲来"},
    {"game/s002.dat", "アスカ、来日"},
    {"game/s003.dat", "レイ、心のむこうに"},
    {"game/s005.dat", "女の戦い"},
    {"game/s004.dat", "最後のシ者"},
    {"game/s006.dat", "アナザー・ワールド"},
    {"game/s008.dat", "トウジふたたび"},
    {"game/s009.dat", "ＶＳ．ゼーレ"},
    {"game/s007.dat", "エンジェルバスター"},
    {"game/s010.dat", "シバムラティックバランス"},
    {"game/s011.dat", "人類補完計画"},
    {"game/s012.dat", "補完される心"},
    {"game/s013.dat", "補完される心"},
    {"game/s014.dat", "補完される心"},
    {"game/s015.dat", "補完される心"},
    {"game/s016.dat", "補完される心"},
    {"game/s017.dat", "補完される心"},
    {"game/s018.dat", "補完される心"},
    {"game/s019.dat", "補完される心"},
    {"game/s020.dat", "補完される心"},
    {"game/s021.dat", "補完される心"},
    {"game/s022.dat", "補完される心"},
    {"game/s023.dat", "補完される心"},
    {"game/s024.dat", "補完される心"},
    {"game/s025.dat", "補完される心"},
    {"game/s026.dat", "補完される心"},
    {"game/s027.dat", "補完される心"},
};

/* Start a scenario: load its save, but keep the player's settings. */
void func_title_01F03580(int complete)
{
    OptionSet opt = D_0038DA78;

#ifdef EVA2_DESKTOP
    desktop_cheats_off();
#endif
    func_00159D40(D_title_01F03B80[complete].file);
    D_0038DA78 = opt;
}

const char *func_title_01F03638(int complete)
{
    if (!(complete < eCompleteMax))
        func_001051D0("scenario.c", 87, "complete<eCompleteMax");
    return D_title_01F03B80[complete].name;
}
