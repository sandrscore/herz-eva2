#include "achievements.h"
#include "cheats.h"
#include "desktop_notice.h"
#include "options.h"
#include "overlay.h"
#include "ui.h"
#include <string.h>

#define BIT(n) (1ull << (n))
#define ANGELS (BIT(6) | BIT(7) | BIT(8) | BIT(9) | BIT(10) | BIT(11) | BIT(12) | BIT(13) | BIT(23) | BIT(24) | BIT(25) | BIT(26) | BIT(27) | BIT(28) | BIT(29))
enum { CUSTOM_PLUGSUIT = 61 };              /* nobody has it to give, or sells it */

typedef struct {
    const char *key;                        /* in the file */
    Text name, goal;
    Notice what;
    int first;                              /* the number bit 0 stands for */
    Uint64 which;                           /* the ones that count. 0: not a set, but a number that has to reach `need` */
    int need;                               /* how many. 0: all of them */
    Text hint;                              /* it is hidden until it is earned, and this is all there is to read */
    int known;                              /* or until the player knows this */
    /* What the card shows, on the player's own disc. x, y, high: the part of the picture. It is square on the screen, and so
     * 6/7 as wide as it is high in the disc's pixels. */
    struct { const char *file, *member; short x, y, high; } art;
} Entry;

/* In the order of the page */
static const Entry entries[] = {
    /* The battles */
    {"first-angel", {"Get in the Robot", "逃げちゃダメだ"}, {"Defeat your first Angel as a pilot.", "パイロットとして、初めて使徒を倒す。"}, NOTICE_DEED, .which = BIT(DEED_PILOT),
     .art = {"EVENT/S001.HAR", "s001_01a.zpt", 70, 10, 236}},
    {"ramiel", {"The Long Shot", "一撃必中"}, {"Defeat Ramiel.", "ラミエルを倒す。"}, NOTICE_ENEMY, .which = BIT(8),
     .art = {"IM/IM036105.ZPT", NULL, 150, 10, 236}},
    {"israfel", {"Perfectly in Step", "瞬間、心、重ねて"}, {"Defeat Israfel.", "イスラフェルを倒す。"}, NOTICE_ENEMY, .which = BIT(9),
     .art = {"IM/IM036107.ZPT", NULL, 70, 10, 236}},
    {"jet-alone", {"A Runaway Success", "暴走を止めろ"}, {"Catch Jet Alone as Shinji.", "シンジでＪＡを止める。"}, NOTICE_DEED, .which = BIT(DEED_JET_ALONE),
     .art = {"EVENT/F013.HAR", "f013_04a.zpt", 150, 10, 236}},
    {"new-weapons", {"Special Delivery", "お届け物です"}, {"Receive the Mastema and the Dual Saw.", "マステマとデュアルソーを受け取る。"}, NOTICE_SCENE, .first = 67, .which = BIT(90 - 67),
     .art = {"EVENT/F090.HAR", "f090_01a.zpt", 290, 10, 236}},
    {"feast", {"Angel Food", "いただきます"}, {"See Unit-01 devour an Angel.", "初号機が使徒を捕食するのを見る。"}, NOTICE_DEED, .which = BIT(DEED_FEAST), .hint = {"Going berserk once may not be enough.", "暴走は、一度では終わらないかもしれない。"},
     .art = {"EVENT/BS004.HAR", "b004_04a.zpt", 180, 10, 236}},
    {"new-evas", {"Tailor-Made", "特別仕様"}, {"Have the Evas rebuilt into their new forms.", "エヴァを新しい姿に改修してもらう。"}, NOTICE_SCENE, .first = 67, .which = BIT(89 - 67), .hint = {"Once Unit-01 needs no cable, keep everyone and every Eva in one piece.", "初号機にケーブルが要らなくなったら、人もエヴァも、欠けることのないように。"},
     .art = {"EVENT/F089.HAR", "f089_01a.zpt", 155, 10, 236}},
    {"tabris", {"The Last Visitor", "最後の来訪者"}, {"Defeat Tabris.", "タブリスを倒す。"}, NOTICE_ENEMY, .which = BIT(29), .hint = {"Not every Angel looks like one.", "使徒には見えない使徒もいる。"},
     .art = {"EVENT/BS019.HAR", "b019_01a.zpt", 150, 10, 236}},
    {"mass-production", {"White Wings", "白い翼"}, {"Defeat the Mass Production Evas.", "エヴァ量産機を倒す。"}, NOTICE_ENEMY, .which = BIT(15), .hint = {"When the last Angel is gone, one battle is left.", "最後の使徒が消えても、戦いはもう一つ残っている。"},
     .art = {"EVENT/BS018.HAR", "b018_01a.zpt", 150, 10, 236}},
    /* The people */
    {"cello", {"An Audience of One", "たった一人の観客"}, {"Hear Shinji play the cello.", "シンジのチェロを聴く。"}, NOTICE_SCENE, .which = BIT(36),
     .art = {"EVENT/F036.HAR", "f036_01a.zpt", 170, 10, 236}},
    {"pen-pen", {"Puppy Love", "恋するペンギン"}, {"See Pen Pen fall in love.", "ペンペンの恋を見届ける。"}, NOTICE_SCENE, .which = BIT(2),
     .art = {"EVENT/F002.HAR", "f002_06a.zpt", 120, 20, 330}},
    {"hot-spring", {"Strictly Business", "命の洗濯"}, {"Go to the hot spring.", "温泉に行く。"}, NOTICE_SCENE, .which = BIT(4),
     .art = {"IM/IM059504.ZPT", NULL, 155, 10, 236}},
    {"kaworu", {"Song Is Good", "歌はいいねえ"}, {"Meet Kaworu.", "カヲルに出会う。"}, NOTICE_SCENE, .which = BIT(41), .hint = {"When spirits are low, listen for a song.", "心が沈んでいるときは、歌に耳を澄ませて。"},
     .art = {"IM/IM033115.ZPT", NULL, 110, 6, 340}},
    {"watermelons", {"Fresh from the GeoFront", "ジオフロント産"}, {"Find Kaji's watermelon patch.", "加持のスイカ畑を見つける。"}, NOTICE_SCENE, .which = BIT(54), .hint = {"Somebody you have yet to meet has a secret hobby.", "まだ出会っていない誰かに、秘密の趣味がある。"},
     .known = KNOWN_KAJI,
     .art = {"EVENT/F054.HAR", "f054_01a.zpt", 140, 10, 236}},
    {"grave", {"Three Years Later", "三年ぶり"}, {"Visit Yui's grave with Gendo.", "ゲンドウとユイの墓参りをする。"}, NOTICE_SCENE, .which = BIT(40), .hint = {"Spend time with your father, and he may take you to see somebody.", "父と過ごしていれば、誰かに会いに連れていってくれるかもしれない。"},
     .art = {"EVENT/F040.HAR", "f040_01a.zpt", 200, 60, 300}},
    {"unit-04", {"Look What I Found", "空からの拾いもの"}, {"Watch Kaworu call Unit-04 out of the sky.", "カヲルが四号機を空から呼ぶのを見る。"}, NOTICE_SCENE, .which = BIT(9), .hint = {"Somebody you have yet to meet knows a trick.", "まだ出会っていない誰かが、面白いものを見せてくれる。"},
     .known = KNOWN_KAWORU,
     .art = {"EVENT/F000.HAR", "f009_06a.zpt", 150, 10, 236}},
    {"cross", {"Don't Look Up", "見上げてはいけない"}, {"Find the giant on the cross.", "十字架の巨人を見つける。"}, NOTICE_SCENE, .first = 67, .which = BIT(74 - 67), .hint = {"Something is kept in the deepest place below headquarters.", "本部の地下、一番深いところに何かがある。"},
     .art = {"EVENT/F074.HAR", "f074_01a.zpt", 125, 10, 236}},
    /* Mischief */
    {"kiss", {"Just Killing Time", "ひまつぶし"}, {"Share a kiss with someone.", "誰かとキスをする。"}, NOTICE_DEED, .which = BIT(DEED_KISS),
     .art = {"EVENT/F094.HAR", "f094_01a.zpt", 150, 10, 236}},
    {"ran-away", {"Gone by Morning", "朝にはいない"}, {"Run away from home.", "家出する。"}, NOTICE_DEED, .which = BIT(DEED_RAN_AWAY),
     .art = {"IM/IM059801.ZPT", NULL, 170, 10, 236}},
    {"hacked", {"Guest Account", "ゲストアカウント"}, {"Hack into a MAGI terminal and find something.", "マギ端末をハッキングして、情報を手に入れる。"}, NOTICE_DEED, .which = BIT(DEED_HACKED),
     .art = {"EVENT/F077.HAR", "f077_01a.zpt", 130, 10, 236}},
    {"forged-trip", {"Entirely Official Business", "あくまで公務です"}, {"Go on a trip with papers you forged yourself.", "自分で偽造した計画書で出張する。"}, NOTICE_DEED, .which = BIT(DEED_FORGED_TRIP),
     .art = {"EVENT/BS004.HAR", "b004_09a.zpt", 130, 10, 236}},
    {"rescued", {"Not Today", "今日じゃない"}, {"Save someone from an assassin.", "誰かを暗殺者から救う。"}, NOTICE_DEED, .which = BIT(DEED_RESCUED),
     .art = {"EVENT/F024.HAR", "f024_02a.zpt", 259, 10, 236}},
    /* Challenges */
    {"unhurt", {"Not a Scratch", "無傷の勝利"}, {"Win a battle as a pilot without any damage to your Eva.", "パイロットとして、自分のエヴァを傷つけずに勝つ。"}, NOTICE_DEED, .which = BIT(DEED_UNHURT),
     .art = {"IM/IM050403.ZPT", NULL, 130, 10, 236}},
    {"low-at", {"Running on Empty", "心は空っぽ"}, {"Win a battle as a pilot with an A.T. below 20.", "ＡＴが２０未満のパイロットとして戦闘に勝つ。"}, NOTICE_DEED, .which = BIT(DEED_LOW_AT),
     .art = {"EVENT/BS004.HAR", "b004_10a.zpt", 40, 10, 236}},
    {"rich", {"Hazard Pay", "危険手当"}, {"Hold 999,999 yen.", "９９９９９９円を持つ。"}, NOTICE_DEED, .which = BIT(DEED_RICH),
     .art = {"EVENT/F052.HAR", "f052_02a.zpt", 170, 30, 200}},
    {"hopeless", {"A Hopeless Situation", "絶望的な状況"}, {"Finish Shibamuratic Balance, the hardest scenario.", "最も難しいシナリオ「シバムラティックバランス」をクリアする。"},
     NOTICE_SCENARIO, .which = BIT(SHIBAMURATIC), .hint = {"Keep finishing stories, and the hardest one of all will open.", "物語を終えていけば、最も難しい物語が現れる。"}, .known = KNOWN_HARDEST,
     .art = {"EVENT/BS006.HAR", "b006_03a.zpt", 150, 10, 236}},
    {"everyone", {"Everyone Goes Home", "みんなで帰ろう"}, {"Win the final battle without having lost anyone the story does not take.", "物語で避けられない死を除き、誰も失わずに最後の戦いに勝つ。"},
     NOTICE_DEED, .which = BIT(DEED_EVERYONE), .hint = {"When the final battle is won, nobody should be missing.", "最後の戦いに勝ったとき、誰も欠けていないように。"},
     .art = {"EVENT/F001.HAR", "f001_02a.zpt", 130, 60, 300}},
    /* The endings */
    {"ending-fishing", {"Gone Fishing", "親子で釣りを"}, {"Bring Shinji and Gendo back together.", "シンジとゲンドウを和解させる。"}, NOTICE_ENDING, .which = BIT(3), .hint = {"A father and a son could spend a day off together.", "父と子が、一緒に休日を過ごせたなら。"},
     .art = {"EVENT/E003.HAR", "e003_02a.zpt", 110, 10, 236}},
    {"ending-quit", {"I Mean It This Time", "今度こそ本気です"}, {"Quit as a pilot for good.", "パイロットを本当に辞める。"}, NOTICE_DEED, .which = BIT(DEED_QUIT), .hint = {"Nobody can make you pilot forever.", "いつまでもパイロットでいる必要はない。"},
     .art = {"EVENT/E001.HAR", "f058_01a.zpt", 155, 10, 236}},
    {"ending-lilith", {"Third Impact", "サードインパクト"}, {"Let an Angel reach Lilith.", "使徒をリリスのもとへ行かせてしまう。"}, NOTICE_ENDING, .which = BIT(1), .hint = {"What if an Angel gets where it wants to go?", "使徒が目指す場所にたどり着いたら、どうなる？"},
     .art = {"EVENT/E002.HAR", "e002_04a.zpt", 155, 10, 236}},
    {"ending-defeat", {"A Red Sea", "赤い海"}, {"See the ending of the film, after a defeat.", "敗北して、劇場版の結末を見る。"}, NOTICE_ENDING, .which = BIT(2), .hint = {"Not every final battle is won.", "最後の戦いに、必ず勝てるとは限らない。"},
     .art = {"EVENT/E002.HAR", "e002_18a.zpt", 190, 110, 250}},
    {"ending-victory", {"Welcome Back", "お還りなさい"}, {"See the ending of the film, after a victory.", "勝利して、劇場版の結末を見る。"}, NOTICE_ENDING, .which = BIT(4), .hint = {"Winning the final battle may not be the end of it.", "最後の戦いに勝っても、それで終わりとは限らない。"},
     .art = {"EVENT/E004.HAR", "e002_06b.zpt", 140, 40, 200}},
    {"ending-tv", {"Congratulations!", "おめでとう！"}, {"See the ending of the TV series.", "テレビ版の結末を見る。"}, NOTICE_ENDING, .which = BIT(5), .hint = {"Once every Angel is gone, look into your own heart with your spirits high.", "使徒がすべて消えたあと、晴れやかな気持ちで自分の心と向き合う。"},
     .art = {"FACE/F01_04_1.HAR", ".", 85, 10, 215}},
    /* For completionists, the longest at the end */
    {"all-trips", {"Frequent Flyer", "出張の達人"}, {"Go on all five trips.", "五つの出張をすべて経験する。"}, NOTICE_SCENE, .first = 67, .which = 0x1F,
     .art = {"EVENT/F070.HAR", "f070_01a.zpt", 110, 10, 236}},
    {"all-secrets", {"Need to Know", "知る必要のあること"}, {"Learn all 24 secrets completely in one game.", "一つのデータで、２４の機密をすべて完全に知る。"}, NOTICE_SECRETS, .need = CHEAT_SECRETS,
     .art = {"EVENT/E002.HAR", "f020_01a.zpt", 227, 160, 90}},
    {"all-items", {"Lost and Found", "落とし物係"}, {"Own every item in the game at least once.", "手に入るアイテムをすべて、一度は持つ。"}, NOTICE_ITEM, .which = (BIT(CHEAT_ITEMS + 1) - 2) & ~BIT(CUSTOM_PLUGSUIT),
     .art = {"EVENT/F009.HAR", "f051_01b.zpt", 195, 60, 150}},
    {"all-portraits", {"Fourteen Portraits", "十四の肖像"}, {"See the personal scene of each of the 14 main characters.", "主要人物１４人それぞれの、個人的な物語を見る。"}, NOTICE_SCENE, .first = 44, .which = 0x3FFF,
     .art = {"EVENT/S001.HAR", "s001_09a.zpt", 10, 10, 236}},
    {"all-enemies", {"Seventeen Names", "十七の名前"}, {"Defeat every enemy.", "すべての敵を倒す。"},
     NOTICE_ENEMY, .which = ANGELS | BIT(15) | BIT(30),
     .art = {"EVENT/A010.HAR", "a010_01a.zpt", 155, 10, 236}},
    {"all-scenarios", {"Ten Stories", "十の物語"}, {"Finish every main scenario.", "すべてのメインシナリオをクリアする。"},
     NOTICE_SCENARIO, .which = 0xFBE, .hint = {"See one story through to its end, and others begin.", "一つの物語を最後まで見届けると、別の物語が始まる。"}, .known = KNOWN_SCENARIOS,
     .art = {"BTL/EYECAT.HAR", "eye4.hpt", 130, 150, 200}},
    {"all-endings", {"Every Way It Ends", "すべての結末"}, {"See all six endings.", "六つの結末をすべて見る。"}, NOTICE_ENDING, .which = 0x3F,
     .hint = {"There is more than one way for this to end.", "終わり方は、一つではない。"}, .known = KNOWN_ENDING,
     .art = {"EVENT/E001.HAR", "e002_05d.zpt", 155, 10, 236}},
};
_Static_assert(SDL_arraysize(entries) == ACHIEVEMENTS, "achievements.h has their number");

/* What has happened of each: a set, or the highest number so far */
static struct { Uint64 seen; bool earned, shown; } state[ACHIEVEMENTS];     /* shown: no longer hidden, but not earned either */
static char *file;
static int waiting[ACHIEVEMENTS], waits;    /* to be shown */

static int bits(Uint64 set)
{
    int n = 0;
    for (; set; set &= set - 1)
        n++;
    return n;
}
static int done(int i) { return entries[i].which ? bits(state[i].seen) : (int)state[i].seen; }
static int need(int i) { return entries[i].need ? entries[i].need : bits(entries[i].which); }

int achievements_earned(void)
{
    int n = 0;
    for (int i = 0; i < ACHIEVEMENTS; i++)
        n += state[i].earned;
    return n;
}

static bool saw_ending(void)
{
    for (int i = 0; i < ACHIEVEMENTS; i++)
        if (state[i].earned && (entries[i].what == NOTICE_ENDING || (entries[i].what == NOTICE_DEED && entries[i].which == BIT(DEED_QUIT))))
            return true;
    return false;
}

static bool secret(int i)
{
    return entries[i].hint.en && !state[i].earned && !state[i].shown && !(entries[i].known == KNOWN_ENDING && saw_ending());
}

int achievement_at(int place)
{
    for (int last = 0; last < 2; last++)
        for (int i = 0; i < ACHIEVEMENTS; i++)
            if (secret(i) == last && !place--)
                return i;
    return 0;
}

Achievement achievement(int i)
{
    const Entry *e = &entries[i];
    if (secret(i))
        return (Achievement){.name = {"???", "？？？"}, .goal = e->hint};
    return (Achievement){e->name, e->goal, state[i].earned, SDL_min(done(i), need(i)), need(i) > 1 ? need(i) : 0};
}

static bool scene_counted(int number)
{
    for (int i = 0; i < ACHIEVEMENTS; i++)
        if (entries[i].what == NOTICE_SCENE && number >= entries[i].first && number < entries[i].first + 64 && state[i].seen & BIT(number - entries[i].first))
            return true;
    return false;
}

/* A line for each that has begun: its name in the file, what has happened in hexadecimal digits, and whether it is earned or shown */
void achievements_load(const char *path)
{
    char *text = path ? SDL_LoadFile(path, NULL) : NULL, *rest = text;
    SDL_free(file);
    file = path ? SDL_strdup(path) : NULL;
    SDL_zeroa(state), waits = 0;
    for (char *line; rest && (line = SDL_strtok_r(rest, "\r\n", &rest));) {
        char *value = strstr(line, " = ");
        if (!value)
            continue;
        *value = 0, value += 3;
        for (int i = 0; i < ACHIEVEMENTS; i++)
            if (!strcmp(line, entries[i].key)) {
                state[i].seen = SDL_strtoull(value, NULL, 16);
                if (entries[i].which)
                    state[i].seen &= entries[i].which;
                state[i].earned = strstr(value, " earned") || done(i) >= need(i);
                state[i].shown = strstr(value, " shown");
            }
    }
    for (int i = 0; i < ACHIEVEMENTS; i++)      /* in files from before there was " shown" */
        state[i].shown |= entries[i].known && entries[i].known != KNOWN_ENDING && (state[i].seen || scene_counted(entries[i].known));
    SDL_free(text);
}

/* First beside the old file, so that a full disk or a crash does not take it away */
static void save(void)
{
    char *next = NULL;
    SDL_IOStream *to = file && SDL_asprintf(&next, "%s.new", file) > 0 ? SDL_IOFromFile(next, "wb") : NULL;
    if (to) {
        bool whole = true;
        for (int i = 0; i < ACHIEVEMENTS; i++)
            if (state[i].seen || state[i].earned || state[i].shown)
                whole &= SDL_IOprintf(to, "%s = %" SDL_PRIx64 "%s%s\n", entries[i].key, state[i].seen, state[i].earned ? " earned" : "",
                                      state[i].shown ? " shown" : "") > 0;
        whole &= SDL_CloseIO(to);
        if (!whole || !SDL_RenamePath(next, file))
            SDL_Log("The achievements could not be saved: %s", SDL_GetError());
    }
    SDL_free(next);
}

CROSS void desktop_notice(int what, int which)
{
    bool changed = false;
    if (overlay_viewing || cheat_used())
        return;
    for (int i = 0; i < ACHIEVEMENTS; i++) {
        const Entry *e = &entries[i];
        Uint64 seen = state[i].seen;
        if ((what == NOTICE_SCENE || what == NOTICE_KNOWN) && e->known && e->known == which && !state[i].shown)
            state[i].shown = changed = true;
        if ((int)e->what != what || state[i].earned)
            continue;
        if (!e->which)
            seen = SDL_max(seen, (Uint64)which);
        else if (which >= e->first && which < e->first + 64)
            seen |= BIT(which - e->first) & e->which;
        if (seen == state[i].seen)
            continue;
        state[i].seen = seen, changed = true;
        if (done(i) >= need(i))
            state[i].earned = true, waiting[waits++] = i;
    }
    if (changed)
        save();
}

const char *achievements_note(void)
{
    const Text ours = {"They belong to HERZ, not to a save. A new game or a deleted file does not take them away.",
                       "実績はセーブデータではなくＨＥＲＺに記録され、データを消しても残ります。"};
    const Text off = {"Cheats were used in this playthrough. Its achievements are off.", "このデータではチートが使われているため、実績は無効です。"};
    return cheat_used() ? SAY(off) : SAY(ours);
}

SDL_Surface *(*achievement_picture)(const char *file, const char *member);
static struct { UiPicture picture; bool tried; } art[ACHIEVEMENTS];

/* Reads one in a picture of the screen at most, so that a page full of them does not stop the game */
static bool ready(int i)
{
    static Uint64 last;
    const Entry *e = &entries[i];
    if (art[i].tried || !achievement_picture)
        return true;
    if (last == ui_ticks())
        return false;
    last = ui_ticks(), art[i].tried = true;
    SDL_Surface *whole = achievement_picture(e->art.file, e->art.member);
    SDL_Surface *part = whole ? SDL_CreateSurface(e->art.high * 6 / 7, e->art.high, SDL_PIXELFORMAT_RGBA32) : NULL;
    if (part) {
        SDL_FillSurfaceRect(part, NULL, SDL_MapSurfaceRGBA(part, 0, 0, 0, 255));
        SDL_SetSurfaceBlendMode(whole, SDL_BLENDMODE_BLEND);
        SDL_BlitSurface(whole, &(SDL_Rect){e->art.x, e->art.y, part->w, part->h}, part, NULL);
    }
    SDL_DestroySurface(whole);
    art[i].picture.from = part;
    return true;
}

/* Dark before it is earned, and black as long as it is hidden. Without its picture: a hexagon, as in the backdrop */
static void thumbnail(int i, SDL_FRect r)
{
    static const SDL_FColor black = {0, 0, 0, 1}, high = {0.20f, 0.25f, 0.31f, 1}, low = {0.05f, 0.06f, 0.08f, 1}, line = {0.93f, 0.78f, 0.25f, 1};
    const SDL_FColor shade = ui_faded(black, state[i].earned ? 0 : 0.6f);
    if (secret(i) || !ready(i)) {
        ui_box(r, black, black, black, black);
        return;
    }
    if (art[i].picture.from) {
        ui_picture(&art[i].picture, r);
        ui_box(r, shade, shade, shade, shade);
        return;
    }
    ui_box(r, high, high, low, low);
    for (int k = 0; k < 2; k++) {
        const float size = r.h * (k ? 0.17f : 0.33f), half = size * 0.866f, x = r.x + r.w / 2, y = r.y + r.h / 2;
        const SDL_FPoint p[] = {{x - size, y}, {x - size / 2, y - half}, {x + size / 2, y - half}, {x + size, y}, {x + size / 2, y + half}, {x - size / 2, y + half}};
        if (k)
            ui_fill(p, 6, line);
        else
            ui_stroke(p, 6, true, 1.6f, ui_faded(line, 0.7f));
    }
    ui_box(r, shade, shade, shade, shade);
}

void achievement_card(int i, SDL_FRect r, bool news, float shine)
{
    const float all = r.h / CARD_HIGH, INSET = 4 * all, GAP = 11 * all, NAME = 17 * all, SMALL = 11 * all, BAR = 3 * all;
    static const SDL_FColor gold = {0.765f, 0.686f, 0.149f, 1}, brown = {0.608f, 0.373f, 0.129f, 1}, rim = {0.941f, 0.761f, 0.024f, 1}, black = {0, 0, 0, 1},
        white = {1, 1, 1, 1};
    const Text earned = {"ACHIEVEMENT", "実績達成"};
    const Achievement a = achievement(i);
    const float dark = a.earned ? 0 : 0.52f, side = r.h - 2 * INSET, x = r.x + INSET + side + GAP, room = r.x + r.w - GAP - x;
    const SDL_FColor from = ui_mixed(gold, black, dark), till = ui_mixed(brown, black, dark), edge = ui_mixed(rim, black, a.earned ? 0 : 0.4f);
    const SDL_FColor none = ui_faded(black, 0), shade = ui_faded(black, 0.2f), light = ui_faded(white, a.earned ? 0.3f : 0.1f);
    const char *name = SAY(a.name);
    const float size = SDL_min(NAME, NAME * room / ui_width(UI_SERIF, NAME, name));
    const bool counts = !a.earned && a.need;

    ui_box(r, from, till, from, till);
    ui_box((SDL_FRect){r.x, r.y + r.h / 2, r.w, r.h / 2}, none, none, shade, shade);
    ui_box((SDL_FRect){r.x + 1, r.y + 1.5f, r.w - 2, 1.5f}, light, light, light, light);
    if (shine > 0 && shine < 1) {               /* slanted, and only inside the card */
        enum { WIDE = 34, SLANT = 22 };
        const float at = r.x - WIDE - SLANT + (r.w + 2 * WIDE + SLANT) * shine;
        for (int k = 0; k < 2; k++) {
            const float lean[4] = {SLANT, SLANT, 0, 0}, across[4] = {0, WIDE, WIDE, 0};
            SDL_FPoint p[4];
            for (int c = 0; c < 4; c++)
                p[c] = (SDL_FPoint){SDL_clamp(at + k * WIDE / 4.0f + across[c] / (k + 1) + lean[c], r.x, r.x + r.w), c < 2 ? r.y : r.y + r.h};
            ui_fill(p, 4, ui_faded(white, 0.16f));
        }
    }
    ui_stroke((SDL_FPoint[]){{r.x, r.y}, {r.x + r.w, r.y}, {r.x + r.w, r.y + r.h}, {r.x, r.y + r.h}}, 4, true, 1.8f, edge);

    const SDL_FRect picture = {r.x + INSET, r.y + INSET, side, side};
    thumbnail(i, picture);
    ui_stroke((SDL_FPoint[]){{picture.x, picture.y}, {picture.x + side, picture.y}, {picture.x + side, picture.y + side}, {picture.x, picture.y + side}}, 4, true, 1.2f,
              a.earned ? ui_ink : ui_faded(edge, 0.6f));

    const float line = r.y + r.h / 2 + size * 0.34f + (news ? 9 : counts ? -4 : 0) * all;
    if (news)
        ui_text(UI_MONO, SMALL, x, line - 20 * all, 0, ui_ink, SAY(earned));
    ui_text(UI_SERIF, size, x, line, 0, a.earned ? ui_ink : ui_faded(ui_cream, 0.72f), name);
    if (counts) {
        const SDL_FRect bar = {x, r.y + r.h - 12 * all, room, BAR};
        const SDL_FColor empty = ui_faded(black, 0.55f), full = ui_mixed(rim, black, 0.2f);
        ui_box(bar, empty, empty, empty, empty);
        ui_box((SDL_FRect){bar.x, bar.y, bar.w * a.done / a.need, bar.h}, full, full, full, full);
    }
}

/* One after the other, where the game has its clock, so that it covers no text */
void achievements_draw(float view)
{
    enum { EDGE = 14, LOW = 468, COMES = 14, STAYS = 180, GOES = 12, SHINES = 32, WIDE = 250, HIGH = 40 };       /* the times in the game's frames */
    static Uint64 since;
    if (!options.notices)
        waits = 0, since = 0;
    if (!waits)
        return;
    if (!since)
        since = ui_ticks(), menu_sound(SOUND_YES);
    const float t = ui_frames(since), away = SDL_clamp((t - COMES - STAYS) / GOES, 0, 1), left = 1 - SDL_clamp(t / COMES, 0, 1);
    if (away >= 1) {
        since = 0, waits--;
        SDL_memmove(waiting, waiting + 1, waits * sizeof(*waiting));
        return;
    }
    const float in = 1 - left * left * left - away * away;
    const SDL_FRect r = {view - (WIDE + EDGE) * in, LOW - HIGH, WIDE, HIGH};
    for (int k = 1; k <= 3; k++)                /* a soft shadow, for bright pictures */
        ui_stroke((SDL_FPoint[]){{r.x, r.y + 1}, {r.x + r.w, r.y + 1}, {r.x + r.w, r.y + r.h + 1}, {r.x, r.y + r.h + 1}}, 4, true, 3 * k, (SDL_FColor){0, 0, 0, 0.16f});
    achievement_card(*waiting, r, true, (t - COMES) / SHINES);
}
