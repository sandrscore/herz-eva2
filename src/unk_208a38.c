#include "common.h"

/* Game-wide setup and teardown around the mode loop (gmmain): every game part's init/term,
 * the shared screen archive and the icon glyphs linked into the font. */

typedef struct HHFontSet HHFontSet;
extern void *func_001509E0(const char *name);                   /* archive load */
extern void func_00150A50(void *har);                           /* archive free */
extern HHFontSet *func_00131BD8(void);
extern void *func_00130BF8(const char *name, int flags);
extern void FontLinkTex(HHFontSet *self, int code, void *tex, int width);
extern void func_00130728(void *t);                             /* texture release */
extern int func_0014C5D0(int x, int y, int w, int h, int prio);
extern void func_0014C610(int win);
extern void func_0014C6B0(int win, const char *s);
extern void func_0014C868(int win);
extern void hhTaskSleep(int n);
extern void func_00159268(void), func_00168FA8(void), func_00168620(void), func_001617C8(void);
extern void func_00160A10(void), func_00162FD8(void), func_00164C08(void), func_00165470(void);
extern void func_0015AA50(void), func_00167DE0(void), func_0016CDA0(void), func_0015CB78(void);
extern void func_0016D9A8(void), func_00164650(void), func_0017AB28(void);
extern void func_0015CCB0(void), func_00168FB0(void), func_00159340(void), func_00168678(void);
extern void func_00161800(void), func_00160A38(void), func_00163028(void), func_00164C10(void);
extern void func_00165498(void), func_00167E08(void), func_0016CDC8(void), func_0016D9B8(void);
extern void func_00164698(void), func_0017AB78(void);

extern void *D_0031BB44;                /* game/screen.har */
extern const char *D_001DC978[11];      /* icon textures linked as font codes 1..11 */

void func_0015DA08(void);

/* Initialize every game part (called at the start of each pass of the mode loop). */
void func_0015D960(void)
{
    func_00159268();
    func_00168FA8();
    func_00168620();
    func_001617C8();
    func_00160A10();
    func_00162FD8();
    func_00164C08();
    func_00165470();
    func_0015AA50();
    func_00167DE0();
    func_0016CDA0();
    func_0015CB78();
    func_0016D9A8();
    func_00164650();
    D_0031BB44 = func_001509E0("game/screen.har");
    func_0017AB28();
    do {
        func_0015DA08();
    } while (0);
}

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B00);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B10);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B20);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B30);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B40);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B50);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B60);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B70);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B80);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208B90);

INCLUDE_RODATA("asm/nonmatchings/unk_208a38", D_00208BA0);

/* Link the icon textures into the font as codes 1..11, then draw them once in an off-screen
 * window so they are loaded. */
void func_0015DA08(void)
{
    HHFontSet *font = func_00131BD8();
    int i = 0;
    int win;

    for (i = 0; i < 11; i++) {
        void *tex = func_00130BF8(D_001DC978[i], 0);

        FontLinkTex(font, i + 1, tex, 0);
        func_00130728(tex);
    }
    win = func_0014C5D0(-100, -100, 12, 1, 0xFE);
    func_0014C6B0(win, "%1i%2i%3i%4i%5i%6i%7i%8i%9i%10i%11i");
    func_0014C868(win);
    hhTaskSleep(2);
    func_0014C610(win);
}

/* Terminate every game part (when a mode returns one without an overlay). */
void func_0015DAE8(void)
{
    func_0015CCB0();
    func_00168FB0();
    func_00159340();
    func_00168678();
    func_00161800();
    func_00160A38();
    func_00163028();
    func_00164C10();
    func_00165498();
    func_00167E08();
    func_0016CDC8();
    func_0016D9B8();
    func_00164698();
    func_0017AB78();
    do {
        func_00150A50(D_0031BB44);
    } while (0);
}

void func_0015DB78(void) {
}

int func_0015DB80(void)
{
    return 0;
}
