/* The bar at the top of the screen and its questions (overlay.h). The game runs on under it. */
#include "overlay.h"
#include "command.h"
#include "settings.h"
#include "ui.h"
#include "update.h"

typedef struct { const char *en, *ja; } Text;
#define SAY(t) (settings_japanese ? (t).ja : (t).en)

typedef enum { BAR, ASK_QUIT, ASK_RESTART, ASK_CHEATS, PAGES } Page;
typedef struct { Text label; Page page; OverlayChoice choice; } Item;      /* page: where it leads, if not to a choice */
static const Item bar_items[] = {
    {{"OPTIONS", "オプション"}, BAR, OVERLAY_SETTINGS}, {{"EXTRAS", "エクストラ"}, BAR, OVERLAY_EXTRAS}, {{"RETURN TO GAME", "ゲームに戻る"}, BAR, OVERLAY_RETURN},
    {{"LOAD", "ロード"}, BAR, OVERLAY_LOAD}, {{"QUIT", "終了"}, ASK_QUIT, OVERLAY_NOTHING},
};
static const Item quit_items[] = {
    {{"Main menu", "タイトル画面"}, BAR, OVERLAY_TITLE}, {{"Desktop", "デスクトップ"}, BAR, OVERLAY_QUIT}, {{"Cancel", "キャンセル"}, BAR, OVERLAY_NOTHING},
};
static const Item restart_items[] = {
    {{"Restart", "再起動"}, BAR, OVERLAY_RESTART}, {{"Later", "あとで"}, BAR, OVERLAY_NOTHING},
};
static const Item cheat_items[] = {
    {{"Turn on", "ＯＮにする"}, BAR, OVERLAY_CHEATS}, {{"Cancel", "キャンセル"}, BAR, OVERLAY_NOTHING},
};
static const struct { const Item *items; int count; Text ask, more; } pages[PAGES] = {
    [BAR] = {bar_items, SDL_arraysize(bar_items), {0}, {0}},
    [ASK_QUIT] = {quit_items, 3, {"Quit the game?", "ゲームを終了しますか？"}, {"Progress you have not saved will be lost.", "セーブしていない内容は失われます。"}},
    [ASK_RESTART] = {restart_items, 2, {"HERZ %s is ready. Restart now?", "ＨＥＲＺ %s の準備ができました。再起動しますか？"},
                     {"Progress you have not saved will be lost.", "セーブしていない内容は失われます。"}},
    [ASK_CHEATS] = {cheat_items, 2, {"Turn on cheats / debug? Are you sure?", "チート／デバッグをＯＮにしますか？"},
                    {"Cheating disables achievements in this save.", "チートを使うと、このデータでは実績が無効になります。"}},
};

bool overlay_in_game, overlay_viewing;
static bool showing, alone;                 /* alone: a question without the bar */
static Page page, last = ASK_QUIT;          /* last: the question, also while it fades */
static int chosen[PAGES];
static float light[SDL_arraysize(bar_items)];       /* how much each name glows */
static float in, asked, wide = 640;         /* in: how much of the bar is there. asked: 1 with a question in full */
static Uint64 drawn_at;

void overlay_open(void)
{
    showing = true, alone = false, page = BAR, chosen[BAR] = 0;
    command_start();
    menu_sound(SOUND_YES);
}

static void ask(Page question)
{
    page = last = question;
    chosen[page] = pages[page].count - 1;       /* the harmless one */
}

void overlay_ask_restart(void)
{
    if (!showing && !settings_are_open())
        command_start();                        /* the player did not expect it: the first key only shows what is chosen */
    if (!showing)
        showing = alone = true, menu_sound(SOUND_YES);
    ask(ASK_RESTART);
}

void overlay_ask_cheats(void)
{
    showing = alone = true;
    ask(ASK_CHEATS);
}

void overlay_close(void) { showing = false; }
void overlay_hide(void) { showing = false, in = asked = 0; }
bool overlay_is_open(void) { return showing; }

/* The bar's names lean like the label at the bottom of the game's screens. What is chosen glows. A question is
 * one of the game's windows, with the answers at the lower right. */
enum { TEXT = 17, FIRST = 12, SIDE = 15, HIGH = 34, LEAN = 9 };
enum { BOX_WIDTH = 500, BOX_HEIGHT = 92, ASK = 17, LINE = 25 };
enum { WIPE = 18, WINDOW = 8 };             /* display periods. The game's own bars take 36 */

/* Not all of the bar is there all the time. */
static bool there(Page p, int i)
{
    if (p != BAR)
        return true;
    switch (bar_items[i].choice) {
    case OVERLAY_EXTRAS: return !overlay_viewing;
    case OVERLAY_LOAD: return !overlay_viewing;
    case OVERLAY_RETURN: return overlay_viewing;
    default: return true;
    }
}

static UiFont bar_font(void) { return settings_japanese ? UI_TITLE : UI_ITALIC; }

static SDL_FRect place(Page p, int i)
{
    if (p == BAR) {
        float x = (wide - 640) / 2 + FIRST;         /* where they are in 4:3 */
        for (int k = 0; k < i; k++)
            if (there(p, k))
                x += ui_width(bar_font(), TEXT, SAY(bar_items[k].label)) + 2 * SIDE;
        return (SDL_FRect){x, 2.2f, ui_width(bar_font(), TEXT, SAY(bar_items[i].label)) + 2 * SIDE, HIGH};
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
        if (!there(page, i))
            continue;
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
    if (page == BAR || alone)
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
    ask(item->page);
    return OVERLAY_NOTHING;
}

static void step(int by)
{
    const int count = pages[page].count;
    do
        chosen[page] = (chosen[page] + count + by) % count;
    while (!there(page, chosen[page]));
}

static OverlayChoice act(Command c)
{
    const int at = pointed(), was = chosen[page];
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
    case COMMAND_LEFT: case COMMAND_BEFORE: step(-1); break;
    case COMMAND_RIGHT: case COMMAND_AFTER: step(1); break;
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
    static const SDL_FColor far = {1, 0.92f, 0.45f, 1}, near = {1, 0.84f, 0.2f, 1}, cream = {1, 0.98f, 0.85f, 1};
    drawn_at = now, wide = view;
    in = nearer(in, showing && !alone, step / WIPE);
    asked = nearer(asked, showing && page != BAR, step / WINDOW);
    if (in <= 0 && asked <= 0)
        return false;
    if (showing)
        act(command_repeat());
    const bool lit = command_lit(pointed() >= 0);
    if (asked > 0)
        ui_fill((SDL_FPoint[]){{0, 0}, {view, 0}, {view, 480}, {0, 480}}, 4, (SDL_FColor){0, 0, 0, 0.6f * asked});
    ui_wipe(in, view, false);
    if (in > 0)
        ui_gold(false, view, 0.9f);
    for (int i = 0; i < pages[BAR].count && in > 0; i++) {
        if (!there(BAR, i))
            continue;
        const SDL_FRect r = place(BAR, i);
        const bool on = showing && chosen[BAR] == i && (page != BAR || lit);
        const float x = r.x + (r.w + LEAN) / 2, y = r.y + 23;
        const char *name = SAY(bar_items[i].label);
        light[i] = nearer(light[i], on, step / WINDOW);
        for (int k = 0; k < 2 && light[i] > 0; k++) {           /* twice, as one is too faint on the gold */
            ui_glow(bar_font(), TEXT, 4.5f, x, y, 0.5f, ui_faded(far, light[i]), name);
            ui_glow(bar_font(), TEXT, 1.6f, x, y, 0.5f, ui_faded(near, light[i]), name);
        }
        /* Once, in the color between: cream over ink would have a dark, rough edge. */
        ui_text(bar_font(), TEXT, x, y, 0.5f, ui_mixed(ui_ink, cream, light[i]), name);
    }
    ui_plain();
    if (asked > 0) {
        const Page p = last;
        char question[100];
        SDL_snprintf(question, sizeof(question), SAY(pages[p].ask), update_version());
        const SDL_FRect box = {view / 2 - BOX_WIDTH / 2, 240 - BOX_HEIGHT / 2, BOX_WIDTH, BOX_HEIGHT};
        ui_fade(asked);
        ui_window(box);
        ui_text(UI_MONO, ASK, box.x + 13, box.y + 24, 0, ui_grey, question);
        if (p != ASK_RESTART || overlay_in_game)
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
