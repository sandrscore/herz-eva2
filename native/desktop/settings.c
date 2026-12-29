/* The settings screen (settings.h). A setting is a line in one of the tables below. */
#include "settings.h"
#include "command.h"
#include "input.h"
#include "options.h"
#include "overlay.h"
#include "prompts.h"
#include "ui.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct { const char *en, *ja; } Text;
#define SAY(t) (settings_japanese ? (t).ja : (t).en)

int settings_game[GAME_SETTINGS];
bool settings_changed, settings_japanese, settings_pack;

typedef enum { CHOICE, PERCENT, BIND_PAD, BIND_KEY, RESET } Kind;
typedef struct { Text name; int value; } Choice;
typedef struct {
    Kind kind;
    Text label, hint;
    int *value;
    const Choice *choices;
    int count;              /* of choices, or the highest percentage */
    const bool *only;       /* it is there only if this is set */
} Row;

#define CHOICES(...) .choices = (const Choice[]){__VA_ARGS__}, .count = SDL_arraysize(((const Choice[]){__VA_ARGS__}))
#define OFF_ON CHOICES({{"OFF", "ＯＦＦ"}, 0}, {{"ON", "ＯＮ"}, 1})
#define ON_OFF CHOICES({{"OFF", "ＯＦＦ"}, 1}, {{"ON", "ＯＮ"}, 0})      /* the game's own way */

static const Row game_rows[] = {
    {CHOICE, {"Passage of time", "時間経過速度"}, {"How fast time goes by in the game. Battles are not affected. Kept in your save.", "ゲーム中の時間経過速度を設定できます。戦闘の速度には関係ありません。"},
     &settings_game[GAME_SPEED], CHOICES({{"SLOW", "遅い"}, 2}, {{"NORMAL", "普通"}, 0}, {{"FAST", "速い"}, 1})},
    {CHOICE, {"Fast-forward speed", "早送りの速さ"}, {"Busy scenes may not reach the higher ones.", "場面によっては速くならないことがあります。"},
     &options.fast_speed, CHOICES({{"2x", "２倍"}, 2}, {{"3x", "３倍"}, 3}, {{"4x", "４倍"}, 4})},
    {CHOICE, {"Fast-forward button", "早送りの操作"}, {"Hold it down, or press once to start and once to stop.", "押している間だけ、または押すたびに切り替えます。"},
     &options.fast_toggle, CHOICES({{"HOLD", "押す間"}, 0}, {{"PRESS ONCE", "切り替え"}, 1})},
};
static const Row picture_rows[] = {
    {CHOICE, {"Fullscreen", "全画面表示"}, {"F11 also switches.", "Ｆ１１キーでも切り替えられます。"}, &options.fullscreen, OFF_ON},
    {CHOICE, {"Widescreen", "ワイド画面"}, {"Fills a wide window. Movies stay 4:3.", "横長の画面いっぱいに表示します。ムービーは４：３のままです。"}, &options.widescreen, OFF_ON},
    {CHOICE, {"HUD in widescreen", "ワイド時の計器"}, {"Where the A.T. bars, the clock and the small map go.", "ゲージや時計、小さな地図の位置を設定できます。"},
     &options.hud_middle, CHOICES({{"SCREEN EDGES", "画面の端"}, 0}, {{"4:3 AREA", "４：３の中"}, 1})},
    {CHOICE, {"Story backgrounds", "イベントの背景"}, {"Show whole: nothing is cut off, but the sides are black.", "全体を表示すると、左右が黒くなります。"},
     &options.whole_stills, CHOICES({{"FILL SCREEN", "画面いっぱい"}, 0}, {{"SHOW WHOLE", "全体"}, 1})},
    {CHOICE, {"Scaling", "拡大の方法"}, {"Sharp keeps the edges of the pixels.", "くっきりにすると、ドットの形が残ります。"},
     &options.sharp, CHOICES({{"SMOOTH", "なめらか"}, 0}, {{"SHARP", "くっきり"}, 1})},
};
static const Row graphics_rows[] = {
    {CHOICE, {"Resolution", "解像度"}, {"Of the 3D picture, in the PS2's own or a multiple of it.", "３Ｄ画面の細かさを設定できます。"},
     &options.resolution, CHOICES({{"MATCH SCREEN", "画面に合わせる"}, 0}, {{"ORIGINAL", "オリジナル"}, 1}, {{"2x", "２倍"}, 2}, {{"3x", "３倍"}, 3}, {{"4x", "４倍"}, 4})},
    {CHOICE, {"HD textures", "ＨＤテクスチャ"}, {"The redrawn pictures, or the disc's own. F10 also switches.", "描き直した画像か、元の画像を使います。Ｆ１０キーでも切り替えられます。"},
     &options.hd, OFF_ON, .only = &settings_pack},
    {CHOICE, {"Lighting", "ライティング"}, {"Advanced adds bounced light in rooms. F9 also switches.", "高度にすると、部屋の中に反射光が加わります。Ｆ９キーでも切り替えられます。"},
     &options.lighting, CHOICES({{"ORIGINAL", "オリジナル"}, LIGHTING_ORIGINAL}, {{"ENHANCED", "強化"}, LIGHTING_ENHANCED}, {{"ADVANCED", "高度"}, LIGHTING_ADVANCED})},
    {CHOICE, {"Frame interpolation", "フレーム補間"}, {"Smoother motion on screens above 60 Hz. F8 also switches.", "６０Ｈｚを超える画面で動きがなめらかになります。Ｆ８キーでも切り替えられます。"}, &options.motion, OFF_ON},
    {CHOICE, {"Vsync", "垂直同期"}, {"Even motion, without torn pictures.", "画面の乱れを防ぎます。"}, &options.vsync, OFF_ON},
    {CHOICE, {"Drawn by", "描画"}, {"The processor draws only the original size, in 4:3.", "ＣＰＵでは元の解像度と４：３だけになります。"},
     &options.card, CHOICES({{"PROCESSOR", "ＣＰＵ"}, 0}, {{"GRAPHICS CARD", "ＧＰＵ"}, 1})},
};
static const Row sound_rows[] = {
    {PERCENT, {"Volume", "音量"}, {"Everything you hear.", "全体の音量を設定できます。"}, &options.volume, .count = 100},
    {CHOICE, {"Voices", "ボイス"}, {"Whether the characters speak. Kept in your save.", "キャラボイスの有／無を設定できます。"}, &settings_game[GAME_VOICES], ON_OFF},
    {CHOICE, {"Sound output", "音声出力"}, {"Kept in your save.", "音声のステレオ／モノラルを設定できます。"},
     &settings_game[GAME_OUTPUT], CHOICES({{"STEREO", "ステレオ"}, 0}, {{"MONO", "モノラル"}, 1})},
};
static const Row control_rows[] = {
    {CHOICE, {"Confirm with", "決定ボタン"}, {"On a controller. The other one cancels.", "コントローラーの決定ボタンです。もう一方はキャンセルになります。"}, &options.cross_confirms, CHOICES({{"", ""}, 0}, {{"", ""}, 1})},
    {CHOICE, {"Buttons shown", "ボタンの表示"}, {"Automatic: those of what you used last.", "自動にすると、最後に使った機器のボタンを表示します。"},
     &options.prompts, CHOICES({{"AUTOMATIC", "自動"}, PROMPTS_AUTO}, {{"PLAYSTATION", "PlayStation"}, PROMPTS_PLAYSTATION}, {{"XBOX", "Xbox"}, PROMPTS_XBOX},
                               {{"STEAM", "Steam"}, PROMPTS_STEAM}, {{"SWITCH", "Switch"}, PROMPTS_SWITCH}, {{"KEYBOARD", "キーボード"}, PROMPTS_KEYS})},
    {PERCENT, {"Stick dead zone", "スティックの遊び"}, {"Raise it if you walk by yourself.", "勝手に歩いてしまうときに上げてください。"}, &options.dead_zone, .count = 40},
    {CHOICE, {"Vibration", "振動機能"}, {"Kept in your save.", "振動機能のＯＮ／ＯＦＦを設定できます。"}, &settings_game[GAME_VIBRATION], ON_OFF},
    {PERCENT, {"Vibration strength", "振動の強さ"}, {"While vibration is on.", "振動機能がＯＮのときの強さです。"}, &options.vibration, .count = 100},
};

typedef enum { GAME, PICTURE, GRAPHICS, SOUND, CONTROLS, BUTTONS, KEYS, TABS } Tab;
#define ROWS(r) r, SDL_arraysize(r)
static const struct { Text name; const Row *rows; int count; } tabs[TABS] = {
    [GAME] = {{"GAME", "ゲーム"}, ROWS(game_rows)}, [PICTURE] = {{"SCREEN", "画面"}, ROWS(picture_rows)}, [GRAPHICS] = {{"GRAPHICS", "映像"}, ROWS(graphics_rows)},
    [SOUND] = {{"SOUND", "音声"}, ROWS(sound_rows)}, [CONTROLS] = {{"CONTROLS", "操作"}, ROWS(control_rows)},
    [BUTTONS] = {{"BUTTONS", "ボタン"}, NULL, PAD_PRESSES + 1}, [KEYS] = {{"KEYS", "キー"}, NULL, KEY_ACTIONS + 1},
};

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

static Row row_at(Tab tab, int i)
{
    if (tabs[tab].rows)
        return tabs[tab].rows[i];
    if (i == tabs[tab].count - 1)
        return (Row){.kind = RESET, .label = {"Reset all", "すべて元に戻す"}, .hint = tab == KEYS ? (Text){"The keys from the start.", "初めのキーに戻します。"} : (Text){"The buttons from the start.", "初めのボタンに戻します。"}};
    return tab == KEYS ? (Row){.kind = BIND_KEY, .label = action_labels[i], .hint = action_hints[i]} :
        (Row){.kind = BIND_PAD, .label = press_labels[i], .hint = {"Taken buttons change places.", "使用中のボタンとは入れ替わります。"}};
}

static bool there(Tab tab, int i) { return !row_at(tab, i).only || *row_at(tab, i).only; }

enum { WIDTH = 600, TABS_TOP = 54, TAB = 25, TOP = 96, STEP = 27, SHOWN = 10, HINT = 382, ON_TABS = -1 };
static bool showing;
static Tab tab;
static int chosen, top;                 /* the row, or ON_TABS. top: the first one shown */
static bool catching;                   /* the next key or button is bound */
static bool sliding;                    /* the mouse holds a percentage */
static float view = 640, shift;         /* shift: the rows slide in from the side after another tab */
static Uint64 opened_at, drawn_at;

void settings_open(void)
{
    showing = true, tab = GAME, chosen = top = 0, catching = sliding = false, shift = 0;
    opened_at = drawn_at = ui_ticks();
    command_start();
}

void settings_close(void) { showing = false; }
bool settings_are_open(void) { return showing; }

static float left_edge(void) { return (view - WIDTH) / 2; }

/* Only rows that are there, one below the other */
static int shown_rows(int *list)
{
    int n = 0;
    for (int i = 0; i < tabs[tab].count; i++)
        if (there(tab, i))
            list[n++] = i;
    return n;
}

static int line_of(int row)
{
    int list[32], n = shown_rows(list);
    for (int i = 0; i < n; i++)
        if (list[i] == row)
            return i;
    return -1;
}

static SDL_FRect row_place(int line) { return (SDL_FRect){left_edge() + 6, TOP + (line - top) * STEP, WIDTH - 12, STEP - 2}; }

static SDL_FRect tab_place(int i)
{
    const float gap = 5, width = (WIDTH - gap * (TABS - 1)) / TABS;
    return (SDL_FRect){left_edge() + i * (width + gap), TABS_TOP, width, TAB};
}

static bool inside(SDL_FRect r, float x, float y) { return SDL_PointInRectFloat(&(SDL_FPoint){x, y}, &r); }

static void scroll(int to)
{
    int list[32], n = shown_rows(list);
    top = SDL_clamp(to, 0, SDL_max(n - SHOWN, 0));
}

static void go_to(int to)
{
    const int by = to > (int)tab ? 1 : -1;
    tab = (to + TABS) % TABS, top = 0, shift = by, sliding = false;
    if (chosen != ON_TABS)
        chosen = 0;
    menu_sound(SOUND_MOVE);
}

static void move(int by)
{
    int list[32], n = shown_rows(list), at = chosen == ON_TABS ? -1 : line_of(chosen);
    at += by;
    if (at < -1)
        at = n - 1;
    chosen = at < 0 || at >= n ? ON_TABS : list[at];
    scroll(chosen == ON_TABS ? 0 : at - SHOWN / 2);
    menu_sound(SOUND_MOVE);
}

static void set(int *value, int to)
{
    if (*value == to)
        return;
    *value = to;
    if (value >= settings_game && value < settings_game + GAME_SETTINGS)
        settings_changed = true;
    menu_sound(SOUND_MOVE);
}

static int index_of(const Row *r)
{
    for (int i = 0; i < r->count; i++)
        if (r->choices[i].value == *r->value)
            return i;
    return 0;
}

static void change(int by)
{
    if (chosen == ON_TABS) {
        go_to((int)tab + by);
        return;
    }
    Row r = row_at(tab, chosen);
    if (r.kind == CHOICE)
        set(r.value, r.choices[(index_of(&r) + by + r.count) % r.count].value);
    if (r.kind == PERCENT)
        set(r.value, SDL_clamp(*r.value + by * 5, 0, r.count));
}

static void choose(void)
{
    if (chosen == ON_TABS) {
        move(1);
        return;
    }
    switch (row_at(tab, chosen).kind) {
    case CHOICE: change(1); break;
    case BIND_PAD: case BIND_KEY: catching = true, menu_sound(SOUND_YES); break;
    case RESET:
        if (tab == KEYS)
            memcpy(options.key, options_default.key, sizeof(options.key));
        else
            memcpy(options.pad, options_default.pad, sizeof(options.pad));
        menu_sound(SOUND_YES);
        break;
    default: break;
    }
}

static const char *choice_name(const Row *r, int i)
{
    if (r->value == &options.cross_confirms)            /* what it is called on this controller */
        return prompts_name(i ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST);
    return SAY(r->choices[i].name);
}

/* Values: all choices beside each other if there is room, or the one between two arrows. A percentage is a bar. */
enum { SIZE = 13, VALUES = 330, SPACE = 9, ARROW = 16 };
static bool side_by_side(const Row *r)
{
    float width = 0;
    for (int i = 0; i < r->count; i++)
        width += ui_width(UI_MONO, SIZE, choice_name(r, i)) + 2 * SPACE;
    return width <= VALUES;
}

static SDL_FRect choice_place(const Row *r, int i, SDL_FRect row)
{
    float x = row.x + row.w;
    for (int k = r->count - 1; k >= i; k--)
        x -= ui_width(UI_MONO, SIZE, choice_name(r, k)) + 2 * SPACE;
    return (SDL_FRect){x, row.y, ui_width(UI_MONO, SIZE, choice_name(r, i)) + 2 * SPACE, row.h};
}

static SDL_FRect bar_place(SDL_FRect row) { return (SDL_FRect){row.x + row.w - 232, row.y + 8, 170, row.h - 16}; }

static void slide(float x)
{
    Row r = row_at(tab, chosen);
    SDL_FRect bar = bar_place(row_place(line_of(chosen)));
    set(r.value, SDL_clamp((int)lroundf((x - bar.x) / bar.w * r.count / 5) * 5, 0, r.count));
}

static int pointed_line(float x, float y)
{
    int list[32], n = shown_rows(list), line = top + (int)floorf((y - TOP) / STEP);
    return x >= left_edge() && x < left_edge() + WIDTH && y >= TOP && line < SDL_min(n, top + SHOWN) ? line : -1;
}

static int pointed_tab(float x, float y)
{
    for (int i = 0; i < TABS; i++)
        if (inside(tab_place(i), x, y))
            return i;
    return -1;
}

static bool over(void)                  /* something the mouse can click */
{
    float x, y;
    return command_mouse(&x, &y) && (pointed_line(x, y) >= 0 || pointed_tab(x, y) >= 0);
}

static void point(void)
{
    float x, y;
    int list[32];
    if (!command_mouse(&x, &y))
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
    if (pointed_tab(x, y) >= 0) {
        if (pointed_tab(x, y) != (int)tab)
            go_to(pointed_tab(x, y));
        return;
    }
    if (pointed_line(x, y) < 0)
        return;
    point();
    Row r = row_at(tab, chosen);
    SDL_FRect row = row_place(line_of(chosen));
    if (r.kind == PERCENT) {
        SDL_FRect bar = bar_place(row);
        sliding = x >= bar.x - 8 && x <= bar.x + bar.w + 8;
        if (sliding)
            slide(x);
    } else if (r.kind == CHOICE && side_by_side(&r)) {
        for (int i = 0; i < r.count; i++)
            if (inside(choice_place(&r, i, row), x, y)) {
                set(r.value, r.choices[i].value);
                return;
            }
        change(1);
    } else if (r.kind == CHOICE) {          /* left of the middle of the value goes back */
        change(x > row.x + row.w - VALUES && x < row.x + row.w - VALUES / 2 ? -1 : 1);
    } else {
        choose();
    }
}

static void leave(void)
{
    menu_sound(SOUND_NO);
    showing = false;
}

static void act(Command c)
{
    float x, y;
    switch (c) {
    case COMMAND_UP: move(-1); break;
    case COMMAND_DOWN: move(1); break;
    case COMMAND_LEFT: change(-1); break;
    case COMMAND_RIGHT: change(1); break;
    case COMMAND_BEFORE: go_to((int)tab - 1); break;
    case COMMAND_AFTER: go_to((int)tab + 1); break;
    case COMMAND_YES: choose(); break;
    case COMMAND_NO: case COMMAND_HIDE: leave(); break;
    case COMMAND_CLICK: click(); break;
    case COMMAND_MOVED:
        sliding &= command_dragging();
        if (sliding && command_mouse(&x, &y))
            slide(x);
        else
            point();
        break;
    case COMMAND_WHEEL_UP: case COMMAND_WHEEL_DOWN: {
        int list[32];
        const int by = c == COMMAND_WHEEL_UP ? 1 : -1;
        if (shown_rows(list) > SHOWN)
            scroll(top - by), point();
        else if (over() && chosen != ON_TABS && row_at(tab, chosen).kind == PERCENT)
            change(by);
        break;
    }
    default: break;
    }
}

static void bind(int input)
{
    if (tab == KEYS)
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
    else if (e->type == SDL_EVENT_KEY_DOWN && tab == KEYS && !e->key.repeat && !(key >= SDL_SCANCODE_F8 && key <= SDL_SCANCODE_F11))
        bind(key);
    else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && tab == BUTTONS)
        bind(e->gbutton.button);
    else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && tab == BUTTONS && e->gaxis.value >= 16384 &&
             (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || e->gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER))
        bind(PAD_TRIGGER + e->gaxis.axis);
}

void settings_event(const SDL_Event *e)
{
    if (!showing)
        return;
    if (catching)
        caught(e);
    else
        act(command_of(e));
}

static void arrow(float x, float y, float way, SDL_FColor c)
{
    ui_fill((SDL_FPoint[]){{x + way * 4, y}, {x - way * 3, y - 5}, {x - way * 3, y + 5}}, 3, c);
}

static void draw_value(const Row *r, int i, SDL_FRect row, bool on)
{
    static const SDL_FColor dim = {0.42f, 0.42f, 0.42f, 1}, white = {1, 1, 1, 1};
    const float line = row.y + 17, right = row.x + row.w;
    char text[80];
    if (r->kind == PERCENT) {
        const SDL_FRect bar = bar_place(row);
        const float part = (float)*r->value / r->count;
        ui_fill((SDL_FPoint[]){{bar.x, bar.y}, {bar.x + bar.w, bar.y}, {bar.x + bar.w, bar.y + bar.h}, {bar.x, bar.y + bar.h}}, 4, (SDL_FColor){0.2f, 0.17f, 0.05f, 1});
        if (part > 0)
            ui_plate((SDL_FRect){bar.x, bar.y, SDL_max(bar.w * part, 8), bar.h}, 1);
        ui_stroke((SDL_FPoint[]){{bar.x, bar.y}, {bar.x + bar.w, bar.y}, {bar.x + bar.w, bar.y + bar.h}, {bar.x, bar.y + bar.h}}, 4, true, 1, ui_faded(ui_yellow, on ? 1 : 0.6f));
        snprintf(text, sizeof(text), "%d%%", *r->value);
        ui_text(UI_MONO, SIZE, right - SPACE, line, 1, on ? white : ui_cream, text);
    } else if (r->kind == CHOICE && side_by_side(r)) {
        for (int k = 0; k < r->count; k++) {
            const SDL_FRect p = choice_place(r, k, row);
            const bool now = r->choices[k].value == *r->value;
            if (now)
                ui_stroke((SDL_FPoint[]){{p.x + SPACE, p.y + p.h - 4}, {p.x + p.w - SPACE, p.y + p.h - 4}}, 2, false, 2, ui_yellow);
            ui_text(UI_MONO, SIZE, p.x + p.w / 2, line, 0.5f, now ? on ? white : ui_cream : dim, choice_name(r, k));
        }
    } else if (r->kind == CHOICE) {
        const float from = right - VALUES + ARROW, to = right - ARROW;
        ui_text(UI_MONO, SIZE, (from + to) / 2, line, 0.5f, on ? white : ui_cream, choice_name(r, index_of(r)));
        arrow(from, row.y + row.h / 2, -1, on ? ui_yellow : dim), arrow(to, row.y + row.h / 2, 1, on ? ui_yellow : dim);
    } else if (r->kind != RESET) {
        const Text wait = {"PRESS NOW...", "押してください"};
        snprintf(text, sizeof(text), "%s", on && catching ? SAY(wait) : r->kind == BIND_KEY ? SDL_GetScancodeName(options.key[i]) : prompts_name(options.pad[i]));
        ui_text(UI_MONO, SIZE, right - SPACE, line, 1, on && catching ? ui_yellow : on ? white : ui_cream, *text ? text : "-");
    }
}

/* What the buttons do, in the lower bar */
static void draw_help(void)
{
    float x, y;
    char text[160];
    const int yes = options.cross_confirms ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST;
    const int no = options.cross_confirms ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH;
    if (command_mouse(&x, &y))
        snprintf(text, sizeof(text), "%s", settings_japanese ? "左クリック：変更　右クリック：閉じる" : "Left click: change    Right click: close");
    else if (prompts_style() == PROMPTS_KEYS)
        snprintf(text, sizeof(text), settings_japanese ? "Ｔａｂ：次の項目　矢印：変更　%s：決定　Ｅｓｃ：閉じる" : "Tab: next page    Arrows: change    %s: choose    Esc: close", SDL_GetScancodeName(options.key[DO_CONFIRM]));
    else
        snprintf(text, sizeof(text), settings_japanese ? "%s %s：次の項目　%s：決定　%s：閉じる" : "%s %s: other pages    %s: choose    %s: close",
                 prompts_name(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER), prompts_name(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER), prompts_name(yes), prompts_name(no));
    ui_text(UI_MONO, 11, view - 22, 469, 1, ui_ink, text);
}

void settings_draw(float wide)
{
    const Uint64 now = ui_ticks();
    const float seconds = now % 3600000 / 1000.0f, step = SDL_min(now - drawn_at, 50) / 1000.0f;
    const float in = ui_ease((now - opened_at) / 250.0f);
    int list[32];
    drawn_at = now, view = wide;
    if (showing && !catching)
        act(command_repeat());
    shift *= SDL_max(1 - step * 14, 0);
    const int n = shown_rows(list);
    const bool lit = command_lit(over()) || catching || sliding;
    const float left = left_edge();
    const Text title = {"SETTINGS", "設定"};
    ui_backdrop(view, seconds, 1);
    ui_gold(false, view, view * 0.62f, 1 - in), ui_gold(true, view, view * 0.72f, 1 - in);
    ui_text(settings_japanese ? UI_SERIF : UI_ITALIC, 27, view - 24, 46, 1, ui_faded(ui_cream, in), SAY(title));
    for (int i = 0; i < TABS; i++) {
        const SDL_FRect r = tab_place(i);
        const bool now_open = i == (int)tab;
        ui_plate(r, now_open ? 1 : 0.4f);
        float x, y;
        const bool with_mouse = command_mouse(&x, &y), under = with_mouse && pointed_tab(x, y) == i;
        if (with_mouse ? under : now_open && lit && chosen == ON_TABS)
            ui_frame(r, seconds);
        ui_text(UI_SERIF, 12.5f, r.x + r.w / 2, r.y + 17, 0.5f, ui_faded(ui_cream, now_open || under ? 1 : 0.65f), SAY(tabs[i].name));
    }
    ui_window((SDL_FRect){left, TOP - 6, WIDTH, SHOWN * STEP + 10}, 1);
    for (int line = top; line < n && line < top + SHOWN; line++) {
        const Row r = row_at(tab, list[line]);
        const bool on = lit && chosen == list[line];
        SDL_FRect row = row_place(line);
        if (on)
            ui_red(row, 1);
        const float slid = shift * 26;
        ui_text(UI_MONO, 14, row.x + 10 + slid, row.y + 17.5f, 0, ui_faded(on ? (SDL_FColor){1, 1, 1, 1} : ui_grey, 1 - fabsf(shift)), SAY(r.label));
        row.x += slid;
        draw_value(&r, list[line], row, on);
    }
    if (n > SHOWN) {                        /* where in the list this is */
        const float all = SHOWN * STEP - 2, high = all * SHOWN / n, y = TOP + (all - high) * top / (n - SHOWN), x = left + WIDTH - 2.5f;
        ui_stroke((SDL_FPoint[]){{x + 6, y}, {x + 6, y + high}}, 2, false, 3, ui_yellow);
    }
    const Text key = {"Press a key. Escape cancels.", "キーを押してください。Ｅｓｃで取り消します。"};
    const Text button = {"Press a button. Escape on the keyboard cancels.", "ボタンを押してください。キーボードのＥｓｃで取り消します。"};
    ui_window((SDL_FRect){left, HINT, WIDTH, 40}, 1);
    if (catching || (lit && chosen != ON_TABS)) {
        const char *hint = catching ? tab == KEYS ? SAY(key) : SAY(button) : SAY(row_at(tab, chosen).hint);
        const float size = SDL_min(12.5f, 12.5f * (WIDTH - 28) / SDL_max(ui_width(UI_MONO, 12.5f, hint), 1));
        ui_text(UI_MONO, size, left + 14, HINT + 24.5f, 0, ui_grey, hint);
    }
    draw_help();
}
