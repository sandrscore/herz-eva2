/* The settings screen (settings.h). A setting is a line in one of the tables below. */
#include "settings.h"
#include "achievements.h"
#include "command.h"
#include "discover.h"
#include "input.h"
#include "mods.h"
#include "options.h"
#include "overlay.h"
#include "pages.h"
#include "prompts.h"
#include "ui.h"
#include "update.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

int settings_japanese;
int settings_in_menu;
bool settings_pack, settings_waits, settings_menu_entry;
const char *settings_mods_folder;
static bool caps_runs;                  /* Caps Lock is the key to always run */

static const Row game_rows[] = {
    {CHOICE, {"Passage of time", "時間経過速度"}, {"How fast time goes by in the game. Battles are not affected.", "ゲーム中の時間経過速度を設定できます。戦闘の速度には関係ありません。"},
     &options.time_speed, CHOICES({{"Fast", "速い"}, 1}, {{"Normal", "普通"}, 0}, {{"Slow", "遅い"}, 2})},
    {CHOICE, {"Fast-forward speed", "早送りの速さ"}, {"Busy scenes may not reach the higher ones.", "場面によっては速くならないことがあります。"},
     &options.fast_speed, CHOICES({{"2x", "２倍"}, 2}, {{"3x", "３倍"}, 3}, {{"4x", "４倍"}, 4})},
    {CHOICE, {"Fast-forward button", "早送りの操作"}, {"Hold it down, or press once to start and once to stop.", "押している間だけ、または押すたびに切り替えます。"},
     &options.fast_toggle, CHOICES({{"Hold", "押す間"}, 0}, {{"Press once", "切り替え"}, 1})},
    {CHOICE, {"Skip opening", "オープニング省略"}, {"Starts at the title, without the logos and movie.", "起動時にロゴとムービーを省略し、タイトル画面から始めます。"},
     &options.skip_opening, SWITCH},
    {CHOICE, {"Text language", "テキスト言語"}, {"The game itself needs a translation among your mods. It changes at the title screen, or when you load a save.", "ゲームの英語表示にはＭＯＤが必要です。タイトル画面に戻るかロードすると切り替わります。"},
     &settings_japanese, CHOICES({{"English", "English"}, 0}, {{"日本語", "日本語"}, 1})},
};
static const Row picture_rows[] = {
    {CHOICE, {"Fullscreen", "全画面表示"}, {"F11 also switches.", "Ｆ１１キーでも切り替えられます。"}, &options.fullscreen, SWITCH},
    {CHOICE, {"Widescreen", "ワイド画面"}, {"Fills a wide window. Movies stay 4:3.", "横長の画面いっぱいに表示します。ムービーは４：３のままです。"}, &options.widescreen, SWITCH},
    {CHOICE, {"HUD in widescreen", "ワイド時の計器"}, {"Where the A.T. bars, the clock and the small map go.", "ゲージや時計、小さな地図の位置を設定できます。"},
     &options.hud_middle, CHOICES({{"Screen edges", "画面の端"}, 0}, {{"4:3 area", "４：３の中"}, 1})},
    {CHOICE, {"Story backgrounds", "イベントの背景"}, {"Show whole: nothing is cut off, but the sides are black.", "全体を表示すると、左右が黒くなります。"},
     &options.whole_stills, CHOICES({{"Fill screen", "画面いっぱい"}, 0}, {{"Show whole", "全体"}, 1})},
    {CHOICE, {"Scaling", "拡大の方法"}, {"Sharp keeps the edges of the pixels.", "くっきりにすると、ドットの形が残ります。"},
     &options.sharp, CHOICES({{"Smooth", "なめらか"}, 0}, {{"Sharp", "くっきり"}, 1}), .below_on = true},
};
static const Row graphics_rows[] = {
    {CHOICE, {"Resolution", "解像度"}, {"Of the 3D picture, in the PS2's own or a multiple of it.", "３Ｄ画面の細かさを設定できます。"},
     &options.resolution, CHOICES({{"Match screen", "画面に合わせる"}, 0}, {{"Original", "オリジナル"}, 1}, {{"2x", "２倍"}, 2}, {{"3x", "３倍"}, 3}, {{"4x", "４倍"}, 4})},
    {CHOICE, {"Custom textures", "カスタムテクスチャ"}, {"Those of your mods. F10 also switches.", "ＭＯＤの画像を使います。Ｆ１０キーでも切り替えられます。"},
     &options.hd, SWITCH, .only = &settings_pack},
    {CHOICE, {"Lighting", "ライティング"}, {"Advanced adds bounced light in rooms. F9 also switches.", "高度にすると、部屋の中に反射光が加わります。Ｆ９キーでも切り替えられます。"},
     &options.lighting, CHOICES({{"Original", "オリジナル"}, LIGHTING_ORIGINAL}, {{"Enhanced", "強化"}, LIGHTING_ENHANCED}, {{"Advanced", "高度"}, LIGHTING_ADVANCED})},
    {CHOICE, {"Frame interpolation", "フレーム補間"}, {"Smoother motion on screens above 60 Hz. F8 also switches.", "６０Ｈｚを超える画面で動きがなめらかになります。Ｆ８キーでも切り替えられます。"}, &options.motion, SWITCH},
    {CHOICE, {"Vsync", "垂直同期"}, {"Even motion, without torn pictures.", "画面の乱れを防ぎます。"}, &options.vsync, SWITCH},
    {CHOICE, {"Drawn by", "描画"}, {"The processor draws only the original size, in 4:3.", "ＣＰＵでは元の解像度と４：３だけになります。"},
     &options.card, CHOICES({{"Processor", "ＣＰＵ"}, 0}, {{"Graphics card", "ＧＰＵ"}, 1})},
};
static const Row sound_rows[] = {
    {PERCENT, {"Master volume", "全体の音量"}, {"Everything you hear.", "全体の音量を設定できます。"}, &options.volume, .count = 100},
    {PERCENT, {"Voices", "ボイス"}, {"What the characters say.", "キャラボイスの音量を設定できます。"}, &options.voices, .count = 100},
    {PERCENT, {"Sounds", "効果音"}, {"Effects, and the sounds of the menus.", "効果音とメニューの音量を設定できます。"}, &options.sounds, .count = 100},
    {PERCENT, {"Music", "音楽"}, {"Songs, and the opening movie.", "ＢＧＭとオープニングの音量を設定できます。"}, &options.music, .count = 100},
    {CHOICE, {"Sound output", "音声出力"}, {"Mono plays the same on both sides.", "音声のステレオ／モノラルを設定できます。"},
     &options.mono, CHOICES({{"Stereo", "ステレオ"}, 0}, {{"Mono", "モノラル"}, 1})},
};
static const Row control_rows[] = {
    {CHOICE, {"Confirm with", "決定ボタン"}, {"On a controller. The other one cancels.", "コントローラーの決定ボタンです。もう一方はキャンセルになります。"}, &options.cross_confirms, CHOICES({{"", ""}, 0}, {{"", ""}, 1})},
    {CHOICE, {"Buttons shown", "ボタンの表示"}, {"Automatic: those of what you used last.", "自動にすると、最後に使った機器のボタンを表示します。"},
     &options.prompts, CHOICES({{"Automatic", "自動"}, PROMPTS_AUTO}, {{"PlayStation", "PlayStation"}, PROMPTS_PLAYSTATION}, {{"Xbox", "Xbox"}, PROMPTS_XBOX},
                               {{"Steam", "Steam"}, PROMPTS_STEAM}, {{"Switch", "Switch"}, PROMPTS_SWITCH}, {{"Keyboard", "キーボード"}, PROMPTS_KEYS})},
    {CHOICE, {"With Caps Lock on", "ＣａｐｓＬｏｃｋ中"}, {"When the run key is not held. Holding it does the opposite.", "走るキーを押していないときの動きです。押している間は逆になります。"},
     &options.caps_walks, CHOICES({{"Run", "走る"}, 0}, {{"Walk", "歩く"}, 1}), .only = &caps_runs},
    {PERCENT, {"Stick dead zone", "スティックの遊び"}, {"Raise it if you walk by yourself.", "勝手に歩いてしまうときに上げてください。"}, &options.dead_zone, .count = 40},
    {CHOICE, {"Vibration", "振動機能"}, {"On a controller.", "振動機能のＯＮ／ＯＦＦを設定できます。"}, &options.rumble, SWITCH},
    {PERCENT, {"Vibration strength", "振動の強さ"}, {"While vibration is on.", "振動機能がＯＮのときの強さです。"}, &options.vibration, .count = 100},
};

static const Row herz_rows[] = {
    {UPDATE, {"Version", "バージョン"}, .value = NULL},
    {CHOICE, {"Look for updates", "更新の確認"}, {"Asks GitHub for a new version when HERZ starts.", "起動時に新しいバージョンがあるかＧｉｔＨｕｂで確認します。"}, &options.updates, SWITCH},
    {CHOICE, {"Achievement pop-ups", "実績の通知"}, {"A card when you earn one. Without it they count as well.", "獲得したときに表示します。ＯＦＦでも獲得できます。"}, &options.notices, SWITCH},
    {CHOICE, {"Discord status", "Ｄｉｓｃｏｒｄ連携"}, {"Shows your friends what you are playing.", "このＰＣのＤｉｓｃｏｒｄに、プレイ中の内容を表示します。"}, &options.discord, SWITCH},
    {CHOICE, {"Applications menu", "アプリ一覧"}, {"Puts HERZ into the menu of your desktop.", "デスクトップのアプリ一覧にＨＥＲＺを表示します。"},
     &settings_in_menu, SWITCH, .only = &settings_menu_entry},
};

enum { GAME, PICTURE, GRAPHICS, SOUND, CONTROLS, BUTTONS, KEYS, HERZ, TABS };
static const Tab setting_tabs[TABS] = {
    [GAME] = {{"GAME", "ゲーム"}, ROWS(game_rows)}, [PICTURE] = {{"SCREEN", "画面"}, ROWS(picture_rows)}, [GRAPHICS] = {{"GRAPHICS", "映像"}, ROWS(graphics_rows)},
    [SOUND] = {{"SOUND", "音声"}, ROWS(sound_rows)}, [CONTROLS] = {{"CONTROLS", "操作"}, ROWS(control_rows)},
    [BUTTONS] = {{"BUTTONS", "ボタン"}, NULL, PAD_PRESSES + 1, .list = true}, [KEYS] = {{"KEYS", "キー"}, NULL, KEY_ACTIONS + 1, .list = true},
    [HERZ] = {{"HERZ", "ＨＥＲＺ"}, ROWS(herz_rows)},
};
static const Book settings_book = {"オプション", "OPTION", setting_tabs, TABS, 562, NULL, NULL, NULL, false};
static const Book *book = &settings_book;
static int tab, tab_first;              /* in the book. The first one that is seen, if they are too many */
static bool on_tab(int which) { return book == &settings_book && tab == which; }
static bool on_mods(void) { return book->tabs[tab].mods; }
static bool discovering;                /* that tab shows the mods to get */
static bool on_offers(void) { return on_mods() && discovering; }
static const Row *foot(void) { return book->tabs[tab].foot; }

static const Text press_labels[PAD_PRESSES] = {
    {"L2", "Ｌ２"}, {"R2", "Ｒ２"}, {"L1", "Ｌ１"}, {"R1", "Ｒ１"}, {"Triangle", "△"}, {"Circle", "○"}, {"Cross", "×"}, {"Square", "□"},
    {"Menu bar", "メニューバー"}, {"L3", "Ｌ３"}, {"R3", "Ｒ３"}, {"Start", "スタート"}, {"Up", "上"}, {"Right", "右"}, {"Down", "下"}, {"Left", "左"}, {"Fast-forward", "早送り"},
};
static const Text action_labels[KEY_ACTIONS] = {
    {"Up", "上"}, {"Left", "左"}, {"Down", "下"}, {"Right", "右"}, {"Run", "走る"}, {"Always run", "常に走る"}, {"Confirm", "決定"}, {"Back, skip", "戻る、スキップ"},
    {"Status menu", "ステータス"}, {"Whole map", "全体マップ"}, {"Next Eva", "次のエヴァ"}, {"Fast-forward", "早送り"},
};
static const Text action_hints[KEY_ACTIONS] = {
    [DO_UP ... DO_RIGHT] = {"Walk and choose. The arrow keys always work too.", "移動と選択です。矢印キーもいつでも使えます。"},
    [DO_RUN] = {"Hold it to run, or to walk while always running.", "押している間は走ります。常に走るときは歩きます。"},
    [DO_ALWAYS_RUN] = {"Press once to run without holding a key.", "押すたびに切り替えます。"},
    [DO_CONFIRM] = {"Also Enter, and the left mouse button.", "Ｅｎｔｅｒキーと左クリックも使えます。"},
    [DO_BACK] = {"Hold it to skip. Also Backspace and the right mouse button.", "押し続けるとスキップします。右クリックも使えます。"},
    [DO_STATUS] = {"Status and secrets.", "ステータス画面を開きます。"},
    [DO_MAP] = {"In a battle: the whole map, or the UN forces.", "戦闘中に全体マップを開きます。"},
    [DO_NEXT] = {"On the battle map: go to the next Eva.", "戦闘マップで次のエヴァに移ります。"},
    [DO_FAST] = {"Its speed is under Game.", "速さは「ゲーム」で設定できます。"},
};

/* On the page of mods to get: these or a line that says why there are none, and the way back */
static int rows_here(void)
{
    return (on_offers() ? SDL_max(offers_count, 1) + 1 : book->tabs[tab].count + (on_mods() ? mods_count : 0)) + !!foot();
}
static bool is_foot(int row) { return foot() && row == rows_here() - 1; }
static bool foot_shut(void) { return foot() && book->foot_shut; }      /* it is seen, but cannot be chosen */

static Row row_at(int i)
{
    if (book->tabs[tab].rows)
        return book->tabs[tab].rows[i];
    if (is_foot(i))
        return *foot();
    if (book->tabs[tab].cards)
        return (Row){.kind = LINE, .label = achievement(achievement_at(i)).name, .hint = achievement(achievement_at(i)).goal};
    if (on_offers() && i < offers_count)
        return (Row){.kind = OFFER, .label = {offers[i].name, offers[i].name}};
    if (on_offers() && i)
        return (Row){.kind = BACK, .label = {"Back to your mods", "自分のＭＯＤに戻る"}, .hint = {"Those you have, to switch them on and off.", "ＭＯＤのＯＮ／ＯＦＦを設定できます。"}};
    if (on_offers() && discover_list() == LIST_FAILED)
        return (Row){.kind = DISCOVER, .label = {"Try again", "再試行"}, .hint = {"There is no list of mods. Is there a connection to the internet?", "ＭＯＤの一覧がありません。インターネットの接続を確認してください。"}};
    if (on_offers())
        return (Row){.kind = DISCOVER, .label = discover_list() == LIST_THERE ? (Text){"No mods yet", "まだありません"} : (Text){"Looking for mods...", "確認中"}, .hint = {"", ""}};
    if (on_mods() && i < mods_count)
        return (Row){.kind = MOD, .label = {mods[i]->name, mods[i]->name}};
    if (on_mods() && i == mods_count)
        return (Row){.kind = DISCOVER, .label = {"Discover mods", "ＭＯＤを探す"},
                     .hint = {"Shows mods you can get, from a list on GitHub.", "ＧｉｔＨｕｂの一覧からＭＯＤをダウンロードできます。"}};
    if (on_mods())
        return (Row){.kind = FOLDER, .label = {"Open the mods folder", "ＭＯＤフォルダーを開く"},
                     .hint = {"Put mods there, as .zip archives or folders. Left and right move a mod in the list. Where two change the same thing, the upper one counts.",
                              "ＭＯＤの．ｚｉｐかフォルダーを入れてください。左右で順番を変えられます。同じものを変えるＭＯＤは、上のほうを使います。"}};
    if (i == book->tabs[tab].count - 1)
        return (Row){.kind = RESET, .label = {"Reset all", "すべて元に戻す"}, .hint = on_tab(KEYS) ? (Text){"The keys from the start.", "初めのキーに戻します。"} : (Text){"The buttons from the start.", "初めのボタンに戻します。"}};
    return on_tab(KEYS) ? (Row){.kind = BIND_KEY, .label = action_labels[i], .hint = action_hints[i]} :
        (Row){.kind = BIND_PAD, .label = press_labels[i], .hint = {"Taken buttons change places.", "使用中のボタンとは入れ替わります。"}};
}

static bool there(int i)
{
    caps_runs = options.key[DO_ALWAYS_RUN] == SDL_SCANCODE_CAPSLOCK;
    return !row_at(i).only || *row_at(i).only;
}

/* The game's option screen with tabs: names on plates at the left, values on a rule at the right, and a window that says more.
 * Long pages are one of its lists instead. */
enum { WIDTH = 600, TABS_TOP = 60, TABS_LINE = 84, TOP = 98, STEP = 39, PLATE = 190, HIGH = 27, GLIDE = 20, RULE = 250, RULE_WIDTH = 320 };
enum { LIST_TOP = 93, LIST_STEP = 26, LIST_SHOWN = 8, FOOT_TAKES = 1, FOOT = 294, VALUE = 330, LIST_END = 306, HINT = 335, HINT_HIGH = 86, MOST = 256 };
enum { COLUMNS = 2, CARDS_TOP = 92, CARDS_SHOWN = 4, CARD_SPACE = 8, CARD_STEP = CARD_HIGH + CARD_SPACE, CARDS_END = 308 };
_Static_assert(MOST > (int)MODS_MOST + 2 && MOST > (int)DISCOVER_MOST + 2, "rows");
enum { ON_TABS = -1 };
enum { WIPE = 36, WINDOW = 8, ROWS_GO = 16 };           /* display periods, as in the game */
static bool showing, leaving;
static float left_from;                 /* how much of the bars was in when the player left */
static int chosen, top;                 /* the row, or ON_TABS. top: the first one shown of a list */
static float rolled;                    /* follows `top` */
static bool catching;                   /* the next key or button is bound */
static bool sliding;                    /* the mouse holds a percentage */
static bool holding, carried;           /* the mouse holds a mod, and has moved it */
static bool turned;                     /* to another tab since it opened */
static float view = 640, glide[MOST];   /* glide: how far the chosen plate has moved to the right */
static Uint64 opened_at, left_at, turned_at, drawn_at;

void settings_open(void) { book_open(&settings_book); }

void book_open(const Book *which)
{
    book = which;
    showing = true, tab = tab_first = 0, chosen = top = rolled = 0, leaving = catching = sliding = holding = turned = discovering = false;
    mods_scan();
    memset(glide, 0, sizeof(glide));
    opened_at = drawn_at = ui_ticks();
    command_start();
}

/* How much of the bars is in */
static float bars(void)
{
    return leaving ? left_from - ui_frames(left_at) / WIPE : SDL_min(ui_frames(opened_at) / WIPE, 1);
}

void settings_close(void) { showing = false; }
bool settings_are_open(void) { return showing && !(leaving && bars() <= 0); }

/* This tab's name also tells of a new version. */
static const char *tab_name(int i)
{
    const Text news = {"UPDATE", "更新"}, look = {"DISCOVER MODS", "ＭＯＤを探す"};
    if (i == tab && on_offers())
        return SAY(look);
    return book == &settings_book && i == HERZ && (update_state() == UPDATE_FOUND || update_state() == UPDATE_READY) ? SAY(news) : SAY(book->tabs[i].name);
}

static float left_edge(void) { return (view - WIDTH) / 2; }
static bool listed(void) { return book->tabs[tab].list; }
static bool cards(void) { return book->tabs[tab].cards; }
static int list_shown(void) { return cards() ? CARDS_SHOWN : LIST_SHOWN - (foot() ? FOOT_TAKES : 0); }
static float list_end(void) { return cards() ? CARDS_END : LIST_END - (LIST_SHOWN - list_shown()) * LIST_STEP; }

/* Only rows that are there, one below the other */
static int shown_rows(int *list)
{
    int n = 0;
    for (int i = 0; i < rows_here(); i++)
        if (there(i))
            list[n++] = i;
    return n;
}

/* Those in the list, without the setting below it */
static int list_rows(int *list) { return shown_rows(list) - !!foot(); }

static int line_of(int row)
{
    int list[MOST], n = shown_rows(list);
    for (int i = 0; i < n; i++)
        if (list[i] == row)
            return i;
    return -1;
}

static SDL_FRect row_place(int line)
{
    int list[MOST];
    if (foot() && line == list_rows(list))
        return (SDL_FRect){left_edge(), FOOT, WIDTH, HIGH};
    if (cards())
        return (SDL_FRect){left_edge() + 9 + line % COLUMNS * (CARD_WIDTH + CARD_SPACE), CARDS_TOP + (line / COLUMNS - rolled) * CARD_STEP, CARD_WIDTH, CARD_HIGH};
    if (listed())
        return (SDL_FRect){left_edge() + 9, LIST_TOP + (line - top) * LIST_STEP, WIDTH - 18, LIST_STEP - 2};
    return (SDL_FRect){left_edge(), TOP + line * STEP, WIDTH, HIGH};
}

static UiFont tab_font(void) { return settings_japanese ? UI_TITLE : UI_ITALIC; }

static const float tab_size = 11.6f;

static float tab_width(int i) { return ui_width(tab_font(), tab_size, tab_name(i)); }

/* Which tabs are seen: all, or as many as fit, with the open one among them. */
typedef struct { int first, end; float from, room; } Tabs;
static Tabs tabs_seen(void)
{
    enum { LEAST = UI_SLANT + 7, ARROW = 20, BEFORE = 9 };      /* what a tab needs besides its name, and arrows on the right and left */
    float all = 0;
    for (int i = 0; i < book->count; i++)
        all += tab_width(i) + LEAST;
    if (all <= book->room)
        return (Tabs){0, book->count, 0, book->room};
    for (tab_first = SDL_min(tab_first, tab);; tab_first++) {
        const float from = tab_first ? BEFORE : 0;
        Tabs t = {tab_first, tab_first, from, book->room - ARROW - from};
        for (float used = 0; t.end < book->count && (used += tab_width(t.end) + LEAST) <= t.room; t.end++) {}
        if (t.end > tab)
            return t;
    }
}

static SDL_FRect tab_place(int i)
{
    enum { WIDEST = 60 };                   /* what a tab gets besides its name, if there are only a few */
    const Tabs t = tabs_seen();
    float all = 0, before = 0;
    if (i < t.first || i >= t.end)
        return (SDL_FRect){-1000, TABS_TOP, 0, 0};
    for (int k = t.first; k < t.end; k++)
        all += tab_width(k), before += k < i ? tab_width(k) : 0;
    const float extra = SDL_min((t.room - all) / (t.end - t.first), WIDEST);
    return (SDL_FRect){left_edge() + t.from + before + (i - t.first) * extra, TABS_TOP, tab_width(i) + extra - UI_SLANT - 2, TABS_LINE - TABS_TOP};
}

/* The arrows beside the tabs: the next tab that is not seen, or -1 */
static int tab_beyond(int way)
{
    const Tabs t = tabs_seen();
    return way < 0 ? t.first - 1 : t.end < book->count ? t.end : -1;
}
static SDL_FPoint tab_arrow(int way)
{
    const Tabs t = tabs_seen();
    return (SDL_FPoint){left_edge() + (way < 0 ? -5 : t.from + t.room + 7), TABS_TOP + 12};
}

static bool inside(SDL_FRect r, float x, float y) { return SDL_PointInRectFloat(&(SDL_FPoint){x, y}, &r); }

/* A line has one row, or the cards beside each other */
static int lines(void)
{
    int list[MOST];
    return cards() ? (list_rows(list) + COLUMNS - 1) / COLUMNS : list_rows(list);
}

static void scroll(int to) { top = listed() || cards() ? SDL_clamp(to, 0, SDL_max(lines() - list_shown(), 0)) : 0; }

static void go_to(int to)
{
    discovering = false;
    tab = (to + book->count) % book->count, top = rolled = 0, sliding = holding = false, turned = true, turned_at = ui_ticks();
    memset(glide, 0, sizeof(glide));
    if (chosen != ON_TABS)
        chosen = 0;
    menu_sound(SOUND_MOVE);
}

/* To the mods to get, and back to the line that led there */
static void discover(bool there)
{
    if (there)
        discover_look();
    if (there != discovering)
        discovering = there, chosen = there ? 0 : mods_count, turned = true, turned_at = ui_ticks();
    scroll(chosen - list_shown() + 1);
}

static void move_card(int across, int down);
static void move(int by)
{
    if (cards()) {
        move_card(0, by);
        return;
    }
    int list[MOST], n = shown_rows(list) - foot_shut(), at = chosen == ON_TABS ? -1 : line_of(chosen);
    at += by;
    if (at < -1)
        at = n - 1;
    if (at >= n)
        at = -1;
    chosen = at < 0 ? ON_TABS : list[at];
    scroll(at < 0 ? 0 : SDL_clamp(top, at - list_shown() + 1, at));
    menu_sound(SOUND_MOVE);
}

/* Among the cards. Below the last ones and above the first come the tabs. */
static void move_card(int across, int down)
{
    const int n = rows_here(), last = (n - 1) / COLUMNS;
    int to = chosen + across;
    if (chosen == ON_TABS)
        to = down > 0 ? 0 : last * COLUMNS;
    else if (down && (chosen / COLUMNS + down < 0 || chosen / COLUMNS + down > last))
        to = ON_TABS;
    else if (down)
        to = SDL_min(chosen + down * COLUMNS, n - 1);
    if (across && (to < 0 || to >= n))
        return;
    chosen = to;
    scroll(to == ON_TABS ? 0 : SDL_clamp(top, to / COLUMNS - CARDS_SHOWN + 1, to / COLUMNS));
    menu_sound(SOUND_MOVE);
}

/* The chosen mod, up or down in the list */
static void carry(int by)
{
    const int to = SDL_clamp(chosen + by, 0, mods_count - 1);
    if (to == chosen)
        return;
    mods_move(chosen, to - chosen);
    chosen = to;
    scroll(SDL_clamp(top, to - list_shown() + 1, to));
    menu_sound(SOUND_MOVE);
}

static void set(int *value, int to)
{
    if (*value == to)
        return;
    *value = to;
    menu_sound(SOUND_MOVE);
    if (book->changed) {
        const Row r = row_at(chosen);
        book->changed(&r);
    }
}

static int index_of(const Row *r)
{
    for (int i = 0; i < r->count; i++)
        if (r->choices[i].value == *r->value)
            return i;
    return 0;
}

/* Held for a while, it goes ten times as fast, and then a hundred times if there is far to go. */
static int stepped(const Row *r, int by)
{
    static int row, way, times;
    static Uint64 last;
    const Uint64 now = ui_ticks();
    times = now - last < 200 && row == chosen && way == by ? times + 1 : 0;
    last = now, row = chosen, way = by;
    int step = r->step;
    for (int far = 12; times >= far && step * 40 < r->count - r->least; far += 12)
        step *= 10;
    const int to = *r->value + by * step;
    return SDL_clamp(to - (to - r->least) % step * (step > r->step), r->least, r->count);
}

static void change(int by)
{
    if (chosen == ON_TABS) {
        go_to(tab + by);
        return;
    }
    if (cards()) {
        move_card(by, 0);
        return;
    }
    Row r = row_at(chosen);
    if (r.kind == CHOICE || r.kind == PICK)
        set(r.value, r.choices[(index_of(&r) + by + r.count) % r.count].value);
    if (r.kind == TOGGLE)
        set(r.value, *r.value ^ r.count);
    if (r.kind == NUMBER)
        set(r.value, stepped(&r, by));
    if (r.kind == PERCENT)
        set(r.value, SDL_clamp(*r.value + by * 5, 0, r.count));
    if (r.kind == MOD)
        carry(by);
}

static void choose(void)
{
    if (chosen == ON_TABS) {
        move(1);
        return;
    }
    switch (row_at(chosen).kind) {
    case CHOICE: case TOGGLE: change(1); break;
    case NUMBER: break;
    case PICK: case ACTION: {
        const Row r = row_at(chosen);
        menu_sound(book->done(&r) ? SOUND_YES : SOUND_NO);
        break;
    }
    case UPDATE: {
        const UpdateState now = update_state();
        if (now == UPDATE_READY) {
            overlay_ask_restart();
            break;
        }
        menu_sound(now == UPDATE_CHECKING || now == UPDATE_LOADING ? SOUND_NO : SOUND_YES);
        update_go();
        break;
    }
    case BIND_PAD: case BIND_KEY: catching = true, menu_sound(SOUND_YES); break;
    case RESET:
        if (on_tab(KEYS))
            memcpy(options.key, options_default.key, sizeof(options.key));
        else
            memcpy(options.pad, options_default.pad, sizeof(options.pad));
        menu_sound(SOUND_YES);
        break;
    case MOD:
        menu_sound(mods[chosen]->problem ? SOUND_NO : SOUND_YES);
        mods[chosen]->on ^= !mods[chosen]->problem;
        break;
    case DISCOVER: menu_sound(on_offers() && discover_list() != LIST_FAILED ? SOUND_NO : SOUND_YES), discover(true); break;
    case BACK: menu_sound(SOUND_NO), discover(false); break;
    case OFFER: menu_sound(discover_choose(chosen) ? SOUND_YES : SOUND_NO); break;
    case FOLDER: {
        /* As an address. Letters outside ASCII and the like are written as numbers. */
        char url[4096] = "file://";
        size_t n = strlen(url);
        const char *p = settings_mods_folder ? settings_mods_folder : "";
        if (*p && *p != '/')
            url[n++] = '/';                     /* C:\ */
        for (; *p && n + 4 < sizeof(url); p++) {
            const char c = *p == '\\' ? '/' : *p;
            if (SDL_isalnum((Uint8)c) || strchr("/:-_.~", c))
                url[n++] = c;
            else
                n += SDL_snprintf(url + n, 4, "%%%02X", (Uint8)c);
        }
        url[n] = 0;
        menu_sound(SDL_OpenURL(url) ? SOUND_YES : SOUND_NO);
        break;
    }
    default: break;
    }
}

/* A choice's name, as in a sentence or in capitals. "2x" stays as it is. */
typedef char Name[48];
static const char *choice_name(const Row *r, int i, bool capitals, Name out)
{
    const bool confirm = r->value == &options.cross_confirms;       /* what it is called on this controller */
    SDL_strlcpy(out, confirm ? prompts_name(i ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST) : SAY(r->choices[i].name), sizeof(Name));
    for (char *c = out; capitals && *c; c++)
        if (c == out || !SDL_isdigit(c[-1]))
            *c = (char)SDL_toupper(*c);
    return out;
}

/* 12,345 and its unit */
static void number_name(const Row *r, Name out)
{
    char digits[16];
    int n = SDL_snprintf(digits, sizeof(digits), "%d", SDL_abs(*r->value)), at = 0;
    if (*r->value < 0)
        out[at++] = '-';
    for (int i = 0; i < n; i++) {
        out[at++] = digits[i];
        if ((n - i) % 3 == 1 && i < n - 1)
            out[at++] = ',';
    }
    SDL_strlcpy(out + at, r->unit.en ? SAY(r->unit) : "", sizeof(Name) - at);
}

/* Values: all choices beside each other, as large as there is room for, or the one between two arrows. A percentage is a meter. */
enum { SIZE = 17, SMALLEST = 11, SPACE = 14, EDGE = 10, NEAR = 8, ALIGNED = 110, MARKS = 40, ARROWS = 45 };
static float choices_width(const Row *r, float size, int count)
{
    float width = 0;
    Name name;
    for (int i = 0; i < count; i++)
        width += ui_width(UI_SERIF, size, choice_name(r, i, true, name));
    return width;
}

static float choice_size(const Row *r)
{
    const float room = RULE_WIDTH - 2 * EDGE - (r->count - 1) * SPACE;
    return SDL_min(SIZE, SIZE * room / choices_width(r, SIZE, r->count));
}

static bool side_by_side(const Row *r) { return r->kind == CHOICE && choice_size(r) >= SMALLEST; }

/* Where the first choice begins, from the rule's end. ON and OFF have a place of their own; all others on a page begin below each
 * other, where the longest has to. If that is almost the place of ON, it is theirs too. */
static float choices_start(const Row *r)
{
    float start = ALIGNED;
    if (r->below_on) {
        const Row on = {SWITCH};
        return start + (choices_width(&on, SIZE, 1) - choices_width(r, choice_size(r), 1)) / 2;
    }
    for (int i = 0; i < book->tabs[tab].count; i++) {
        const Row other = row_at(i);
        if (other.kind == CHOICE && there(i) && side_by_side(&other))
            start = SDL_min(start, RULE_WIDTH - EDGE - choices_width(&other, choice_size(&other), other.count) - (other.count - 1) * SPACE);
    }
    if (!strcmp(r->choices[0].name.en, "ON") && start < ALIGNED - NEAR)
        return ALIGNED;
    return start;
}

/* Its letters. The last choice ends where the rule does. */
static SDL_FRect choice_place(const Row *r, int i, SDL_FRect row, float *space)
{
    const float size = choice_size(r), all = choices_width(r, size, r->count), start = choices_start(r);
    Name name;
    *space = (RULE_WIDTH - EDGE - start - all) / SDL_max(r->count - 1, 1);
    return (SDL_FRect){row.x + RULE + start + choices_width(r, size, i) + i * *space, row.y, ui_width(UI_SERIF, size, choice_name(r, i, true, name)), row.h};
}

static SDL_FRect meter_place(SDL_FRect row) { return (SDL_FRect){row.x + RULE + EDGE, row.y + 4, 230, 17}; }

static void slide(float x)
{
    Row r = row_at(chosen);
    SDL_FRect bar = meter_place(row_place(line_of(chosen)));
    set(r.value, SDL_clamp((int)lroundf((x - bar.x) / bar.w * r.count / 5) * 5, 0, r.count));
}

static int pointed_line(float x, float y)
{
    int list[MOST], n = list_rows(list);
    if (foot() && !foot_shut() && inside((SDL_FRect){left_edge(), FOOT - 5, WIDTH, HIGH + 10}, x, y))
        return n;
    for (int i = 0; cards() && i < n && y >= TABS_LINE && y < CARDS_END; i++)
        if (inside(row_place(i), x, y))
            return i;
    if (cards())
        return -1;
    const int first = listed() ? LIST_TOP : TOP - 5, step = listed() ? LIST_STEP : STEP;
    const int line = (int)floorf((y - first) / step);
    if (x < left_edge() || x >= left_edge() + WIDTH || y < first || (listed() && line >= list_shown()))
        return -1;
    return top + line < n ? top + line : -1;
}

static int pointed_tab(float x, float y)
{
    for (int way = -1; way <= 1; way += 2)
        if (tab_beyond(way) >= 0 && fabsf(x - tab_arrow(way).x) < 10 && fabsf(y - tab_arrow(way).y) < 12)
            return tab_beyond(way);
    for (int i = 0; i < book->count; i++)
        if (inside(tab_place(i), x, y))
            return i;
    return -1;
}

/* The arrows of a list, where there is more */
static SDL_FPoint arrow_place(int way) { return (SDL_FPoint){left_edge() + WIDTH - 19, way < 0 ? TABS_LINE + 1 : list_end() - 1}; }
static bool more(int way) { return (listed() || cards()) && (way < 0 ? top > 0 : top + list_shown() < lines()); }

static int pointed_arrow(float x, float y)
{
    for (int way = -1; way <= 1; way += 2) {
        const SDL_FPoint at = arrow_place(way);
        if (more(way) && fabsf(x - at.x) < 13 && fabsf(y - (at.y + way * 4)) < 13)
            return way;
    }
    return 0;
}

static bool over(void)                  /* a row or a tab, which light up */
{
    float x, y;
    return command_mouse(&x, &y) && !pointed_arrow(x, y) && (pointed_line(x, y) >= 0 || pointed_tab(x, y) >= 0);
}

static void point(void)
{
    float x, y;
    int list[MOST];
    if (!command_mouse(&x, &y) || pointed_arrow(x, y))
        return;
    shown_rows(list);
    const int line = pointed_line(x, y);
    const int now = line >= 0 ? list[line] : pointed_tab(x, y) >= 0 ? ON_TABS : chosen;
    if (now != chosen && now != ON_TABS)
        menu_sound(SOUND_MOVE);
    chosen = now;
}

static void click(void)
{
    float x, y;
    if (!command_mouse(&x, &y))
        return;
    if (pointed_arrow(x, y)) {
        scroll(top + pointed_arrow(x, y) * (cards() ? CARDS_SHOWN : LIST_SHOWN) / 2);
        menu_sound(SOUND_MOVE);
        return;
    }
    if (pointed_tab(x, y) >= 0) {
        if (pointed_tab(x, y) != tab)
            go_to(pointed_tab(x, y));
        return;
    }
    if (pointed_line(x, y) < 0)
        return;
    point();
    Row r = row_at(chosen);
    SDL_FRect row = row_place(line_of(chosen));
    if (r.kind == PERCENT) {
        SDL_FRect bar = meter_place(row);
        sliding = x >= bar.x - 8 && x <= bar.x + bar.w + 8;
        if (sliding)
            slide(x);
    } else if (r.kind == CHOICE && listed() && !is_foot(chosen)) {
        change(x > row.x + row.w - VALUE && x < row.x + row.w - VALUE / 2 ? -1 : 1);
    } else if (r.kind == CHOICE && side_by_side(&r)) {
        for (int i = 0; i < r.count; i++) {
            float space;
            const SDL_FRect at = choice_place(&r, i, row, &space);
            if (x >= at.x - space / 2 && x < at.x + at.w + space / 2) {
                set(r.value, r.choices[i].value);
                return;
            }
        }
        change(1);
    } else if (r.kind == MOD) {             /* it is switched when the button is let go, unless it was moved */
        holding = true, carried = false;
    } else if (r.kind == PICK && (x < row.x + RULE + ARROWS || x > row.x + RULE + RULE_WIDTH - ARROWS)) {
        if (x >= row.x + RULE)
            change(x < row.x + RULE + RULE_WIDTH / 2 ? -1 : 1);
        else
            choose();
    } else if (r.kind == CHOICE || r.kind == NUMBER) {      /* left of the middle of the value goes back */
        change(x > row.x + RULE && x < row.x + RULE + RULE_WIDTH / 2 ? -1 : 1);
    } else {
        choose();
    }
}

void book_leave(void) { left_from = bars(), leaving = true, left_at = ui_ticks(); }

static void leave(void)
{
    menu_sound(SOUND_NO);
    book_leave();
}

static void act(Command c)
{
    float x, y;
    switch (c) {
    case COMMAND_UP: move(-1); break;
    case COMMAND_DOWN: move(1); break;
    case COMMAND_LEFT: change(-1); break;
    case COMMAND_RIGHT: change(1); break;
    case COMMAND_BEFORE: go_to(tab - 1); break;
    case COMMAND_AFTER: go_to(tab + 1); break;
    case COMMAND_YES: choose(); break;
    case COMMAND_NO: case COMMAND_HIDE:
        if (on_offers() && c == COMMAND_NO)
            menu_sound(SOUND_NO), discover(false);
        else
            leave();
        break;
    case COMMAND_CLICK: click(); break;
    case COMMAND_MOVED:
        sliding &= command_dragging(), holding &= command_dragging();
        if (holding && command_mouse(&x, &y)) {
            const int line = pointed_line(x, y);
            if (line >= 0 && SDL_min(line, mods_count - 1) != chosen)
                carry(line - chosen), carried = true;
            break;
        }
        if (sliding && command_mouse(&x, &y))
            slide(x);
        else
            point();
        break;
    case COMMAND_WHEEL_UP: case COMMAND_WHEEL_DOWN: {
        const int by = c == COMMAND_WHEEL_UP ? 1 : -1;
        if (cards())
            scroll(top - by);
        else if (listed())
            scroll(top - by), point();
        else if (over() && chosen != ON_TABS && (row_at(chosen).kind == PERCENT || row_at(chosen).kind == NUMBER))
            change(by);
        break;
    }
    default: break;
    }
}

static void bind(int input)
{
    if (on_tab(KEYS))
        options_bind(options.key, KEY_ACTIONS, chosen, input);
    else
        options_bind(options.pad, PAD_PRESSES, chosen, input);
    catching = false;
    menu_sound(SOUND_YES);
}

/* A key or button for the chosen row. Escape and a click are no key. */
static void caught(const SDL_Event *e)
{
    const int key = e->key.scancode;
    if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN || (e->type == SDL_EVENT_KEY_DOWN && key == SDL_SCANCODE_ESCAPE))
        catching = false, menu_sound(SOUND_NO);
    else if (e->type == SDL_EVENT_KEY_DOWN && on_tab(KEYS) && !e->key.repeat && !(key >= SDL_SCANCODE_F7 && key <= SDL_SCANCODE_F11))
        bind(key);
    else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && on_tab(BUTTONS))
        bind(e->gbutton.button);
    else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && on_tab(BUTTONS) && e->gaxis.value >= 16384 &&
             (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || e->gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER))
        bind(PAD_TRIGGER + e->gaxis.axis);
}

void settings_look_again(void)
{
    char *id = on_mods() && !on_offers() && chosen >= 0 && chosen < mods_count ? SDL_strdup(mods[chosen]->id) : NULL;
    mods_scan(), holding = false;
    for (int i = 0; id && i < mods_count; i++)
        if (!strcmp(mods[i]->id, id))
            chosen = i;
    SDL_free(id);
    chosen = SDL_min(chosen, rows_here() - 1), scroll(top);
}

void settings_event(const SDL_Event *e)
{
    if (!showing || leaving)
        return;
    if (e->type == SDL_EVENT_WINDOW_FOCUS_GAINED)       /* maybe from the mods folder */
        settings_look_again();
    if (holding && e->type == SDL_EVENT_MOUSE_BUTTON_UP) {
        holding = false;
        if (!carried)
            choose();
    }
    if (catching)
        caught(e);
    else
        act(command_of(e));
}

/* What there is to say of the version, beside its row and in the window below */
static void draw_update(SDL_FRect row, float rule)
{
    static const Text values[] = {
        [UPDATE_UNKNOWN] = {"%s", "%s"}, [UPDATE_CHECKING] = {"CHECKING...", "確認中"}, [UPDATE_NEWEST] = {"%s, THE NEWEST", "%s（最新）"},
        [UPDATE_FOUND] = {"GET %s", "%sを入手"}, [UPDATE_READY] = {"%s IS READY", "%s（準備完了）"}, [UPDATE_FAILED] = {"TRY AGAIN", "再試行"},
    };
    const UpdateState now = update_state();
    char text[64];
    if (now == UPDATE_LOADING) {
        snprintf(text, sizeof(text), "%d%%", update_percent());
        ui_meter(meter_place(row), MARKS, update_percent() / 100.0f);
        ui_text(UI_SERIF, SIZE, rule + RULE_WIDTH - EDGE, row.y + 17, 1, ui_cream, text);
        return;
    }
    snprintf(text, sizeof(text), SAY(values[now]), now == UPDATE_FOUND || now == UPDATE_READY ? update_version() : HERZ_VERSION);
    ui_text(UI_SERIF, SIZE, rule + RULE_WIDTH / 2, row.y + 17, 0.5f, ui_cream, text);
}

static const char *update_hint(void)
{
    const Text look = {"Choose it to look for a new version.", "選ぶと新しいバージョンを確認します。"};
    const Text wait = {"Looking for a new version.", "新しいバージョンを確認しています。"};
    const Text load = {"A new version is there. Choose it to install it. Your saves, settings and mods stay.", "新しいバージョンがあります。選ぶとインストールします。セーブ、設定、ＭＯＤはそのまま残ります。"};
    const Text page = {"A new version is there. Choose it to open its page.", "新しいバージョンがあります。選ぶとダウンロードのページを開きます。"};
    const Text loading = {"Downloading. You can go on playing.", "ダウンロードしています。このままゲームを続けられます。"};
    const Text ready = {"Choose it to restart. If not, you get it the next time you start HERZ.", "選ぶと再起動します。次にＨＥＲＺを起動したときにも新しいバージョンになります。"};
    const Text failed = {"That did not work. Is there a connection to the internet?", "うまくいきませんでした。インターネットの接続を確認してください。"};
    switch (update_state()) {
    case UPDATE_CHECKING: return SAY(wait);
    case UPDATE_FOUND: return update_by_hand() ? SAY(page) : SAY(load);
    case UPDATE_LOADING: return SAY(loading);
    case UPDATE_READY: return SAY(ready);
    case UPDATE_FAILED: return SAY(failed);
    default: return SAY(look);
    }
}

/* All of it is drawn at its place plus `off`: rows come in from the sides. */
static void draw_value(const Row *r, SDL_FRect row, float off)
{
    const float rule = row.x + RULE + off, line = row.y + 17;
    row.x += off;
    ui_rule(rule, row.y + HIGH - 1, RULE_WIDTH);
    if (r->kind == UPDATE) {
        draw_update(row, rule);
        return;
    }
    if (r->kind == PERCENT) {
        char text[8];
        snprintf(text, sizeof(text), "%d%%", *r->value);
        ui_meter(meter_place(row), MARKS, (float)*r->value / r->count);
        ui_text(UI_SERIF, SIZE, rule + RULE_WIDTH - EDGE, line, 1, ui_cream, text);
        return;
    }
    if (r->kind == ACTION) {
        ui_text(UI_SERIF, SIZE, rule + RULE_WIDTH / 2, line, 0.5f, ui_cream, SAY(r->choices->name));
        return;
    }
    Name name;
    if (side_by_side(r)) {
        for (int k = 0; k < r->count; k++) {
            float space;
            const SDL_FRect at = choice_place(r, k, row, &space);
            ui_text(UI_SERIF, choice_size(r), at.x, line, 0, ui_faded(ui_cream, r->choices[k].value == *r->value ? 1 : 0.5f), choice_name(r, k, true, name));
        }
    } else {
        if (r->kind == NUMBER)
            number_name(r, name);
        else
            choice_name(r, index_of(r), true, name);
        ui_text(UI_SERIF, SDL_min(SIZE, SIZE * (RULE_WIDTH - 2 * ARROWS) / ui_width(UI_SERIF, SIZE, name)), rule + RULE_WIDTH / 2, line, 0.5f, ui_cream, name);
        ui_arrow(rule + EDGE + 10, row.y + 12, UI_LEFT), ui_arrow(rule + RULE_WIDTH - EDGE - 10, row.y + 12, UI_RIGHT);
    }
}

/* What there is to say of a mod to get, beside its row and in the window below */
static const char *offer_value(int i)
{
    static const Text values[] = {
        [OFFER_NEW] = {"Get", "入手"}, [OFFER_UPDATE] = {"Update", "更新"}, [OFFER_INSTALLED] = {"Installed", "インストール済み"}, [OFFER_TOO_NEW] = {"Not usable", "使用不可"},
        [OFFER_WAITING] = {"Waiting", "待機中"}, [OFFER_NO_ANSWER] = {"Try again", "再試行"}, [OFFER_NO_ROOM] = {"Try again", "再試行"}, [OFFER_WRONG] = {"Try again", "再試行"},
    };
    static char text[8];
    if (discover_offer(i) != OFFER_LOADING)
        return SAY(values[discover_offer(i)]);
    snprintf(text, sizeof(text), "%d%%", discover_percent());
    return text;
}

/* What a key or button row is bound to */
static const char *bound(const Row *r, int i)
{
    const Text on = {"ON", "ＯＮ"}, off = {"OFF", "ＯＦＦ"}, not = {"Not usable", "使用不可"};
    if (r->kind == TOGGLE)
        return *r->value & r->count ? SAY(on) : SAY(off);
    if (r->kind == LINE)
        return SAY(r->choices->name);
    if (r->kind == CHOICE)
        return SAY(r->choices[index_of(r)].name);
    if (r->kind == OFFER)
        return offer_value(i);
    if (r->kind == MOD)
        return SAY(mods[i]->problem ? not : mods[i]->on ? on : off);
    const char *name = r->kind == BIND_KEY ? SDL_GetScancodeName(options.key[i]) : r->kind == BIND_PAD ? prompts_name(options.pad[i]) : "";
    return *name || (r->kind != BIND_KEY && r->kind != BIND_PAD) ? name : "-";
}

/* A text, cut off with dots if it is longer than `width` */
static const char *fitted(const char *text, float size, float width, char *out, size_t room)
{
    SDL_strlcpy(out, text, room);
    for (size_t n = strlen(out); n && ui_width(UI_MONO, size, out) > width;) {
        while (n && (out[--n] & 0xC0) == 0x80) {}
        SDL_strlcpy(out + n, "...", room - n);
    }
    return out;
}

static void draw_more(void)
{
    for (int way = -1; way <= 1; way += 2)
        if (more(way))
            ui_arrow(arrow_place(way).x, arrow_place(way).y + way * ui_bob(), way < 0 ? UI_UP : UI_DOWN);
}

/* One of the game's lists: a red bar on the chosen line, and arrows that move where there is more */
static void draw_list(const int *list, int n, bool lit)
{
    const float left = left_edge();
    ui_folder((SDL_FRect){left, TABS_LINE, WIDTH, list_end() - TABS_LINE}, tab_place(tab), false);
    for (int line = top; line < n && line < top + list_shown(); line++) {
        const Text wait = {"Press now...", "押してください"};
        const Row r = row_at(list[line]);
        const bool on = lit && chosen == list[line];
        const SDL_FRect row = row_place(line);
        const SDL_FColor c = on ? ui_white : ui_grey;
        if (on)
            ui_red(row);
        const bool loads = r.kind == OFFER && discover_offer(list[line]) == OFFER_LOADING;
        char name[256];
        const char *value = on && catching ? SAY(wait) : bound(&r, list[line]);
        const float room = r.kind == FOLDER || r.kind == ACTION || r.kind == DISCOVER ? WIDTH - 26  :
            r.kind == LINE || r.kind == OFFER ? WIDTH - 44 - ui_width(UI_MONO, 17, value) - (loads ? 150 : 0) : 440;
        ui_text(UI_MONO, 17, row.x + 4, row.y + 18, 0, c, fitted(SAY(r.label), 17, room, name, sizeof(name)));
        if (r.kind == CHOICE) {
            ui_text(UI_MONO, 17, row.x + row.w - VALUE / 2, row.y + 18, 0.5f, c, value);
            ui_arrow(row.x + row.w - VALUE + 10, row.y + 12, UI_LEFT), ui_arrow(row.x + row.w - 10, row.y + 12, UI_RIGHT);
            continue;
        }
        if (loads)
            ui_meter((SDL_FRect){row.x + row.w - 190, row.y + 6, 130, 12}, MARKS / 2, discover_percent() / 100.0f);
        ui_text(UI_MONO, 17, row.x + row.w - 6, row.y + 18, 1, on && catching ? ui_yellow : c, value);
    }
    draw_more();
}

/* The achievements, which come in one after the other, and below them how many are earned: a mark for each */
static void draw_cards(int n, bool lit, float since, float gone)
{
    const float left = left_edge();
    char count[24];
    ui_folder((SDL_FRect){left, TABS_LINE, WIDTH, CARDS_END - TABS_LINE}, tab_place(tab), false);
    ui_clip(view, TABS_LINE + 2.4f, CARDS_END - 2.4f);
    for (int i = 0; i < n; i++) {
        SDL_FRect r = row_place(i);
        if (r.y + r.h <= TABS_LINE || r.y >= CARDS_END)
            continue;
        const float come = ui_ease((since - 3 * (i / COLUMNS - top) - 2 * (i % COLUMNS)) / 14);
        ui_fade(gone * come);
        r.x -= (1 - come) * 26;
        achievement_card(achievement_at(i), r, false, 0);
        if (lit && chosen == i)
            ui_frame(r);
    }
    ui_clip(view, 0, 480);
    ui_fade(gone * since / WINDOW);
    draw_more();
    snprintf(count, sizeof(count), "%d / %d", achievements_earned(), ACHIEVEMENTS);
    ui_text(UI_SERIF, 16, left + 11, HINT - 8, 0, ui_cream, count);
    ui_meter((SDL_FRect){left + 82, HINT - 18, 468, 9}, ACHIEVEMENTS, (float)achievements_earned() / ACHIEVEMENTS);
}

/* In lines of the given width, no more than there is room for. Japanese can break anywhere but before a stop. */
static void draw_text(float x, float y, float width, const char *text)
{
    enum { TEXT = 17, NEXT = 25 };
    while (*text && y < HINT + HINT_HIGH) {
        const char *at = text, *end = NULL;     /* end: of the line, where it last could */
        char line[256];
        for (;;) {
            const char *before = at;
            const Uint32 code = SDL_StepUTF8(&at, NULL);
            const bool stop = code == 0x3001 || code == 0x3002;
            if (!code || code == ' ' || (code > 0x2E80 && !stop && before > text))
                end = before;
            if (!code)
                break;
            SDL_strlcpy(line, text, SDL_min((size_t)(at - text) + 1, sizeof(line)));
            if (!stop && end && ui_width(UI_MONO, TEXT, line) > width)
                break;
        }
        if (!end || end == text)                /* one long word */
            for (end = at - 1; (*end & 0xC0) == 0x80; end--) {}
        SDL_strlcpy(line, text, SDL_min((size_t)(end - text) + 1, sizeof(line)));
        if (y + NEXT >= HINT + HINT_HIGH && *end)
            fitted(text, TEXT, width, line, sizeof(line));
        ui_text(UI_MONO, TEXT, x, y, 0, ui_grey, line);
        y += NEXT;
        for (text = end; *text == ' '; text++) {}
    }
}

static void draw_achievement(float x, float y)
{
    const Text earned = {"EARNED", "達成"};
    const Achievement a = achievement(achievement_at(chosen));
    char count[24] = "";
    if (a.need)
        snprintf(count, sizeof(count), "%d / %d", a.done, a.need);
    ui_text(UI_SERIF, 17, x, y, 0, a.earned ? ui_cream : ui_faded(ui_cream, 0.7f), SAY(a.name));
    ui_text(UI_SERIF, 15, x + WIDTH - 26, y, 1, a.earned ? ui_yellow : ui_grey, a.earned ? SAY(earned) : count);
    draw_text(x, y + 25, WIDTH - 26, SAY(a.goal));
}

static void draw_mod(const Mod *m, float x, float y)
{
    static const Text problems[] = {
        [MOD_NO_INFO] = {"It has no mod.json, so it is no mod for this game.", "ｍｏｄ．ｊｓｏｎがないため、使えません。"},
        [MOD_DAMAGED] = {"It is damaged or cannot be read.", "壊れているか、読み込めません。"},
        [MOD_NEWER] = {"It needs a newer version of the game.", "新しいバージョンが必要です。"},
        [MOD_MISFIT] = {"It does not fit this version of the game.", "このバージョンには使えません。"},
    };
    const Text wait = {"From the next loaded game, or the main menu.", "次のロードかタイトル画面から変わります。"};
    const Text japanese = {"Used while the text language is English.", "テキスト言語が英語のときに使います。"};
    char line[256] = "";
    if (m->problem)
        SDL_strlcpy(line, SAY(problems[m->problem]), sizeof(line));
    else if (settings_waits)
        SDL_strlcpy(line, SAY(wait), sizeof(line));
    else if (m->translation && m->on && settings_japanese)
        SDL_strlcpy(line, SAY(japanese), sizeof(line));
    else
        snprintf(line, sizeof(line), "%s%s%s", m->version ? m->version : "", m->version && m->author ? ", " : "", m->author ? m->author : "");
    char cut[256];
    if (*line)
        draw_text(x, y, WIDTH - 26, fitted(line, 17, WIDTH - 26, cut, sizeof(cut)));
    if (m->about)
        draw_text(x, y + (*line ? 25 : 0), WIDTH - 26, m->about);
}

static void draw_offer(int i, float x, float y)
{
    static const Text states[] = {
        [OFFER_UPDATE] = {"A new version is there: %s, %s", "新しいバージョンがあります：%s、%s"},
        [OFFER_TOO_NEW] = {"It needs a newer version of the game.", "新しいバージョンが必要です。"},
        [OFFER_WAITING] = {"It comes after the other one.", "ほかのダウンロードが終わるのを待っています。"},
        [OFFER_LOADING] = {"Downloading. You can go on playing. Choose it to stop.", "ダウンロードしています。もう一度選ぶと止まります。"},
        [OFFER_NO_ANSWER] = {"That did not work. Choose it to go on.", "うまくいきませんでした。選ぶと続きから始めます。"},
        [OFFER_NO_ROOM] = {"It cannot be saved. Is there room on the disk?", "保存できません。空き容量を確認してください。"},
        [OFFER_WRONG] = {"It is damaged or not the file it should be.", "壊れているか、正しいファイルではありません。"},
    };
    const Text wait = {"From the next loaded game, or the main menu.", "次のロードかタイトル画面から変わります。"};
    const Offer *o = &offers[i];
    const OfferState now = discover_offer(i);
    char size[24], line[256], cut[256];
    if (o->size >= 1000000000)
        snprintf(size, sizeof(size), "%.1f GB", o->size / 1e9);
    else
        snprintf(size, sizeof(size), "%.1f MB", SDL_max(o->size / 1e6, 0.1));
    if (now == OFFER_UPDATE)
        snprintf(line, sizeof(line), SAY(states[now]), o->version, size);
    else if (now == OFFER_INSTALLED && settings_waits)
        SDL_strlcpy(line, SAY(wait), sizeof(line));
    else if (now == OFFER_NEW || now == OFFER_INSTALLED)
        snprintf(line, sizeof(line), "%s%s%s, %s", o->version, o->author ? ", " : "", o->author ? o->author : "", size);
    else
        SDL_strlcpy(line, SAY(states[now]), sizeof(line));
    draw_text(x, y, WIDTH - 26, fitted(line, 17, WIDTH - 26, cut, sizeof(cut)));
    if (o->about)
        draw_text(x, y + 25, WIDTH - 26, o->about);
}

/* What the chosen line is set to, and what it does */
static void draw_hint(void)
{
    const Text key = {"Press a key. Escape cancels.", "キーを押してください。Ｅｓｃで取り消します。"};
    const Text button = {"Press a button. Escape on the keyboard cancels.", "ボタンを押してください。キーボードのＥｓｃで取り消します。"};
    const Text now = {"Current: %s", "現在の設定：%s"};
    const float x = left_edge() + 13, y = HINT + 24;
    const Row r = row_at(chosen);
    char text[80];
    Name name = "";
    if (catching) {
        draw_text(x, y, WIDTH - 26, on_tab(KEYS) ? SAY(key) : SAY(button));
        return;
    }
    if (cards()) {
        draw_achievement(x, y);
        return;
    }
    if (r.kind == MOD) {
        draw_mod(mods[chosen], x, y);
        return;
    }
    if (r.kind == OFFER) {
        draw_offer(chosen, x, y);
        return;
    }
    if (r.kind == UPDATE) {
        draw_text(x, y, WIDTH - 26, update_hint());
        return;
    }
    const char *note = book->note ? book->note(&r) : NULL;
    if (note) {
        draw_text(x, y, WIDTH - 26, note);
        return;
    }
    if (r.kind == PERCENT)
        snprintf(name, sizeof(name), "%d%%", *r.value);
    else if (r.kind == CHOICE || r.kind == PICK)
        choice_name(&r, index_of(&r), false, name);
    else if (r.kind == NUMBER)
        number_name(&r, name);
    else if (r.kind == ACTION || r.kind == LINE || r.kind == DISCOVER || r.kind == BACK || r.kind == FOLDER)
        *name = 0;
    else
        SDL_strlcpy(name, bound(&r, chosen), sizeof(name));
    if (*name)
        snprintf(text, sizeof(text), SAY(now), name), draw_text(x, y, WIDTH, text);
    draw_text(x, y + (*name ? 25 : 0), WIDTH - 26, SAY(r.hint));
}

static void draw_tabs(bool lit)
{
    for (int way = -1; way <= 1; way += 2)
        if (tab_beyond(way) >= 0)
            ui_arrow(tab_arrow(way).x + way * ui_bob(), tab_arrow(way).y, way < 0 ? UI_LEFT : UI_RIGHT);
    const SDL_FRect gap = tab_place(tab);
    float x, y;
    const bool with_mouse = command_mouse(&x, &y);
    ui_folder((SDL_FRect){left_edge(), TABS_LINE, WIDTH, 0}, gap, true);
    for (int i = 0; i < book->count; i++) {
        const SDL_FRect r = tab_place(i);
        const bool open_one = i == tab, on = with_mouse ? lit && pointed_tab(x, y) == i : open_one && lit && chosen == ON_TABS;
        if (r.w > 0)
            ui_tab(r, on ? 1 : open_one ? 0.55f : 0);
        if (r.w <= 0)
            continue;
        ui_text(tab_font(), tab_size, r.x + (r.w + UI_SLANT / 2) / 2, r.y + 17.5f, 0.5f, on ? ui_white : ui_faded(ui_cream, open_one ? 1 : 0.5f), tab_name(i));
    }
}

/* A setting's plate and value. `come`: how far it is on its way in. `step`: display periods since the last picture */
static void draw_row(int i, SDL_FRect row, bool on, float come, float step, float gone)
{
    const Row r = row_at(i);
    const float rest = 1 - ui_ease(come);
    glide[i] = SDL_clamp(glide[i] + (on ? step : -step) / 8, 0, 1);
    SDL_FRect plate = {row.x - 10 + glide[i] * GLIDE, row.y, PLATE, HIGH};
    plate.x -= rest * (plate.x + PLATE + 10);
    ui_fade(gone * (on ? 1 : 0.5f));
    ui_plate(plate);
    ui_label(SDL_min(16, 16 * (PLATE - 20) / ui_width(UI_SERIF, 16, SAY(r.label))), plate.x + 11, row.y + 19.5f, SAY(r.label));
    ui_fade(gone);
    if (on && come >= 1)
        ui_frame(plate);
    draw_value(&r, row, rest * (view - row.x - RULE + 10));
}

void settings_draw(float wide)
{
    int list[MOST];
    const Uint64 now = ui_ticks();
    const float step = SDL_min(now - drawn_at, 50) * 0.06f;
    drawn_at = now, view = wide;
    if (on_offers() && chosen >= rows_here())   /* another list has come */
        chosen = 0, scroll(0);
    if (!leaving && !catching && !overlay_is_open())
        act(command_repeat());
    const float in = SDL_clamp(bars(), 0, 1), age = ui_frames(opened_at), left = left_edge();
    const bool lit = !leaving && !overlay_is_open() && (command_lit(over()) || catching || sliding);
    const int n = shown_rows(list);
    const float gone = leaving ? 1 - ui_frames(left_at) / ROWS_GO : 1;      /* the rows go before the bars */
    ui_backdrop(view, in, leaving ? -1 : age - WIPE);
    ui_wipe(in, view, false);
    ui_gold(false, view, 1);
    ui_text(UI_TITLE, 32, view / 2 + 302, 52, 1, ui_cream, book->title);
    ui_wipe(in, view, true);
    ui_gold(true, view, 1);
    ui_text(UI_ITALIC, 16, left - 12, 454, 0, ui_cream, book->corner);
    ui_plain(), ui_fade(gone);
    if (!leaving)
        ui_wipe((age - 10) / WIPE, view, false);
    draw_tabs(lit);
    ui_plain();
    const float since = turned ? ui_frames(turned_at) : age;
    const int in_list = listed() || cards() ? list_rows(list) : 0;
    if (cards()) {
        const bool rolls = rolled != top;
        rolled += (top - rolled) * (1 - expf(-step / 4));
        if (fabsf(top - rolled) < 0.01f)
            rolled = top;
        if (rolls && rolled == top && !leaving && !overlay_is_open())
            point();                            /* another card is below the mouse now */
        ui_fade(leaving ? gone : since / WINDOW);
        draw_cards(n, lit, leaving ? 100 : turned ? since : since - WIPE / 2, gone);
    }
    if (listed()) {
        ui_fade(leaving ? gone : since / WINDOW);
        draw_list(list, in_list, lit);
    }
    for (int line = in_list; line < n; line++) {
        const int at = line - in_list;
        draw_row(list[line], row_place(line), lit && chosen == list[line], turned ? since / (14 + 2 * at) : (since - WIPE / 2) / (24 + 3 * at), step,
                 foot_shut() ? gone * 0.5f : gone);
    }
    ui_fade(leaving ? 0 : (age - WIPE) / WINDOW);
    ui_window((SDL_FRect){left, HINT, WIDTH, HINT_HIGH});
    if (catching || (lit && chosen != ON_TABS))
        draw_hint();
    else if (cards() && achievements_note())
        draw_text(left + 13, HINT + 24, WIDTH - 26, achievements_note());
    ui_plain();
}
