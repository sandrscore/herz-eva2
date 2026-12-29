/* The bar at the top of the screen and its questions (overlay.h). The game runs on under it. */
#include "overlay.h"
#include "command.h"
#include "settings.h"
#include "ui.h"

typedef struct { const char *en, *ja; } Text;
#define SAY(t) (settings_japanese ? (t).ja : (t).en)

typedef enum { BAR, ASK_RESET, ASK_QUIT, PAGES } Page;
typedef struct { Text label; Page page; OverlayChoice choice; } Item;      /* page: where it leads, if not to a choice */
static const Item bar_items[] = {
    {{"Settings", "設定"}, BAR, OVERLAY_SETTINGS}, {{"Load", "ロード"}, BAR, OVERLAY_LOAD},
    {{"Reset", "リセット"}, ASK_RESET, OVERLAY_NOTHING}, {{"Quit", "終了"}, ASK_QUIT, OVERLAY_NOTHING},
};
static const Item reset_items[] = {
    {{"Yes", "はい"}, BAR, OVERLAY_RESET}, {{"No", "いいえ"}, BAR, OVERLAY_NOTHING},
};
static const Item quit_items[] = {
    {{"Main menu", "タイトル画面"}, BAR, OVERLAY_TITLE}, {{"Desktop", "デスクトップ"}, BAR, OVERLAY_QUIT}, {{"Cancel", "キャンセル"}, BAR, OVERLAY_NOTHING},
};
static const struct { const Item *items; int count; Text ask, more; } pages[PAGES] = {
    [BAR] = {bar_items, 4, {0}, {0}},
    [ASK_RESET] = {reset_items, 2, {"Reset the game?", "リセットしますか？"}, {"Progress you have not saved will be lost.", "セーブしていない内容は失われます。"}},
    [ASK_QUIT] = {quit_items, 3, {"Quit the game?", "ゲームを終了しますか？"}, {"Progress you have not saved will be lost.", "セーブしていない内容は失われます。"}},
};

static bool showing;
static Page page;
static int chosen[PAGES];
static float in, asked, wide = 640;         /* in: how much of the bar is there. asked: 1 with a question in full */
static float moved[4];                      /* how far a chosen plate has come down */
static Page last_ask = ASK_RESET;           /* while it fades */
static Uint64 drawn_at;

void overlay_open(void)
{
    showing = true, page = BAR, chosen[BAR] = 0;
    command_start();
    menu_sound(SOUND_YES);
}

void overlay_close(void) { showing = false; }
bool overlay_is_open(void) { return showing; }

/* The bar has the game's plates. A question is one of its windows, with the answers at the lower right. */
enum { TEXT = 16, FIRST = 20, GAP = 14, SIDE = 13, HIGH = 26, DOWN = 5 };
enum { BOX_WIDTH = 500, BOX_HEIGHT = 92, ASK = 17, LINE = 25 };
enum { WIPE = 18, WINDOW = 8 };             /* display periods. The game's own bars take 36 */

static SDL_FRect place(Page p, int i)
{
    if (p == BAR) {
        float x = FIRST;
        for (int k = 0; k < i; k++)
            x += ui_width(UI_SERIF, TEXT, SAY(bar_items[k].label)) + 2 * SIDE + GAP;
        return (SDL_FRect){x, 3 + moved[i] * DOWN, ui_width(UI_SERIF, TEXT, SAY(bar_items[i].label)) + 2 * SIDE, HIGH};
    }
    float x = (wide + BOX_WIDTH) / 2 - 12;
    for (int k = pages[p].count - 1; k >= i; k--)
        x -= ui_width(UI_MONO, ASK, SAY(pages[p].items[k].label)) + (k > i ? 40 : 26);
    return (SDL_FRect){x, 240 + BOX_HEIGHT / 2 - LINE - 7, ui_width(UI_MONO, ASK, SAY(pages[p].items[i].label)) + 26, LINE - 1};
}

static int pointed(void)
{
    float x, y;
    if (!command_mouse(&x, &y))
        return -1;
    for (int i = 0; i < pages[page].count; i++) {
        SDL_FRect r = place(page, i);
        if (page == BAR)                    /* up to the edge of the screen */
            r.h = UI_THICK, r.y = 0;
        if (SDL_PointInRectFloat(&(SDL_FPoint){x, y}, &r))
            return i;
    }
    return -1;
}

static void back(void)
{
    menu_sound(SOUND_NO);
    if (page == BAR)
        showing = false;
    page = BAR;
}

static OverlayChoice choose(void)
{
    const Item *item = &pages[page].items[chosen[page]];
    if (item->page == BAR && item->choice == OVERLAY_NOTHING) {
        back();
        return OVERLAY_NOTHING;
    }
    menu_sound(SOUND_YES);
    if (item->choice != OVERLAY_NOTHING) {
        showing = false, page = BAR;
        return item->choice;
    }
    page = last_ask = item->page;
    chosen[page] = pages[page].count - 1;       /* the harmless one */
    return OVERLAY_NOTHING;
}

static OverlayChoice act(Command c)
{
    const int at = pointed(), was = chosen[page], count = pages[page].count;
    switch (c) {
    case COMMAND_MOVED:
        if (at >= 0)
            chosen[page] = at;
        break;
    case COMMAND_CLICK:
        if (at < 0)
            break;
        chosen[page] = at;
        return choose();
    case COMMAND_LEFT: case COMMAND_BEFORE: chosen[page] = (was + count - 1) % count; break;
    case COMMAND_RIGHT: case COMMAND_AFTER: chosen[page] = (was + 1) % count; break;
    case COMMAND_YES: return choose();
    case COMMAND_NO: case COMMAND_HIDE: back(); break;
    default: break;
    }
    if (chosen[page] != was)
        menu_sound(SOUND_MOVE);
    return OVERLAY_NOTHING;
}

OverlayChoice overlay_event(const SDL_Event *e) { return showing ? act(command_of(e)) : OVERLAY_NOTHING; }

static float nearer(float from, float to, float step) { return from < to ? SDL_min(from + step, to) : SDL_max(from - step, to); }

bool overlay_draw(float view)
{
    const Uint64 now = ui_ticks();
    const float step = SDL_min(now - drawn_at, 50) * 0.06f;
    drawn_at = now, wide = view;
    in = nearer(in, showing, step / WIPE);
    asked = nearer(asked, showing && page != BAR, step / WINDOW);
    if (in <= 0 && asked <= 0)
        return false;
    if (showing)
        act(command_repeat());
    const bool lit = command_lit(pointed() >= 0);
    const SDL_FRect last = place(BAR, 3);
    if (asked > 0)
        ui_fill((SDL_FPoint[]){{0, 0}, {view, 0}, {view, 480}, {0, 480}}, 4, (SDL_FColor){0, 0, 0, 0.6f * asked});
    ui_wipe(in, view, false);
    ui_gold(false, view, last.x + last.w + 16);
    for (int i = 0; i < 4; i++) {
        const bool on = showing && chosen[BAR] == i && (page != BAR || lit);
        moved[i] = nearer(moved[i], on, step / 4);
        const SDL_FRect r = place(BAR, i);
        /* A dark edge, as gold on gold has none */
        ui_fill((SDL_FPoint[]){{r.x - 1, r.y - 1}, {r.x + r.w + 1, r.y - 1}, {r.x + r.w + 1, r.y + r.h + 1}, {r.x - 1, r.y + r.h + 1}}, 4, ui_faded(ui_ink, 0.8f));
        ui_plate(r);
        ui_label(TEXT, r.x + SIDE, r.y + 19, SAY(bar_items[i].label));
        if (on && page == BAR)
            ui_frame(r);
    }
    ui_plain();
    if (asked > 0) {
        const Page p = page != BAR ? page : last_ask;
        const SDL_FRect box = {view / 2 - BOX_WIDTH / 2, 240 - BOX_HEIGHT / 2, BOX_WIDTH, BOX_HEIGHT};
        ui_fade(asked);
        ui_window(box);
        ui_text(UI_MONO, ASK, box.x + 13, box.y + 24, 0, ui_grey, SAY(pages[p].ask));
        ui_text(UI_MONO, ASK, box.x + 13, box.y + 24 + LINE, 0, ui_grey, SAY(pages[p].more));
        for (int i = 0; i < pages[p].count; i++) {
            const SDL_FRect r = place(p, i);
            if (page == p && lit && chosen[p] == i)
                ui_red(r);
            ui_text(UI_MONO, ASK, r.x + 5, r.y + 17.5f, 0, ui_grey, SAY(pages[p].items[i].label));
        }
        ui_plain();
    }
    return true;
}
