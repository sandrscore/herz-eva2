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
    {{"SETTINGS", "設定"}, BAR, OVERLAY_SETTINGS}, {{"LOAD", "ロード"}, BAR, OVERLAY_LOAD},
    {{"RESET", "リセット"}, ASK_RESET, OVERLAY_NOTHING}, {{"QUIT", "終了"}, ASK_QUIT, OVERLAY_NOTHING},
};
static const Item reset_items[] = {
    {{"YES", "はい"}, BAR, OVERLAY_RESET}, {{"NO", "いいえ"}, BAR, OVERLAY_NOTHING},
};
static const Item quit_items[] = {
    {{"MAIN MENU", "タイトル画面"}, BAR, OVERLAY_TITLE}, {{"DESKTOP", "デスクトップ"}, BAR, OVERLAY_QUIT}, {{"CANCEL", "キャンセル"}, BAR, OVERLAY_NOTHING},
};
static const struct { const Item *items; int count; Text ask, more; } pages[PAGES] = {
    [BAR] = {bar_items, 4, {0}, {0}},
    [ASK_RESET] = {reset_items, 2, {"Reset the game?", "リセットしますか？"}, {"Progress you have not saved will be lost.", "セーブしていない内容は失われます。"}},
    [ASK_QUIT] = {quit_items, 3, {"Quit the game?", "ゲームを終了しますか？"}, {"Progress you have not saved will be lost.", "セーブしていない内容は失われます。"}},
};

static bool showing;
static Page page;
static int chosen[PAGES];
static float out = 1, asked, wide = 640;    /* out: 1 with the bar out of sight. asked: 1 with a question in full */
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

enum { TEXT = 17, FIRST = 26, GAP = 14, SIDE = 13 };
enum { BOX_WIDTH = 440, BOX_HEIGHT = 150, PLATE = 28 };

static SDL_FRect place(Page p, int i)
{
    if (p == BAR) {
        float x = FIRST;
        for (int k = 0; k < i; k++)
            x += ui_width(UI_SERIF, TEXT, SAY(bar_items[k].label)) + 2 * SIDE + GAP;
        return (SDL_FRect){x, 5, ui_width(UI_SERIF, TEXT, SAY(bar_items[i].label)) + 2 * SIDE, 25};
    }
    const int n = pages[p].count;
    const float width = n == 2 ? 110 : 126, step = width + 14, left = wide / 2 - (n * step - 14) / 2;
    return (SDL_FRect){left + i * step, 240 + BOX_HEIGHT / 2 - PLATE - 18, width, PLATE};
}

static int pointed(void)
{
    float x, y;
    if (!command_mouse(&x, &y))
        return -1;
    for (int i = 0; i < pages[page].count; i++) {
        SDL_FRect r = place(page, i);
        if (page == BAR)                    /* up to the edge of the screen */
            r.h += r.y, r.y = 0;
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
    const float step = SDL_min(now - drawn_at, 50) / 1000.0f, seconds = now % 3600000 / 1000.0f;
    drawn_at = now, wide = view;
    out = nearer(out, !showing, step * 5);
    asked = nearer(asked, showing && page != BAR, step * 7);
    if (out >= 1 && asked <= 0)
        return false;
    if (showing)
        act(command_repeat());
    const bool lit = command_lit(pointed() >= 0);
    const float away = showing ? 1 - ui_ease(1 - out) : ui_ease(out);
    const SDL_FRect last = place(BAR, 3);
    if (asked > 0)
        ui_fill((SDL_FPoint[]){{0, 0}, {view, 0}, {view, 480}, {0, 480}}, 4, (SDL_FColor){0, 0, 0, 0.45f * asked});
    ui_gold(false, view, last.x + last.w + 14, away);
    for (int i = 0; i < 4; i++) {
        SDL_FRect r = place(BAR, i);
        const bool on = showing && page == BAR ? lit && chosen[BAR] == i : page != BAR && chosen[BAR] == i;
        r.y -= away * (UI_THICK + 3);
        if (on) {
            ui_window(r, 1);
            if (page == BAR)
                ui_frame(r, seconds);
        }
        ui_text(UI_SERIF, TEXT, r.x + r.w / 2, r.y + 18.5f, 0.5f, on ? ui_cream : ui_ink, SAY(bar_items[i].label));
    }
    if (asked > 0) {
        const Page p = page != BAR ? page : last_ask;
        const float alpha = ui_ease(asked);
        const SDL_FRect box = {view / 2 - BOX_WIDTH / 2, 240 - BOX_HEIGHT / 2, BOX_WIDTH, BOX_HEIGHT};
        ui_window(box, alpha);
        ui_text(UI_SERIF, 21, view / 2, box.y + 42, 0.5f, ui_faded(ui_cream, alpha), SAY(pages[p].ask));
        ui_text(UI_MONO, 13, view / 2, box.y + 70, 0.5f, ui_faded(ui_grey, alpha), SAY(pages[p].more));
        for (int i = 0; i < pages[p].count; i++) {
            const SDL_FRect r = place(p, i);
            const bool on = page == p && lit && chosen[p] == i;
            ui_plate(r, on ? alpha : alpha * 0.55f);
            if (on)
                ui_frame(r, seconds);
            ui_text(UI_SERIF, 14, r.x + r.w / 2, r.y + 19, 0.5f, ui_faded(ui_cream, on ? alpha : alpha * 0.7f), SAY(pages[p].items[i].label));
        }
    }
    return true;
}
