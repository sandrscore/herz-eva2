#include "common.h"
#include "desktop_start.h"

/* Title mode (PROG/TITLE.BIN): the overlay's entry runs the logos and the title menu and returns
 * the next mode for gmmain.c (2 free roam, 4 ending). */

typedef struct OptionSet {
    int v[16];
} OptionSet;

/* The option settings, kept across the title screen. */
typedef struct TitleWork {
    int changed;                    /* +0x00 the option screen was left with changes */
    int loaded;                     /* +0x04 a save was loaded */
    OptionSet opt;                  /* +0x08 */
} TitleWork;

extern TitleWork D_title_01F05600;
extern OptionSet D_0038DA78;                    /* option.c: the settings */
extern int D_001D3910;                          /* debug switches */
extern unsigned char D_001D3914;                /* build/start variant */

extern void func_0011A0D0(int v);
extern void func_0014ABA0(void);
extern void func_0014A910(void);
extern void func_0017D180(void);
extern void func_001063F8(short cfg);           /* pad configuration */
extern int func_001509E0(const char *name);     /* open an archive */
extern void func_00150A50(int i);               /* close it */
extern int func_0017F700(void);
extern void func_0017F710(int bit);
extern int func_0017F688(void);                 /* kind of the loaded save */
extern void func_0017C3F8(void);                /* apply the settings */

int func_title_01F001E0(void);
void func_title_01F00228(void);
void func_title_01F002C8(void);
void func_title_01F00368(void);
void func_title_01F00378(void);
extern int func_title_01F00570(void);           /* logos and opening movie */
#ifdef EVA2_DESKTOP
extern void func_00183618(const char *name);    /* play a movie */
#endif
extern int func_title_01F005B8(int sel);        /* title menu */
extern int func_title_01F00608(void);           /* option screen */
extern int func_title_01F01498(void);           /* load screen */
extern void func_title_01F014B0(void);
extern void func_title_01F014C8(void);
extern void func_title_01F014E0(void);
extern void func_title_01F01500(void);
extern int func_title_01F01528(void);           /* scenario selection */
extern void func_title_01F03580(int complete);  /* start a scenario */

enum { eTitleStart, eTitleLoad, eTitleOption, eTitleDemo
#ifdef EVA2_DESKTOP
    , eTitleExtras
#endif
};

int func_title_01F00000(void)
{
    int next, sel;
    int har;
#ifdef EVA2_DESKTOP
    int start = desktop_start_request();
#endif

    func_0011A0D0(2);
    func_0014ABA0();
    func_0014A910();
    func_title_01F00228();
    if (D_001D3910 & 1) {
        if (D_001D3910 & 0x800) {
            func_title_01F03580(1);
            return 2;
        }
    }
#ifdef EVA2_DESKTOP
    if (start == START_SHOW) {
        next = cheat_show();
        if (!next)
            desktop_start_cancelled();
        return next;
    }
#endif
    next = 1;
    func_0017D180();
    func_001063F8(9);
    har = func_001509E0("game/title.har");
    func_title_01F014B0();
    sel = eTitleDemo;
#ifdef EVA2_DESKTOP
    if (start == START_LOAD) {
        if (func_title_01F01498()) {
            next = func_0017F688() == 3 ? 4 : 2;
            func_title_01F00368();
            desktop_start_loaded();
        } else {
            desktop_start_cancelled();
        }
    } else
#endif
    do {
#ifdef EVA2_DESKTOP
        if (start == START_MENU)
            sel = eTitleOption;
        else if (start == START_EXTRAS)
            sel = eTitleExtras;
        else if (start == START_MOVIE)
            func_00183618("movie/opening.pss");
        else if (start != START_TITLE)
#endif
        func_title_01F00570();
        func_title_01F014E0();
        if (next == 1) {
            while (1) {
                sel = func_title_01F005B8(sel);
                if (sel == eTitleStart) {
                    if (!func_title_01F001E0() && !func_0017F700()) {
                        func_title_01F03580(1);
                        next = 2;
                    } else if (func_title_01F01528()) {
                        next = 2;
                    }
                }
                if (sel == eTitleLoad && func_title_01F01498()) {
                    next = func_0017F688() == 3 ? 4 : 2;
                    func_title_01F00368();
                }
                if (sel == eTitleOption && func_title_01F00608())
                    func_title_01F002C8();
#ifdef EVA2_DESKTOP
                if (sel == eTitleExtras)
                    desktop_extras_run();
#endif
                if (sel == eTitleDemo)
                    break;
                if (next != 1)
                    break;
            }
        }
        func_title_01F01500();
#ifdef EVA2_DESKTOP
        start = START_MOVIE;                    /* nobody pressed a button: the disc repeats the logos, too */
#endif
    } while (next == 1);
    func_title_01F014C8();
    func_00150A50(har);
    func_001063F8(0);
    func_title_01F00378();
    return next;
}

/* 1 when the scenario list is open from the start (variants 1 and 7). */
int func_title_01F001E0(void)
{
    int r = D_001D3914 == 7;

    if (D_001D3914 == 1)
        r = 1;
    if (r)
        func_0017F710(1);
    return r;
}

void func_title_01F00228(void)
{
    __builtin_memcpy(&D_title_01F05600.opt, &D_0038DA78, sizeof(OptionSet));
    D_title_01F05600.changed = 0;
    D_title_01F05600.loaded = 0;
}

void func_title_01F002C8(void)
{
    __builtin_memcpy(&D_title_01F05600.opt, &D_0038DA78, sizeof(OptionSet));
    D_title_01F05600.changed = 1;
}

void func_title_01F00368(void)
{
    D_title_01F05600.loaded = 1;
}

/* Loading a save replaces the settings: restore the ones chosen here. */
void func_title_01F00378(void)
{
    if (D_title_01F05600.changed == 1)
        D_0038DA78 = D_title_01F05600.opt;
    if (D_title_01F05600.loaded == 1)
        func_0017C3F8();
}
