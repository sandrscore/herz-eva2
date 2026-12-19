#include "common.h"
#include "im.h"

/* The parts of the free mode, started in this order and ended in reverse, and the events
 * that come up when it starts. */

typedef struct System {
    void (*init)(void);
    void (*exit)(void);
    const char *name;
} System;

typedef struct GmHooks {
    int (*f0)(int cid);
    int (*place)(int cid);          /* where a person is */
    int (*here)(int place, int *id); /* who is at a place */
    void (*fC)(void);
} GmHooks;

extern int func_free_01F4BCE0(int cid);
extern int D_free_01FB6224;                 /* give up */

extern void func_free_01F40BE8(void);
extern void func_free_01F40C28(void);
extern void func_free_01F1E1C0(void);
extern void func_free_01F1E430(void);
extern void func_free_01F20178(void);
extern void func_free_01F20200(void);
extern void func_free_01F2FF90(void);
extern void func_free_01F6BC80(void);
extern void func_free_01F6BCD0(void);
extern void func_free_01F68598(void);
extern void func_free_01F68698(void);
extern void func_free_01F589B0(void);
extern void func_free_01F58AB0(void);
extern void func_free_01F61650(void);
extern void func_free_01F61730(void);
extern void func_free_01F72D08(void);
extern void func_free_01F72D50(void);
extern void func_free_01F79D18(void);
extern void func_free_01F79D28(void);
extern void func_free_01F41150(void);
extern void func_free_01F41380(void);
extern void func_free_01F4B0C0(void);
extern void func_free_01F4B120(void);
extern void func_free_01F4A0E0(void);
extern void func_free_01F4A198(void);
extern void func_free_01F43330(void);
extern void func_free_01F43360(void);
extern void func_free_01F43570(void);
extern void func_free_01F43590(void);
extern void func_free_01F55F90(void);
extern void func_free_01F55FC0(void);
extern void func_free_01F409D8(void);
extern void func_free_01F40A18(void);
extern void func_free_01F3E9E8(void);
extern void func_free_01F3EA48(void);
extern void func_free_01F3D9A0(void);
extern void func_free_01F3DA08(void);
extern void func_free_01F3B330(void);
extern void func_free_01F3B338(void);
extern void func_free_01F31B28(void);
extern void func_free_01F31E50(void);
extern void func_free_01F349F8(void);
extern void func_free_01F34B28(void);
extern void func_free_01F38DA0(void);
extern void func_free_01F38E38(void);
extern void func_free_01F37E80(void);
extern void func_free_01F380F8(void);
extern void func_free_01F30720(void);
extern void func_free_01F309E8(void);
extern void func_free_01F40180(void);
extern void func_free_01F401A8(void);
extern void func_free_01F302C8(void);
extern void func_free_01F302F0(void);

System D_free_01F7ECD0[27] = {
    {func_free_01F40BE8, func_free_01F40C28, "[bgm  ] ＢＧＭ管理"},
    {func_free_01F1E1C0, func_free_01F1E430, "[sys  ] 庵野監督"},
    {func_free_01F20178, func_free_01F20200, "[debug] デバッグシステム"},
    {func_free_01F2FF90, 0, "[shell] ゲームデータ"},
    {func_free_01F6BC80, func_free_01F6BCD0, "[view ] 属性データ"},
    {func_free_01F68598, func_free_01F68698, "[view ] ギミック(表示層)"},
    {func_free_01F589B0, func_free_01F58AB0, "[view ] マップ(表示層)"},
    {func_free_01F61650, func_free_01F61730, "[view ] キャラ(表示層)"},
    {func_free_01F72D08, func_free_01F72D50, "[view ] ２Ｄ表示関係"},
    {func_free_01F79D18, func_free_01F79D28, "[model] ２Ｄマップ関係"},
    {func_free_01F41150, func_free_01F41380, "[model] マップ(論理層)"},
    {func_free_01F4B0C0, func_free_01F4B120, "[model] キャラ(論理層)"},
    {func_free_01F4A0E0, func_free_01F4A198, "[model] ギミック(論理層)"},
    {func_free_01F43330, func_free_01F43360, "[model] 更新処理"},
    {func_free_01F43570, func_free_01F43590, "[model] マップスイッチ処理"},
    {func_free_01F55F90, func_free_01F55FC0, "[model] 移動パラメータ"},
    {func_free_01F409D8, func_free_01F40A18, "[Ctrl ] 遅延処理"},
    {func_free_01F3E9E8, func_free_01F3EA48, "[Ctrl ] 使徒エントリー"},
    {func_free_01F3D9A0, func_free_01F3DA08, "[Ctrl ] イベントエントリー"},
    {func_free_01F3B330, func_free_01F3B338, "[Ctrl ] 時間管理"},
    {func_free_01F31B28, func_free_01F31E50, "[Ctrl ] 起点選択"},
    {func_free_01F349F8, func_free_01F34B28, "[Ctrl ] ＮＰＣ処理"},
    {func_free_01F38DA0, func_free_01F38E38, "[Ctrl ] ＩＭフロー処理"},
    {func_free_01F37E80, func_free_01F380F8, "[Ctrl ] 各種定時処理"},
    {func_free_01F30720, func_free_01F309E8, "[Ctrl ] ＡＩコントローラ"},
    {func_free_01F40180, func_free_01F401A8, "[Ctrl ] もうだめぽ警告処理"},
    {func_free_01F302C8, func_free_01F302F0, "[Ctrl ] イロウル戦処理"},
};
GmHooks D_free_01F7EE18 = {func_free_01F4BCE0, func_free_01F4D128, func_free_01F4D168};

int func_free_01F1F990(int map)
{
    if (map < 34) {
        if (map >= 31)
            return 0;
    }
    return 1;
}

int func_free_01F1F9B8(void)
{
    if (!(D_001D3910 & 0x800)) {
        if (func_0015C948() >= 2 && func_0017F688() != 1) {
            func_free_01F75EF8();
            func_free_01F1F5B0();
        }
    }
}

int func_free_01F1FA18(void)
{
    int i, map;

    hhTaskTrans();
    func_00159448(&D_free_01F7EE18);
    for (i = 1; i < CP_MAX; i++)
        func_00153BF0(i);
    D_free_01FB6224 = 0;
    for (i = 0; i < 27; i++) {
        if (D_free_01F7ECD0[i].init)
            D_free_01F7ECD0[i].init();
        if (D_free_01FB6224) {
            do {
                if (D_free_01F7ECD0[i].exit)
                    D_free_01F7ECD0[i].exit();
            } while (i--);
            func_free_01F200E8();
            return 0;
        }
    }
    func_free_01F1F9B8();
    if (func_00164CA0(0xB25)) {
        func_00164C18(0xB25, 0);
        func_free_01F1FBF0();
        if (func_free_01F1E5B0()) {
            func_001433A8("Abort が成立しました。\n");
            hhTaskTrans();
            return 1;
        }
    }
    func_free_01F1EDE0();
    func_free_01F007A0();
    func_free_01F3BEB0();
    func_free_01F3CCF0();
    func_free_01F3D610();
    func_free_01F3D830();
    map = func_free_01F4D128(func_00159D20());
    func_free_01F4DAD0();
    func_free_01F435D8(map, 0, 1);
    for (i = 1; i < CP_MAX; i++)
        func_00155B40(i);
    if (func_free_01F1F990(map))
        func_free_01F74968();
    return 1;
}

void func_free_01F1FBE0(void)
{
    D_free_01FB6224 = 1;
}

int func_free_01F1FBF0(void)
{
    if (!(D_001D3910 & 0x800)) {
        if (D_001D3914 != 5 || !(func_0012A390(0) & 4)) {
            func_free_01F1FEF0(func_0017ADD0());
            func_free_01F1FE28();
            func_free_01F1FE98();
            func_free_01F1FDE8();
            func_free_01F1FC80();
            func_free_01F3DA10();
            func_free_01F3DA50();
        }
    }
}

/* Everybody is alive and well, and all three units are whole. */
void func_free_01F1FC80(void)
{
    if (func_00164CA0(0xA02)
        && func_00166B80(CP_FUYUTSUKI) == 1 && func_00166B80(CP_GENDO) == 1
        && func_00166B80(CP_MISATO) == 1 && func_00166B80(CP_RITSUKO) == 1
        && func_00166B80(CP_AOBA) == 1 && func_00166B80(CP_HYUGA) == 1
        && func_00166B80(CP_MAYA) == 1 && func_00166B80(CP_SHINJI) == 1
        && func_00166B80(CP_REI) == 1 && func_00166B80(CP_ASUKA) == 1
        && func_0015CFF0(1) && func_0015CFF0(2) && func_0015CFF0(3) && !func_001655D8(89)) {
        func_001655F0(3);
        func_free_01F1FEF0(89);
    }
}

int func_free_01F1FDE8(void)
{
    if (func_00164CA0(0xB22) && !func_001655D8(90))
        func_free_01F1FEF0(90);
}

int func_free_01F1FE28(void)
{
    if (func_00159D20() == CP_SHINJI && func_00166B80(CP_ASUKA) == 1 && func_0015C830() < 4 && !func_001655D8(94))
        func_free_01F1FEF0(94);
}

int func_free_01F1FE98(void)
{
    func_001433A8(">>>>>>>>>>>>>>>>>>>>>>>>> gmStatusGetDestroyLev() = %d\n", func_0015C830());
    if (func_0015C830() >= 4 && !func_001655D8(95))
        func_free_01F1FEF0(95);
}

/* Show an event once. */
int func_free_01F1FEF0(int ev)
{
    if (ev && !func_001655D8(ev)) {
        func_00169BE0("freeinit_event_launch", 4, 48);
        func_free_01F3E098(ev);
        func_00169C48(4, 48);
        switch (ev) {
        case 88:
        case 91:
        case 92:
            func_0015AB40(180);
            break;
        }
    }
}

static inline void exitSystems(void)
{
    int i;

    for (i = 26; i >= 0; i--) {
        if (D_free_01F7ECD0[i].exit)
            D_free_01F7ECD0[i].exit();
    }
}

/* No need is left below half. */
static inline void restEverybody(void)
{
    int i, j;

    for (i = 1; i < CP_MAX; i++) {
        for (j = 1; j < 6; j++) {
            if (func_00180300(i, j) < 50)
                func_00180330(i, j, 50);
        }
    }
}

void func_free_01F1FF88(void)
{
    int dummy;

    func_free_01F755D0(0);
    func_free_01F74AE8(0);
    func_00169C48(4, 48);
    func_free_01F58178(0);
    func_free_01F3D870();
    func_free_01F3D6A8();
    func_free_01F3BED8();
    func_free_01F3CD18();
    func_free_01F008B0();
    func_free_01F1EE00();
    func_001594C0();
    func_free_01F31058("FreeExit");
    func_free_01F1F660();
    func_00167510();
    func_00166ED8();
    func_00164C18(0xA19, 0);
    exitSystems();
    restEverybody();
    func_free_01F200E8();
    func_free_01F40BC0();
    func_00169BE0("FreeExit", 4, 5);
    GM_NO_SIBCALL(dummy);
}

int func_free_01F200E8(void)
{
    int i;

    if (!func_00164CA0(0xB24)) {
        for (i = 1; i < CP_MAX; i++)
            func_00152EB0(i, 0);
    }
    if (func_00166B80(CP_PENPEN) == 2) {
        func_00166BA0(CP_PENPEN, 1);
        func_00166BE8(CP_PENPEN, 0);
        func_00152EB0(CP_PENPEN, 0);
    }
}
