/* The Extras page (extras.h). What it does to the game is in cheats.c. */
#include "extras.h"
#include "achievements.h"
#include "options.h"
#include "overlay.h"
#include "pages.h"
#include "ui.h"
#include <stdio.h>

Show extras_show;
int extras_clock;
static bool developers, serving;                /* serving: the chosen Eva is there */
static struct {
    int who, money, at, skill, level, other, friendship, love, affection, item, secret, known, room, skip, eva, state, health;
    int angel, episode, player, evas, city;
    int uid, defeated, next, hours, now_at, view, successor, scenario, hero;
} v = {.uid = 6, .successor = 2, .scenario = 1, .other = 2, .skill = 1, .item = 1, .secret = 1, .room = 1, .skip = 60, .eva = 2, .angel = 6, .episode = 1, .evas = 0xE, .city = 100};
static const char *answer;                      /* to what was done last, in place of the hint */

enum { WHO = 1, MONEY, AT, SKILL, LEVEL, OTHER, FRIENDSHIP, LOVE, AFFECTION, SECRET, KNOWN, EVA, STATE, HEALTH,
       DO_REST, DO_ITEM, DO_FILL, DO_SECRETS, DO_GO, DO_SKIP, DO_PLACES, DO_DOGMA, DO_SCENARIOS, DO_EVAS, DO_WEAPONS, DO_MENU, DO_BATTLE,
       EVERYTHING, EARNED, UID, DEFEATED, NEXT, HOURS, NOW_AT, VIEW, HERO, DO_SWITCH, DO_CAMERA, DO_SCENARIO, INFO, SCENES = 0x10000 };
#define VERB(e, j) .choices = &(const Choice){{e, j}, 0}
#define SCENE(kind, number, more, e, j) {ACTION, {e, j}, .choices = &(const Choice){{"", ""}, 0}, .id = (kind) * SCENES | (number) << 8 | (more)}

static const Choice people[] = {
    {{"Shinji", "シンジ"}, 1}, {{"Asuka", "アスカ"}, 2}, {{"Rei", "レイ"}, 3}, {{"Misato", "ミサト"}, 4}, {{"Gendo", "ゲンドウ"}, 5}, {{"Fuyutsuki", "冬月"}, 6},
    {{"Ritsuko", "リツコ"}, 7}, {{"Maya", "マヤ"}, 8}, {{"Hyuga", "日向"}, 9}, {{"Aoba", "青葉"}, 10}, {{"Kaji", "加持"}, 11}, {{"Hikari", "ヒカリ"}, 12},
    {{"Toji", "トウジ"}, 13}, {{"Kensuke", "ケンスケ"}, 14}, {{"Kaworu", "カヲル"}, 15}, {{"Pen Pen", "ペンペン"}, 16},
};
static const Choice skills[] = {
    {{"Housework", "家事"}, 1}, {{"Office work", "事務"}, 2}, {{"Computers", "情報"}, 3}, {{"Combat", "戦闘"}, 4},
};
static const Choice secrets[] = {
    {{"Structure of an Eva", "ＥＶＡの構造"}, 1}, {{"Eva Unit-01", "ＥＶＡ初号機"}, 2}, {{"Second Child", "セカンドチルドレン"}, 3}, {{"Yui Ikari", "碇ユイ"}, 4},
    {{"Gendo Ikari", "碇ゲンドウ"}, 5}, {{"NERV", "特務機関ネルフ"}, 6}, {{"Marduk Institute", "マルドゥック機関"}, 7}, {{"Gendo's ambition", "ゲンドウの野望"}, 8},
    {{"History of NERV", "ネルフの歴史"}, 9}, {{"Instrumentality", "人類補完計画の内容"}, 10}, {{"Gehirn", "ゲヒルン"}, 11}, {{"SEELE", "ゼーレ"}, 12},
    {{"A.T. Field", "Ａ．Ｔ．フィールド"}, 13}, {{"S2 Engine", "Ｓ２機関"}, 14}, {{"Angels", "使徒"}, 15}, {{"Adam", "アダム"}, 16}, {{"Dead Sea Scrolls", "死海文書"}, 17},
    {{"First Ancestral Race", "第１始祖民族"}, 18}, {{"Second Angel", "第２使徒"}, 19}, {{"Second Impact", "セカンドインパクト"}, 20}, {{"Third Impact", "サードインパクト"}, 21},
    {{"Lance of Longinus", "ロンギヌスの槍"}, 22}, {{"Dummy Plug", "ダミープラグ"}, 23}, {{"GeoFront", "ジオフロント"}, 24},
};
static const Choice items[] = {
    {{"Snacks", "スナック菓子"}, 1}, {{"Bento box", "コンビニ弁当"}, 2}, {{"Sweet roll", "菓子パン"}, 3}, {{"Sandwich", "サンドイッチ"}, 4},
    {{"Instant ramen", "インスタントラーメン"}, 5}, {{"Shortcake", "ショートケーキ"}, 6}, {{"Pudding", "プリン"}, 7}, {{"Juice", "ジュース"}, 8}, {{"Coffee", "コーヒー"}, 9},
    {{"Green tea", "緑茶"}, 10}, {{"Beer", "ビール"}, 11}, {{"Watermelon", "スイカ"}, 12}, {{"Newspaper", "新聞"}, 13}, {{"Weekly magazine", "週刊誌"}, 14},
    {{"Manga", "マンガ"}, 15}, {{"Travel guide", "トラベルガイドブック"}, 16}, {{"Necklace", "ネックレス"}, 17}, {{"Handkerchief", "ハンカチ"}, 18},
    {{"Pocket tissues", "ポケットティッシュ"}, 19}, {{"Eye drops", "目薬"}, 20}, {{"Sachet", "香水袋"}, 21}, {{"Hand mirror", "手鏡"}, 22},
    {{"Cooling band", "冷却バンド"}, 23}, {{"Deodorant", "エチケットスプレー"}, 24}, {{"Aroma oil", "アロマオイル"}, 25}, {{"Bath salts", "入浴剤"}, 26},
    {{"Sunglasses", "サングラス"}, 27}, {{"Earring", "ピアス"}, 28}, {{"Ring", "指輪"}, 29}, {{"Dirty book", "Ｈな本"}, 30}, {{"Study guide", "参考書"}, 31},
    {{"Lucky charm", "お守り"}, 32}, {{"SDAT", "ＳＤＡＴ"}, 33}, {{"PDA", "ＰＤＡ"}, 34}, {{"Teddy bear", "クマのぬいぐるみ"}, 35}, {{"Mug", "マグカップ"}, 36},
    {{"Camouflage suit", "迷彩服"}, 37}, {{"Cell phone", "携帯電話"}, 38}, {{"Fine wallet", "高級財布"}, 39}, {{"Sleep pillow", "安眠マクラ"}, 40},
    {{"Black Viper tonic", "絶倫黒マムシドリンク"}, 41}, {{"Max Water", "マックスウォーター"}, 42}, {{"Comfort Z", "快適ゼット"}, 43}, {{"Sports drink", "スポーツドリンク"}, 44},
    {{"Cry Drink", "クライドリンク"}, 45}, {{"Vulcan Juice", "ヴァルカンジュース"}, 46}, {{"Hedgehog extract", "ハリネズミエキス"}, 47}, {{"Horror Drink", "ホラードリンク"}, 48},
    {{"Uncensored report", "未検閲の報告書"}, 49}, {{"Top secret report", "極秘報告書"}, 50}, {{"Confidential report", "機密報告書"}, 51},
    {{"NERV staff ID", "ネルフスタッフＩＤ"}, 52}, {{"Senior NERV ID", "上級ネルフ職員ＩＤ"}, 53}, {{"Special fake ID", "特殊偽造ＩＤ"}, 54}, {{"SEELE ID", "ゼーレＩＤ"}, 55},
    {{"Kyoto trip plan", "京都出張計画書"}, 56}, {{"Second Branch plan", "第２支部視察計画書"}, 57}, {{"Antarctica plan", "南極視察計画書"}, 58},
    {{"Ogasawara plan", "小笠原出張計画書"}, 59}, {{"Germany trip plan", "ドイツ出張計画書"}, 60}, {{"Custom plugsuit", "特別仕様プラグスーツ"}, 61},
    {{"Bent glasses", "変形した眼鏡"}, 62},
};
static const Choice rooms[] = {
    {{"Misato's living room", "ミサト家リビング"}, 1}, {{"Misato's kitchen", "ミサト家キッチン"}, 2}, {{"Shinji's old room", "シンジの部屋（旧）"}, 3},
    {{"Shinji's new room", "シンジの部屋（新）"}, 4}, {{"Asuka's room", "アスカの部屋"}, 5}, {{"Misato's room", "ミサトの部屋"}, 6}, {{"Misato's washroom", "ミサト家洗面所"}, 7},
    {{"Commander's office", "総司令公務室"}, 8}, {{"Command Center", "発令所"}, 9}, {{"Misato's office", "ミサトの執務室"}, 10}, {{"NERV cafeteria", "ネルフ食堂"}, 11},
    {{"Ritsuko's lab", "リツコの研究室"}, 12}, {{"Kaji's room", "加持の個室"}, 13}, {{"Vending area A", "自販機コーナーＡ"}, 14}, {{"Vending area B", "自販機コーナーＢ"}, 15},
    {{"Kaworu's room", "カヲルの宿舎"}, 16}, {{"NERV bath", "ネルフ大浴場"}, 17}, {{"Central Dogma", "セントラルドグマ"}, 18}, {{"Rei's room", "レイの部屋"}, 19},
    {{"Rei's washroom", "レイ家洗面所"}, 20}, {{"Classroom 2-A", "２－Ａ教室"}, 21}, {{"School hallway", "学校廊下"}, 22}, {{"Convenience store", "コンビニ"}, 23},
    {{"Ruins", "廃墟"}, 24}, {{"Eva cage", "ＥＶＡケイジ"}, 26},
};
static const Choice angels[] = {
    {{"Sachiel", "サキエル"}, 6}, {{"Shamshel", "シャムシエル"}, 7}, {{"Ramiel", "ラミエル"}, 8}, {{"Israfel", "イスラフェル"}, 9}, {{"Matarael", "マトリエル"}, 10},
    {{"Bardiel in Matsushiro", "バルディエル（松代）"}, 267}, {{"Bardiel at NERV", "バルディエル（ネルフ）"}, 523}, {{"Zeruel", "ゼルエル"}, 12}, {{"Armisael", "アルミサエル"}, 13},
    {{"Mass Production Evas", "ＥＶＡ量産機"}, 15}, {{"Gaghiel", "ガギエル"}, 23}, {{"Sandalphon", "サンダルフォン"}, 24}, {{"Sahaquiel", "サハクィエル"}, 25},
    {{"Leliel", "レリエル"}, 27}, {{"Arael", "アラエル"}, 28}, {{"Tabris", "タブリス"}, 29}, {{"Jet Alone", "ＪＡ"}, 30},
};
static const Choice story_angels[] = {
    {{"Sachiel", "サキエル"}, 6}, {{"Shamshel", "シャムシエル"}, 7}, {{"Ramiel", "ラミエル"}, 8}, {{"Gaghiel", "ガギエル"}, 23}, {{"Israfel", "イスラフェル"}, 9},
    {{"Sandalphon", "サンダルフォン"}, 24}, {{"Matarael", "マトリエル"}, 10}, {{"Sahaquiel", "サハクィエル"}, 25}, {{"Iruel", "イロウル"}, 26}, {{"Leliel", "レリエル"}, 27},
    {{"Bardiel", "バルディエル"}, 11}, {{"Zeruel", "ゼルエル"}, 12}, {{"Arael", "アラエル"}, 28}, {{"Armisael", "アルミサエル"}, 13}, {{"Tabris", "タブリス"}, 29},
    {{"Mass Production Evas", "ＥＶＡ量産機"}, 15}, {{"Jet Alone", "ＪＡ"}, 30},
};
static const Choice next_angels[] = {
    {{"As the story goes", "物語どおり"}, 0},
    {{"Sachiel", "サキエル"}, 6}, {{"Shamshel", "シャムシエル"}, 7}, {{"Ramiel", "ラミエル"}, 8}, {{"Gaghiel", "ガギエル"}, 23}, {{"Israfel", "イスラフェル"}, 9},
    {{"Sandalphon", "サンダルフォン"}, 24}, {{"Matarael", "マトリエル"}, 10}, {{"Sahaquiel", "サハクィエル"}, 25}, {{"Iruel", "イロウル"}, 26}, {{"Leliel", "レリエル"}, 27},
    {{"Bardiel", "バルディエル"}, 11}, {{"Zeruel", "ゼルエル"}, 12}, {{"Arael", "アラエル"}, 28}, {{"Armisael", "アルミサエル"}, 13}, {{"Tabris", "タブリス"}, 29},
};
#define MENDED(who, ja, n) {{"A Mended Heart: " who, "補完される心：" ja}, n}
static const Choice scenarios[] = {
    {{"Angel Attack", "使徒、襲来"}, 1}, {{"Asuka Strikes!", "アスカ来日"}, 2}, {{"Rei, Beyond Her Heart", "レイ　心のむこうに"}, 3}, {{"Women's Battle", "女の戦い"}, 4},
    {{"Final Messenger", "最後のシ者"}, 5}, {{"Another World", "アナザー・ワールド"}, 6}, {{"Toji Again", "トウジふたたび"}, 7}, {{"VS. SEELE", "ＶＳゼーレ"}, 8},
    {{"Angel Buster", "エンジェルバスター"}, 9}, {{"Shibamuratic Balance", "シバムラティックバランス"}, 10}, {{"Instrumentality", "人類補完計画"}, 11},
    MENDED("Shinji", "シンジ", 12), MENDED("Asuka", "アスカ", 13), MENDED("Rei", "レイ", 14), MENDED("Misato", "ミサト", 15), MENDED("Gendo", "ゲンドウ", 16),
    MENDED("Fuyutsuki", "冬月", 17), MENDED("Ritsuko", "リツコ", 18), MENDED("Maya", "マヤ", 19), MENDED("Hyuga", "日向", 20), MENDED("Aoba", "青葉", 21),
    MENDED("Kaji", "加持", 22), MENDED("Hikari", "ヒカリ", 23), MENDED("Toji", "トウジ", 24), MENDED("Kensuke", "ケンスケ", 25), MENDED("Kaworu", "カヲル", 26),
    MENDED("Pen Pen", "ペンペン", 27),
};
static const Choice heroes[] = {
    {{"The usual", "本来の主人公"}, 0},
    {{"Shinji", "シンジ"}, 1}, {{"Asuka", "アスカ"}, 2}, {{"Rei", "レイ"}, 3}, {{"Misato", "ミサト"}, 4}, {{"Gendo", "ゲンドウ"}, 5}, {{"Fuyutsuki", "冬月"}, 6},
    {{"Ritsuko", "リツコ"}, 7}, {{"Maya", "マヤ"}, 8}, {{"Hyuga", "日向"}, 9}, {{"Aoba", "青葉"}, 10}, {{"Kaji", "加持"}, 11}, {{"Hikari", "ヒカリ"}, 12},
    {{"Toji", "トウジ"}, 13}, {{"Kensuke", "ケンスケ"}, 14}, {{"Kaworu", "カヲル"}, 15}, {{"Pen Pen", "ペンペン"}, 16},
};
static const Row event_rows[] = {
    SCENE(SHOW_EVENT, 1, 0, "Misato's promotion", "ミサトの昇進"), SCENE(SHOW_EVENT, 2, 0, "Pen Pen in heat", "ペンペンの発情"),
    SCENE(SHOW_EVENT, 3, 0, "Israfel appears", "イスラフェル登場、一回目"), SCENE(SHOW_EVENT, 4, 0, "The hot spring", "温泉"),
    SCENE(SHOW_EVENT, 5, 3, "Asuka arrives", "アスカ登場"), SCENE(SHOW_EVENT, 6, 0, "The American branch vanishes", "アメリカ支部消滅"),
    SCENE(SHOW_EVENT, 7, 3, "Unit-03 arrives", "三号機到着"), SCENE(SHOW_EVENT, 8, 3, "Bardiel appears", "バルディエル登場"),
    SCENE(SHOW_EVENT, 9, 0, "Kaworu summons Unit-04", "四号機をカヲルが召喚"), SCENE(SHOW_EVENT, 10, 0, "Unit-01 is frozen", "初号機凍結"),
    SCENE(SHOW_EVENT, 11, 3, "Iruel appears", "イロウル登場"), SCENE(SHOW_EVENT, 12, 0, "A sample of an Angel", "使徒のサンプルを見る"),
    SCENE(SHOW_EVENT, 13, 0, "Interfering with Jet Alone", "ＪＡに横やり"), SCENE(SHOW_EVENT, 14, 0, "Adam is brought in", "アダムの輸送"),
    SCENE(SHOW_EVENT, 15, 0, "The blackout", "停電"), SCENE(SHOW_EVENT, 16, 0, "The Lance is brought in", "ロンギヌスの槍輸送"),
    SCENE(SHOW_EVENT, 17, 0, "Evas go into mass production", "ＥＶＡ量産開始"), SCENE(SHOW_EVENT, 18, 0, "SEELE confers 1", "ゼーレのやりとり１"),
    SCENE(SHOW_EVENT, 19, 0, "SEELE confers 2", "ゼーレのやりとり２"), SCENE(SHOW_EVENT, 20, 0, "SEELE confers 3", "ゼーレのやりとり３"),
    SCENE(SHOW_EVENT, 21, 0, "SEELE confers 4", "ゼーレのやりとり４"), SCENE(SHOW_EVENT, 22, 0, "SEELE confers 5", "ゼーレのやりとり５"),
    SCENE(SHOW_EVENT, 23, 0, "Looking at the stars", "星を見る"), SCENE(SHOW_EVENT, 24, 0, "Assassination 1", "暗殺１"),
    SCENE(SHOW_EVENT, 25, 0, "Assassination 2", "暗殺２"), SCENE(SHOW_EVENT, 26, 0, "Assassination 3", "暗殺３"),
    SCENE(SHOW_EVENT, 27, 0, "Assassination 4", "暗殺４"), SCENE(SHOW_EVENT, 28, 0, "Assassination 5", "暗殺５"),
    SCENE(SHOW_EVENT, 29, 0, "The wedding", "結婚式"), SCENE(SHOW_EVENT, 30, 0, "Are you a pilot?", "あなたはパイロットですか？"),
    SCENE(SHOW_EVENT, 31, 0, "Ayanami's thighs", "綾波のふともも"), SCENE(SHOW_EVENT, 33, 0, "The school trip", "修学旅行"),
    SCENE(SHOW_EVENT, 35, 0, "The school festival", "学園祭"), SCENE(SHOW_EVENT, 36, 0, "Playing the cello", "チェロを弾く"),
    SCENE(SHOW_EVENT, 37, 0, "The ensemble", "アンサンブル"), SCENE(SHOW_EVENT, 38, 0, "Bumping into someone", "出会い頭にぶつかる"),
    SCENE(SHOW_EVENT, 39, 0, "A lifted skirt", "スカートが捲れる"), SCENE(SHOW_EVENT, 40, 0, "Visiting the grave", "墓参り"),
    SCENE(SHOW_EVENT, 41, 0, "Kaworu appears", "カヲル登場"), SCENE(SHOW_EVENT, 42, 0, "The JSSDF breaks in, for NERV staff", "戦略自衛隊侵入（ネルフ職員用）"),
    SCENE(SHOW_EVENT, 43, 0, "The JSSDF breaks in, for students", "戦略自衛隊侵入（学生用）"), SCENE(SHOW_EVENT, 44, 0, "Shinji", "シンジ"),
    SCENE(SHOW_EVENT, 45, 0, "Asuka", "アスカ"), SCENE(SHOW_EVENT, 46, 0, "Rei", "レイ"), SCENE(SHOW_EVENT, 47, 0, "Misato", "ミサト"),
    SCENE(SHOW_EVENT, 48, 0, "Gendo", "ゲンドウ"), SCENE(SHOW_EVENT, 49, 0, "Fuyutsuki", "冬月"), SCENE(SHOW_EVENT, 50, 0, "Ritsuko", "リツコ"),
    SCENE(SHOW_EVENT, 51, 0, "Maya", "マヤ"), SCENE(SHOW_EVENT, 52, 0, "Hyuga", "日向"), SCENE(SHOW_EVENT, 53, 0, "Aoba", "青葉"),
    SCENE(SHOW_EVENT, 54, 0, "Kaji", "加持"), SCENE(SHOW_EVENT, 55, 0, "Hikari", "ヒカリ"), SCENE(SHOW_EVENT, 56, 0, "Toji", "トウジ"),
    SCENE(SHOW_EVENT, 57, 0, "Kensuke", "ケンスケ"), SCENE(SHOW_EVENT, 58, 0, "Inside Shinji's mind", "心理描写シリーズ、シンジ"),
    SCENE(SHOW_EVENT, 59, 0, "Inside Misato's mind", "心理描写シリーズ、ミサト"), SCENE(SHOW_EVENT, 60, 0, "Inside Asuka's mind", "心理描写シリーズ、アスカ"),
    SCENE(SHOW_EVENT, 61, 0, "Inside Rei's mind", "心理描写シリーズ、レイ"), SCENE(SHOW_EVENT, 62, 0, "SEELE is angry", "怒るゼーレ"),
    SCENE(SHOW_EVENT, 63, 0, "Assassination as a penalty 1", "ペナルティー暗殺１"), SCENE(SHOW_EVENT, 64, 0, "Assassination as a penalty 2", "ペナルティー暗殺２"),
    SCENE(SHOW_EVENT, 65, 0, "Assassination as a penalty 3", "ペナルティー暗殺３"), SCENE(SHOW_EVENT, 66, 0, "Assassination as a penalty 4", "ペナルティー暗殺４"),
    SCENE(SHOW_EVENT, 82, 0, "Assassination as a penalty 5", "ペナルティー暗殺５"), SCENE(SHOW_EVENT, 83, 0, "Assassination as a penalty 6", "ペナルティー暗殺６"),
    SCENE(SHOW_EVENT, 84, 0, "Assassination as a penalty 7", "ペナルティー暗殺７"), SCENE(SHOW_EVENT, 85, 0, "Assassination as a penalty 8", "ペナルティー暗殺８"),
    SCENE(SHOW_EVENT, 67, 0, "Trip to Kyoto", "出張京都"), SCENE(SHOW_EVENT, 68, 0, "Trip to the Second Branch", "出張第２支部"),
    SCENE(SHOW_EVENT, 69, 0, "Trip to Antarctica", "出張南極"), SCENE(SHOW_EVENT, 70, 0, "Trip to Ogasawara", "出張小笠原"),
    SCENE(SHOW_EVENT, 71, 0, "Trip to Germany", "出張ドイツ"), SCENE(SHOW_EVENT, 72, 0, "Where Eva bodies are discarded", "ＥＶＡ素体廃棄所"),
    SCENE(SHOW_EVENT, 73, 0, "Central Dogma", "セントラルドグマ"), SCENE(SHOW_EVENT, 74, 0, "Heaven's Door?", "ヘブンズドア？"),
    SCENE(SHOW_EVENT, 75, 0, "The duct beside the lab", "研究室横ダクト"), SCENE(SHOW_EVENT, 76, 0, "Terminal Dogma", "ターミナルドグマ"),
    SCENE(SHOW_EVENT, 77, 0, "Fighting Iruel 1", "イロウル戦その一"), SCENE(SHOW_EVENT, 78, 0, "Fighting Iruel 2", "イロウル戦その二"),
    SCENE(SHOW_EVENT, 79, 0, "Fighting Iruel 3", "イロウル戦その三"), SCENE(SHOW_EVENT, 80, 0, "Fighting Iruel 4", "イロウル戦その四"),
    SCENE(SHOW_EVENT, 81, 0, "Fighting Iruel 5", "イロウル戦その五"), SCENE(SHOW_EVENT, 86, 0, "Shinji after Leliel", "レリエル戦後、シンジ"),
    SCENE(SHOW_EVENT, 87, 0, "Shinji after merging with the Eva", "エヴァ融合後、シンジ"), SCENE(SHOW_EVENT, 88, 0, "Free roam tutorial 1", "フリーターンチュートリアル１"),
    SCENE(SHOW_EVENT, 91, 0, "Free roam tutorial 2", "フリーターンチュートリアル２"), SCENE(SHOW_EVENT, 92, 0, "Free roam tutorial 3", "フリーターンチュートリアル３"),
    SCENE(SHOW_EVENT, 89, 0, "The new Evas arrive", "新エヴァ登場"), SCENE(SHOW_EVENT, 90, 0, "The new weapons arrive", "新武器登場"),
    SCENE(SHOW_EVENT, 94, 0, "Asuka takes the room", "アスカに部屋を取られた"), SCENE(SHOW_EVENT, 95, 0, "Tokyo-3 is destroyed", "第３新東京市壊滅"),
};
static const Row scene_rows[] = {
    SCENE(SHOW_OPENING, 1, 0, "Opening: Angel Attack", "開始：使徒襲来"), SCENE(SHOW_OPENING, 2, 7, "Opening: Asuka Strikes!", "開始：アスカ来日"),
    SCENE(SHOW_OPENING, 3, 0, "Opening: Rei, Beyond Her Heart", "開始：レイ　心のむこうに"), SCENE(SHOW_OPENING, 4, 0, "Opening: Final Messenger", "開始：最後のシ者"),
    SCENE(SHOW_OPENING, 5, 0, "Opening: Women's Battle", "開始：女の戦い"), SCENE(SHOW_OPENING, 6, 0, "Opening: Another World", "開始：アナザー・ワールド"),
    SCENE(SHOW_OPENING, 7, 0, "Opening: Angel Buster", "開始：エンジェルバスター"), SCENE(SHOW_OPENING, 8, 0, "Opening: Toji Again", "開始：トウジふたたび"),
    SCENE(SHOW_OPENING, 9, 0, "Opening: VS. SEELE", "開始：ＶＳゼーレ"), SCENE(SHOW_OPENING, 10, 0, "Opening: Shibamuratic Balance", "開始：シバムラティックバランス"),
    SCENE(SHOW_OPENING, 11, 0, "Opening: Instrumentality", "開始：人類補完計画"), SCENE(SHOW_OPENING, 12, 0, "Opening: A Mended Heart", "開始：補完される心"),
    SCENE(SHOW_ARRIVAL, 0, 3, "Arrival: Sachiel", "登場：サキエル"), SCENE(SHOW_ARRIVAL, 1, 4, "Arrival: Shamshel", "登場：シャムシエル"),
    SCENE(SHOW_ARRIVAL, 2, 5, "Arrival: Ramiel", "登場：ラミエル"), SCENE(SHOW_ARRIVAL, 3, 7, "Arrival: Israfel, second time", "登場：イスラフェル、２回目"),
    SCENE(SHOW_ARRIVAL, 9, 8, "Arrival: Sandalphon", "登場：サンダルフォン"), SCENE(SHOW_ARRIVAL, 4, 9, "Arrival: Matarael", "登場：マトリエル"),
    SCENE(SHOW_ARRIVAL, 10, 10, "Arrival: Sahaquiel", "登場：サハクィエル"), SCENE(SHOW_ARRIVAL, 11, 12, "Arrival: Leliel", "登場：レリエル"),
    SCENE(SHOW_ARRIVAL, 5, 14, "Arrival: Zeruel", "登場：ゼルエル"), SCENE(SHOW_ARRIVAL, 12, 15, "Arrival: Arael", "登場：アラエル"),
    SCENE(SHOW_ARRIVAL, 6, 16, "Arrival: Armisael", "登場：アルミサエル"), SCENE(SHOW_ARRIVAL, 7, 17, "Arrival: Tabris", "登場：タブリス"),
    SCENE(SHOW_ARRIVAL, 15, 3, "Battle simulation 1", "戦闘シミュレーション１"), SCENE(SHOW_ARRIVAL, 16, 3, "Battle simulation 2", "戦闘シミュレーション２"),
    SCENE(SHOW_ENDING, 2, 0, "Ending: defeat, as in the film", "結末：劇場版敗北"), SCENE(SHOW_ENDING, 4, 0, "Ending: victory, as in the film", "結末：劇場版勝利"),
    SCENE(SHOW_ENDING, 3, 0, "Ending: father and son", "結末：父と子の和解"), SCENE(SHOW_ENDING, 1, 6, "Ending: Sachiel reaches Lilith", "結末：サキエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 7, "Ending: Shamshel reaches Lilith", "結末：シャムシエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 8, "Ending: Ramiel reaches Lilith", "結末：ラミエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 23, "Ending: Gaghiel reaches Lilith", "結末：ガギエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 9, "Ending: Israfel reaches Lilith", "結末：イスラフェルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 24, "Ending: Sandalphon reaches Lilith", "結末：サンダルフォンのリリス接触"),
    SCENE(SHOW_ENDING, 1, 10, "Ending: Matarael reaches Lilith", "結末：マトリエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 25, "Ending: Sahaquiel reaches Lilith", "結末：サハクィエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 26, "Ending: Iruel reaches Lilith", "結末：イロウルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 27, "Ending: Leliel reaches Lilith", "結末：レリエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 11, "Ending: Bardiel reaches Lilith", "結末：バルディエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 12, "Ending: Zeruel reaches Lilith", "結末：ゼルエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 28, "Ending: Arael reaches Lilith", "結末：アラエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 13, "Ending: Armisael reaches Lilith", "結末：アルミサエルのリリス接触"),
    SCENE(SHOW_ENDING, 1, 29, "Ending: Tabris reaches Lilith", "結末：タブリスのリリス接触"),
    {ACTION, {"The developers' own menu", "開発者用デバッグメニュー"}, {"Free roam only, in Japanese. Some of it can spoil a game.", "フリーモード専用です。データが壊れることがあります。"}, VERB("OPEN", "開く"), .only = &developers, .id = DO_MENU},
};
#define LIST(c) .choices = c, .count = SDL_arraysize(c)
#define WHO_ROW {CHOICE, {"Character", "キャラクター"}, {"Whom the rows below are about.", "下の項目の対象です。"}, &v.who, LIST(people), .id = WHO}

static const Row person_rows[] = {
    WHO_ROW,
    {NUMBER, {"Money", "所持金"}, {"Hold the key to go faster.", "押し続けると速く変わります。"}, &v.money, .count = 999999, .step = 100, .unit = {" yen", "円"}, .id = MONEY},
    {ACTION, {"Needs", "充足度"}, {"Meets all needs: hunger, sleep and the others.", "食欲や睡眠など、すべての充足度を回復します。"}, VERB("REFILL", "全回復"), .id = DO_REST},
    {PERCENT, {"A.T.", "Ａ．Ｔ．"}, {"The bar at the lower left. It goes on changing with what happens.", "左下のゲージです。その後の出来事でまた変わります。"}, &v.at, .count = 100, .id = AT},
    {CHOICE, {"Skill", "技能"}, {"Which one the row below is about.", "下の項目の対象です。"}, &v.skill, LIST(skills), .id = SKILL},
    {NUMBER, {"Skill level", "技能レベル"}, {"Up to 99.", "最大９９です。"}, &v.level, .count = 99, .step = 1, .id = LEVEL},
};
static const Row feeling_rows[] = {
    WHO_ROW,
    {CHOICE, {"Towards", "相手"}, {"What the character feels for this one. Not the other way round.", "この相手に対する気持ちです。相手からの気持ちは変わりません。"}, &v.other, LIST(people), .id = OTHER},
    {NUMBER, {"Friendship", "友情"}, {"From -100 to 100. It goes on changing with what happens.", "－１００から１００までです。その後の出来事でまた変わります。"}, &v.friendship, .least = -100, .count = 100, .step = 5, .id = FRIENDSHIP},
    {NUMBER, {"Love", "性愛"}, {"From -100 to 100. It goes on changing with what happens.", "－１００から１００までです。その後の出来事でまた変わります。"}, &v.love, .least = -100, .count = 100, .step = 5, .id = LOVE},
    {NUMBER, {"Affection", "親愛"}, {"From -100 to 100. It goes on changing with what happens.", "－１００から１００までです。その後の出来事でまた変わります。"}, &v.affection, .least = -100, .count = 100, .step = 5, .id = AFFECTION},
};
static const Row item_rows[] = {
    WHO_ROW,
    {PICK, {"Add an item", "アイテム追加"}, {"Confirm adds it. A bag holds 16.", "決定で追加します。１６個まで持てます。"}, &v.item, LIST(items), .id = DO_ITEM},
    {ACTION, {"Fill the bag", "アイテム満載"}, {"With one of each, beginning with the item above.", "上のアイテムから順番に、１個ずつ入れます。"}, VERB("FILL", "満載にする"), .id = DO_FILL},
    {CHOICE, {"Secret", "謎"}, {"Which one the row below is about.", "下の項目の対象です。"}, &v.secret, LIST(secrets), .id = SECRET},
    {CHOICE, {"Known", "謎レベル"}, {"How much the character knows of it.", "どこまで知っているかです。"}, &v.known, CHOICES({{"Nothing", "０"}, 0}, {{"1", "１"}, 1}, {{"2", "２"}, 2}, {{"All", "３"}, 3}), .id = KNOWN},
    {ACTION, {"All secrets", "すべての謎"}, {"The character knows everything of all 24.", "２４の謎をすべて最大にします。"}, VERB("LEARN", "すべて知る"), .id = DO_SECRETS},
};
static const Row world_rows[] = {
    {PICK, {"Go to", "移動"}, {"Confirm takes you there.", "決定ですぐに移動します。"}, &v.room, LIST(rooms), .id = DO_GO},
    {PICK, {"Let time pass", "時間を進める"}, {"Confirm lets it pass at once. An Angel may come.", "決定ですぐに進みます。使徒が来ることもあります。"},
     &v.skip, CHOICES({{"10 minutes", "１０分"}, 10}, {{"1 hour", "１時間"}, 60}, {{"6 hours", "６時間"}, 360}, {{"1 day", "１日"}, 1440}, {{"3 days", "３日"}, 4320}), .id = DO_SKIP},
    {CHOICE, {"Clock", "時計"}, {"Until you close HERZ. As set: like Passage of time in the settings.", "ＨＥＲＺを終了するまで有効です。設定どおり：オプションの時間経過速度に従います。"},
     &extras_clock, CHOICES({{"As set", "設定どおり"}, 0}, {{"10x", "１０倍"}, 6}, {{"Nearly stopped", "ほぼ停止"}, 10000})},
    {ACTION, {"Central Dogma", "セントラルドグマ"}, {"Everyone may enter it.", "全員が入れるようになります。"}, VERB("OPEN", "解放"), .id = DO_DOGMA},
    {ACTION, {"Places for some only", "場所の人的制限"}, {"Anyone may sit, sleep and act anywhere, until the next battle.", "だれでもどの場所でも行動できます。次の戦闘まで有効です。"}, VERB("OPEN TO ALL", "解除"), .id = DO_PLACES},
};
static const Row play_rows[] = {
    {PICK, {"Switch character", "プレーヤー交代"}, {"Confirm goes on as this one. Whatever anyone is doing just now ends, as after loading a save.", "決定で交代します。ロードしたときと同じように、全員の行動は中断します。"}, &v.successor, LIST(people), .id = DO_SWITCH},
    {ACTION, {"Free camera", "フリーカメラ"}, {"F7, or clicking both sticks, starts and ends it. WASD, Space and C move, holding the left mouse button turns. Or both sticks, R1 and L1.",
        "Ｆ７か、両スティックの同時押し込みで開始、終了します。ＷＡＳＤ、Ｓｐａｃｅ、Ｃで移動、左ドラッグで回転します。または左右スティックとＲ１、Ｌ１です。"}, VERB("LOOK AROUND", "開始"), .id = DO_CAMERA},
    {CHOICE, {"Scenario", "シナリオ"}, {"All 27, unlocked or not.", "未解放のものも選べます。"}, &v.scenario, LIST(scenarios)},
    {CHOICE, {"Start as", "主人公"}, {"The story was written for the usual one. Others may miss parts of it.", "本来の主人公以外では、起こらないイベントもあります。"}, &v.hero, LIST(heroes), .id = HERO},
    {ACTION, {"New game", "ニューゲーム"}, {"Begins the scenario above. The running game ends.", "上のシナリオを始めます。今のゲームは終了します。"}, VERB("START", "開始"), .id = DO_SCENARIO},
    {ACTION, {"All scenarios", "全シナリオ"}, {"On the title screen, once you have saved this game.", "セーブすると、タイトル画面で選べるようになります。"}, VERB("UNLOCK", "解放"), .id = DO_SCENARIOS},
};
static const Row angel_rows[] = {
    {CHOICE, {"Angel", "使徒"}, {"Which one the row below is about.", "下の項目の対象です。"}, &v.uid, LIST(story_angels), .id = UID},
    {CHOICE, {"State", "状態"}, {"Bring a defeated one back, or be rid of one that has not come yet.", "倒した使徒を復活させたり、まだ来ていない使徒を倒したことにできます。"},
     &v.defeated, CHOICES({{"Still to come", "未登場"}, 0}, {{"Defeated", "殲滅済"}, 1}), .id = DEFEATED},
    {CHOICE, {"Next Angel", "次の使徒"}, {"Who comes next, even if it was defeated.", "次に来る使徒です。倒した使徒も選べます。"}, &v.next, LIST(next_angels), .id = NEXT},
    {NUMBER, {"It comes in", "出現まで"}, {"Counted in the game's time. At 0 it comes at once.", "ゲーム内の時間です。０時間にするとすぐに来ます。"}, &v.hours, .count = 720, .step = 1, .unit = {" hours", "時間"}, .id = HOURS},
    {NUMBER, {"Episode", "話数"}, {"How far the story is. Much depends on it.", "物語の進み具合です。さまざまな条件に使われます。"}, &v.now_at, .least = 1, .count = 26, .step = 1, .id = NOW_AT},
};

/* What is going on. The first two rows choose, and look() writes the rest. */
enum { NOW, NEEDS, FEELS, FELT, MEMORIES, INFO_LINES = 200 };
static bool info_seen[INFO_LINES], one_person;
static struct { char label[96], value[64], hint[260]; Choice choice; } info[INFO_LINES];
static Row info_rows[2 + INFO_LINES] = {
    {CHOICE, {"Show", "表示"}, {"Nothing here changes the game.", "見るだけなので、ゲームには影響しません。"}, &v.view,
     CHOICES({{"What everyone is doing", "全員の行動"}, NOW}, {{"Needs and wishes", "充足度と欲望"}, NEEDS}, {{"Feelings for others", "相手への気持ち"}, FEELS},
             {{"Feelings of others", "相手からの気持ち"}, FELT}, {{"Memories", "記憶"}, MEMORIES}), .id = VIEW},
    {CHOICE, {"Character", "キャラクター"}, {"Whom the lines below are about.", "下に表示する人です。"}, &v.who, LIST(people), .only = &one_person, .id = WHO},
};
/* In a battle that anybody else does not see, nothing can be done. */
static const Choice fighters[] = {{{"Shinji", "シンジ"}, 1}, {{"Asuka", "アスカ"}, 2}, {{"Rei", "レイ"}, 3}, {{"Toji", "トウジ"}, 13}, {{"Kaworu", "カヲル"}, 15}, {{"Misato", "ミサト"}, 4}, {{"Gendo", "ゲンドウ"}, 5}};
#define HOLD(bit, e, j, eh, jh) {TOGGLE, {e, j}, {eh, jh}, &options.cheats, .count = bit}
static const Row battle_rows[] = {
    HOLD(HOLD_EVAS_LIVE, "Evas cannot be destroyed", "エヴァ死亡なし", "At no health left they fight on.", "体力がなくなっても戦えます。"),
    HOLD(HOLD_POWER, "Evas do not run out of power", "活動限界なし", "Without the cable, too.", "ケーブルがなくても動き続けます。"),
    HOLD(HOLD_NO_BERSERK, "Unit-01 does not go berserk", "暴走なし", "", ""),
    HOLD(HOLD_VISIBLE, "The Angel is always visible", "使徒を常に表示", "On the map, also where nobody sees it.", "索敵していなくてもマップに表示します。"),
    HOLD(HOLD_ANGEL_STILL, "The Angel stands still", "使徒停止", "", ""),
    HOLD(HOLD_EVAS_STILL, "Other Evas stand still", "味方のエヴァ停止", "Those you do not control.", "操作していないエヴァが止まります。"),
    HOLD(HOLD_UN_STILL, "UN forces stand still", "国連軍停止", "", ""),
    HOLD(HOLD_CITY_STILL, "Armed buildings do not fire", "兵装ビル停止", "", ""),
    HOLD(HOLD_NO_ATTACK_SCENES, "Skip attack scenes", "戦闘デモなし", "This is no cheat, only faster.", "チートにはなりません。"),
    HOLD(HOLD_NO_BRIEFING | HOLD_NO_ARRIVAL | HOLD_NO_LAUNCH, "Skip briefings and launches", "作戦伝達、出撃デモなし", "This is no cheat, only faster.", "チートにはなりません。"),
};
static const Choice evas[] = {{{"Unit-00", "零号機"}, 1}, {{"Unit-01", "初号機"}, 2}, {{"Unit-02", "弐号機"}, 3}, {{"Unit-03", "参号機"}, 4}, {{"Unit-04", "四号機"}, 5}};
static const Row eva_rows[] = {
    {CHOICE, {"Eva", "エヴァ"}, {"Which one the rows below are about.", "下の項目の対象です。"}, &v.eva, LIST(evas), .id = EVA},
    {CHOICE, {"State", "状態"}, {"Bring back a lost Eva, or one that is not in the story yet.", "ロストしたエヴァや未登場のエヴァも戻せます。"},
     &v.state, CHOICES({{"Away", "未登場"}, EVA_AWAY}, {{"In service", "配備"}, 0}, {{"Lost", "ロスト"}, EVA_LOST}), .id = STATE},
    {PERCENT, {"Health", "体力"}, {"For the next battle.", "次の戦闘での体力です。"}, &v.health, .count = 100, .only = &serving, .id = HEALTH},
    {ACTION, {"New Evas", "新エヴァ"}, {"The improved Units 00, 01 and 02, if they are in service.", "配備中の零号機、初号機、弐号機が新型になります。"}, VERB("GET", "入手"), .id = DO_EVAS},
    {ACTION, {"New weapons", "新武器"}, {"They are ready for the next battle.", "次の戦闘から使えます。"}, VERB("GET", "入手"), .id = DO_WEAPONS},
};
static const Row fight_rows[] = {
    {CHOICE, {"Angel", "使徒"}, {"The last seven, from Gaghiel to Jet Alone, are told in scenes only.", "ガギエルからＪＡまでの最後の７つは、イベントだけで進みます。"}, &v.angel, LIST(angels)},
    {NUMBER, {"Episode", "話数"}, {"How far the story is. Later ones are harder.", "物語の進み具合です。後のほうが難しくなります。"}, &v.episode, .least = 1, .count = 17, .step = 1},
    {CHOICE, {"Play as", "プレーヤー"}, {"Pilots fight in their Eva. Misato and Gendo are at NERV.", "パイロットはエヴァで戦います。ミサトとゲンドウはネルフ本部にいます。"}, &v.player, LIST(fighters)},
    {CHOICE, {"Evas", "エヴァ"}, {"All are repaired.", "すべて修理済みです。"}, &v.evas, CHOICES({{"Unit-01", "初号機"}, 0x4}, {{"00, 01, 02", "零、初、弐"}, 0xE}, {{"All five", "全機"}, 0x3E})},
    {PERCENT, {"City", "街"}, {"How much of Tokyo-3 is still standing.", "第３新東京市の施設稼動率です。"}, &v.city, .count = 100},
    {ACTION, {"Battle", "戦闘"}, {"Your game waits, and comes back afterwards just as it is now.", "今のゲームは中断し、終わると元のところに戻ります。"}, VERB("START", "開始"), .id = DO_BATTLE},
};
/* The number earned, and one line for each */
static Row achievement_rows[1 + ACHIEVEMENTS];
static void list_achievements(void)
{
    static Choice stands[SDL_arraysize(achievement_rows)];
    static char counts[SDL_arraysize(achievement_rows)][16];
    const Text done = {"EARNED", "達成"};
    achievement_rows[0] = (Row){LINE, {"Achievements earned", "達成した実績"}, {"They belong to HERZ, not to a save. A new game or a deleted file does not take them away.",
        "実績はセーブデータではなくＨＥＲＺに記録され、データを消しても残ります。"}, .id = EARNED};
    snprintf(counts[0], sizeof(counts[0]), "%d / %d", achievements_earned(), ACHIEVEMENTS);
    for (int i = 0; i < ACHIEVEMENTS; i++) {
        const Achievement a = achievement(i);
        achievement_rows[1 + i] = (Row){.kind = LINE, .label = a.name, .hint = a.goal};
        *counts[1 + i] = 0;
        if (a.need)
            snprintf(counts[1 + i], sizeof(counts[1 + i]), "%d / %d", a.done, a.need);
        stands[1 + i].name = a.earned ? done : (Text){counts[1 + i], counts[1 + i]};
    }
    stands[0].name = (Text){counts[0], counts[0]};
    for (unsigned i = 0; i < SDL_arraysize(achievement_rows); i++)
        achievement_rows[i].choices = &stands[i], achievement_rows[i].count = 1;
}
static const Row everything = {CHOICE, {"Cheats / debug", "チート／デバッグ"}, {"More pages: info, cheats, scenes and battles. Achievements stay on until you use a cheat.",
    "情報、チート、イベント鑑賞などのページを追加します。実績が無効になるのは、チートを使ったときだけです。"}, &options.extras, SWITCH, .id = EVERYTHING};
static const Tab tabs[] = {
    {{"ACHIEVEMENTS", "実績"}, ROWS(achievement_rows), .list = true}, {MODS_TAB, .foot = &everything},
    /* Only with `everything` */
    {{"INFO", "情報"}, ROWS(info_rows), .list = true}, {{"PEOPLE", "人物"}, ROWS(person_rows)}, {{"FEELINGS", "気持ち"}, ROWS(feeling_rows)}, {{"ITEMS", "持ち物"}, ROWS(item_rows)},
    {{"PLAY", "プレイ"}, ROWS(play_rows)}, {{"WORLD", "世界"}, ROWS(world_rows)}, {{"ANGELS", "使徒"}, ROWS(angel_rows)},
    {{"RULES", "ルール"}, ROWS(battle_rows), .list = true}, {{"EVAS", "エヴァ"}, ROWS(eva_rows)}, {{"BATTLE", "戦闘"}, ROWS(fight_rows)},
    {{"EVENTS", "イベント"}, ROWS(event_rows), .list = true}, {{"SCENES", "シーン"}, ROWS(scene_rows), true},
};

static void changed(const Row *r);
static bool done(const Row *r);
static const char *note(const Row *r);
enum { ALWAYS = 2 };                            /* how many tabs are there without `everything` */
static Book book = {"エクストラ", "EXTRAS", tabs, ALWAYS, 562, changed, done, note};
static void add_pages(void) { book.count = options.extras ? SDL_arraysize(tabs) : ALWAYS; }

static bool warned;                             /* since a file was loaded or saved */
void extras_warn_again(void) { warned = false; }

void extras_cheats_off(void) { options.cheats &= HOLD_SCENES, extras_clock = 0; }

/* Without those from an earlier time: only what the player does from now on is a cheat. */
void extras_allow(void)
{
    warned = true, options.extras = true;
    extras_cheats_off();
    add_pages();
}

static void switched(void)
{
    if (options.extras && !warned && !cheat_used())
        options.extras = false, overlay_ask_cheats();
    else if (options.extras)
        extras_allow();
    add_pages();
}

static const char *name_of(const Choice *list, int count, int value, const char *other)
{
    for (int i = 0; i < count; i++)
        if (list[i].value == value)
            return SAY(list[i].name);
    return other;
}
static const char *person(int who) { return name_of(people, SDL_arraysize(people), who, ""); }

static const char *place(int map)
{
    static const Choice more[] = {
        {{"On the way in the city", "市内を移動中"}, 31}, {{"On the way at NERV", "ネルフ内を移動中"}, 32}, {{"At home", "自宅"}, 33}, {{"NERV's quarters", "ネルフの宿舎"}, 34},
        {{"Not in the story", "不在"}, PLACE_AWAY}, {{"In hospital", "入院中"}, PLACE_HOSPITAL}, {{"Gone", "もういない"}, PLACE_GONE},
    };
    const Text other = {"Somewhere", "どこか"};
    return name_of(rooms, SDL_arraysize(rooms), map, name_of(more, SDL_arraysize(more), map, SAY(other)));
}

/* A text of the game */
static void said(Look what, int who, int which, char *out, size_t size)
{
    char text[256];
    int n = SDL_min(cheat_look(what, who, which), (int)sizeof(text) - 1);
    for (int i = 0; i < n; i++)
        text[i] = (char)cheat_letter(i);
    text[SDL_max(n, 0)] = 0;
    ui_from_game(text, out, size);
}

static int lines;
/* One more line. Its hint is what it returns. */
static char *line(const char *label, const char *value)
{
    const int i = lines < INFO_LINES ? lines++ : INFO_LINES - 1;
    SDL_strlcpy(info[i].label, label, sizeof(info[i].label)), SDL_strlcpy(info[i].value, value, sizeof(info[i].value));
    info[i].hint[0] = 0;
    return info[i].hint;
}
enum { HINT_SIZE = sizeof(info[0].hint) };

static void look_now(void)
{
    const Text idle = {"Nothing in particular", "特になし"}, elsewhere = {"This can only be seen in free roam", "フリーモードでのみ表示できます"};
    if (!cheat_roams()) {
        line(SAY(elsewhere), "");
        return;
    }
    for (int who = 1; who <= CHEAT_PEOPLE; who++) {
        char doing[200], label[300];
        const int map = cheat_look(LOOK_PLACE, who, 0);
        said(LOOK_DOING, who, 0, doing, sizeof(doing));
        if (map <= 0 || !*doing)
            SDL_strlcpy(doing, map <= 0 ? "" : SAY(idle), sizeof(doing));
        SDL_snprintf(label, sizeof(label), *doing ? settings_japanese ? "%s：%s" : "%s: %s" : "%s", person(who), doing);
        SDL_strlcpy(line(label, place(map)), doing, HINT_SIZE);
    }
}

static void look_needs(void)
{
    static const Text needs[LOOK_NEEDS] = {{"Food", "体力"}, {"Drink", "水分"}, {"Sleep", "睡眠"}, {"Toilet", "生理"}, {"Washing", "清潔"}};
    static const Text wishes[LOOK_WISHES] = {
        {"To recover", "体力を回復したい"}, {"To drink", "喉が渇いた"}, {"To sleep", "睡眠欲"}, {"To avoid somebody", "嫌いな人から遠ざかりたい"}, {"Lust", "色欲"},
        {"Possessions", "物欲"}, {"Money", "金欲"}, {"Honor", "名誉欲"}, {"Power", "力欲"}, {"To be liked by all", "みんなに好かれたい"}, {"To do what is right", "正義をなしたい"},
        {"To live for love", "恋に生きたい"}, {"To do nothing", "何もしたくない"}, {"To go to the toilet", "トイレに行きたい"}, {"To live for friendship", "友情に生きよう"},
        {"To live for affection", "親愛に生きよう"},
    };
    static const Text moods[LOOK_MOODS] = {{"Calm", "普通"}, {"Cheerful", "爽快"}, {"Sad", "悲しい"}, {"Angry", "怒り"}, {"In pain", "苦痛"}, {"Tense", "緊張"}, {"Aroused", "発情"}};
    const Text mood = {"Mood", "感情"}, need = {"100 is fully met.", "１００で満たされています。"}, wish = {"The wishes, the strongest first. They decide what a character does next.", "欲望の強い順です。次の行動が決まります。"};
    int best = 1, at[LOOK_WISHES], order[LOOK_WISHES];
    char value[20];
    for (int i = 2; i <= LOOK_MOODS; i++)
        if (cheat_look(LOOK_MOOD, v.who, i) > cheat_look(LOOK_MOOD, v.who, best))
            best = i;
    line(SAY(mood), SAY(moods[best - 1]));
    for (int i = 1; i <= LOOK_NEEDS; i++) {
        SDL_snprintf(value, sizeof(value), "%d", cheat_look(LOOK_NEED, v.who, i));
        SDL_strlcpy(line(SAY(needs[i - 1]), value), SAY(need), HINT_SIZE);
    }
    for (int i = 0; i < LOOK_WISHES; i++) {
        int k = i;
        at[i] = cheat_look(LOOK_WISH, v.who, i + 1);
        for (; k > 0 && at[order[k - 1]] < at[i]; k--)
            order[k] = order[k - 1];
        order[k] = i;
    }
    for (int i = 0; i < LOOK_WISHES; i++) {
        SDL_snprintf(value, sizeof(value), "%d", at[order[i]]);
        SDL_strlcpy(line(SAY(wishes[order[i]]), value), SAY(wish), HINT_SIZE);
    }
}

static void look_feelings(void)
{
    const Text all = {"Friendship %d, love %d, affection %d, each from -100 to 100.", "友情%d、性愛%d、親愛%d。それぞれ－１００から１００までです。"};
    const Text strangers = {"Have not met", "面識なし"};
    for (int i = 1; i <= CHEAT_PEOPLE; i++) {
        const int from = v.view == FEELS ? v.who : i, to = v.view == FEELS ? i : v.who;
        const int f = cheat_get(CHEAT_FRIENDSHIP, from, to), l = cheat_get(CHEAT_LOVE, from, to), a = cheat_get(CHEAT_AFFECTION, from, to);
        char value[40];
        if (from == to)
            continue;
        if (cheat_look(LOOK_KNOWS, from, to))
            SDL_snprintf(value, sizeof(value), "%4d / %4d / %4d", f, l, a);
        else
            SDL_strlcpy(value, SAY(strangers), sizeof(value));
        SDL_snprintf(line(person(i), value), HINT_SIZE, SAY(all), f, l, a);
    }
}

static const char *people_of(int bits)
{
    const Text many = {"several people", "大勢"};
    int found = 0;
    for (int i = 1; i <= CHEAT_PEOPLE; i++)
        if (bits >> i & 1)
            found = found ? -1 : i;
    return found > 0 ? person(found) : found ? SAY(many) : NULL;
}

static void look_memories(void)
{
    static const Text effects[] = {{"A.T.", "Ａ．Ｔ．"}, {"friendship", "友情"}, {"love", "性愛"}, {"affection", "親愛"}};
    const Text today = {"Today", "今日"}, yesterday = {"Yesterday", "昨日"}, ago = {"%d days ago", "%d日前"}, before = {"From before the story", "物語が始まる前のこと"};
    const Text battle = {"Something in a battle", "戦闘中のこと"}, other = {"Something else", "そのほかのこと"}, none = {"No memories", "記憶なし"};
    const int count = SDL_min(cheat_look(LOOK_MEMORIES, v.who, 0), INFO_LINES), now = cheat_look(LOOK_NOW, v.who, 0);
    int when[INFO_LINES], order[INFO_LINES], n = 0;
    for (int i = 0; i < count; i++) {                   /* the newest first */
        int k = n;
        when[i] = cheat_look(LOOK_WHEN, v.who, i);
        if (when[i] < 0)
            continue;
        for (; k > 0 && when[order[k - 1]] < when[i]; k--)
            order[k] = order[k - 1];
        order[k] = i, n++;
    }
    for (int k = 0; k < n; k++) {
        const int i = order[k], tag = cheat_look(LOOK_TAG, v.who, i), days = now / 1440 - when[i] / 1440;
        const char *from = people_of(cheat_look(LOOK_FROM, v.who, i)), *to = people_of(cheat_look(LOOK_TO, v.who, i));
        char what[96] = "", value[64];
        if (tag && tag < 1000)
            said(LOOK_WHAT, v.who, i, what, sizeof(what));
        if (!*what)
            SDL_strlcpy(what, SAY(*(tag >= 2000 ? &before : tag >= 1000 ? &battle : &other)), sizeof(what));
        if (days > 1)
            SDL_snprintf(value, sizeof(value), SAY(ago), days);
        else
            SDL_snprintf(value, sizeof(value), "%s %d:%02d", SAY(*(days == 1 ? &yesterday : &today)), when[i] / 60 % 24, when[i] % 60);
        char *hint = line(what, value);
        const int map = cheat_look(LOOK_WHERE, v.who, i);
        size_t at = 0;
#define ADD(...) (at += (size_t)SDL_snprintf(hint + at, HINT_SIZE - at, __VA_ARGS__), at = SDL_min(at, (size_t)HINT_SIZE - 1))
        if (from)
            ADD("%s", from);
        if (from && to && strcmp(from, to))
            ADD(settings_japanese ? "から%sへ" : " to %s", to);
        if (map > 0)
            ADD(settings_japanese ? "%s%s" : "%s%s", at ? settings_japanese ? "、" : ", " : "", place(map));
        if (at)
            ADD(settings_japanese ? "。" : ". ");
        const char *between = "";
        for (int e = 0; e < 4; e++) {
            const int by = cheat_look((Look)(LOOK_AT + e), v.who, i);
            if (!by)
                continue;
            ADD(settings_japanese ? "%s%s%s" : "%s%s %s", between, SAY(effects[e]), settings_japanese ? by > 0 ? "＋" : "－" : by > 0 ? "+" : "-");
            between = settings_japanese ? "、" : ", ";
        }
    }
    if (!n)
        line(SAY(none), "");
}

static void look(void)
{
    static void (*const views[])(void) = {[NOW] = look_now, [NEEDS] = look_needs, [FEELS] = look_feelings, [FELT] = look_feelings, [MEMORIES] = look_memories};
    lines = 0, one_person = v.view != NOW;
    views[v.view]();
    for (int i = 0; i < INFO_LINES; i++) {
        info_seen[i] = i < lines;
        info[i].choice = (Choice){{info[i].value, info[i].value}, 0};
        info_rows[2 + i] = (Row){LINE, {info[i].label, info[i].label}, {info[i].hint, info[i].hint}, .choices = &info[i].choice, .only = &info_seen[i], .id = INFO + 1 + i};
    }
}

static void refresh(void)
{
    v.defeated = cheat_get(CHEAT_ANGEL, v.uid, 0), v.next = cheat_get(CHEAT_NEXT_ANGEL, 0, 0);
    v.hours = cheat_get(CHEAT_ANGEL_HOURS, 0, 0), v.now_at = cheat_get(CHEAT_EPISODE, 0, 0);
    look();
    v.money = cheat_get(CHEAT_MONEY, v.who, 0);
    v.at = cheat_get(CHEAT_AT, v.who, 0);
    v.level = cheat_get(CHEAT_SKILL, v.who, v.skill);
    v.friendship = cheat_get(CHEAT_FRIENDSHIP, v.who, v.other);
    v.love = cheat_get(CHEAT_LOVE, v.who, v.other);
    v.affection = cheat_get(CHEAT_AFFECTION, v.who, v.other);
    v.known = SDL_clamp(cheat_get(CHEAT_SECRET, v.who, v.secret), 0, 3);
    const int eva = cheat_get(CHEAT_EVA, v.eva, 0);
    v.state = SDL_min(eva, 0), v.health = SDL_max(eva, 0), serving = eva >= 0;
}

static void changed(const Row *r)
{
    switch (r->id) {
    case EVERYTHING: switched(); break;
    case MONEY: cheat_set(CHEAT_MONEY, v.who, 0, v.money); break;
    case AT: cheat_set(CHEAT_AT, v.who, 0, v.at); break;
    case LEVEL: cheat_set(CHEAT_SKILL, v.who, v.skill, v.level); break;
    case FRIENDSHIP: cheat_set(CHEAT_FRIENDSHIP, v.who, v.other, v.friendship); break;
    case LOVE: cheat_set(CHEAT_LOVE, v.who, v.other, v.love); break;
    case AFFECTION: cheat_set(CHEAT_AFFECTION, v.who, v.other, v.affection); break;
    case KNOWN: cheat_set(CHEAT_SECRET, v.who, v.secret, v.known); break;
    case STATE: cheat_set(CHEAT_EVA, v.eva, 0, v.state ? v.state : 100); break;
    case HEALTH: cheat_set(CHEAT_EVA, v.eva, 0, v.health); break;
    case DEFEATED: cheat_set(CHEAT_ANGEL, v.uid, 0, v.defeated); break;
    case NEXT: cheat_set(CHEAT_NEXT_ANGEL, 0, 0, v.next); break;
    case HOURS: cheat_set(CHEAT_ANGEL_HOURS, 0, 0, v.hours); break;
    case NOW_AT: cheat_set(CHEAT_EPISODE, 0, 0, v.now_at); break;
    default: break;
    }
    answer = NULL;
    refresh();
}

static bool deed(Deed what, int a, int b)
{
    static const Text yes = {"Done.", "実行しました。"}, full = {"The bag is full.", "これ以上持てません。"},
        busy = {"Not now. It works in free roam, while you can walk about.", "今はできません。フリーモードで自由に動けるときに使えます。"},
        shut = {"You cannot go there now.", "今はそこへ行けません。"}, absent = {"That is you, or somebody who is not around now.", "今のプレーヤーか、今はいない人です。"};
    if (!cheat_can(what, a)) {
        answer = SAY(*(what < DEED_WAITS ? &full : !cheat_can(DEED_TIME, 0) ? &busy : what == DEED_GO ? &shut : what == DEED_SWITCH ? &absent : &busy));
        return false;
    }
    if (what == DEED_SWITCH) {
        extras_show = (Show){.kind = SHOW_SWITCH, .who = a};
        book_leave();
        return true;
    }
    cheat_do(what, a, b);
    answer = SAY(yes);
    if (what >= DEED_WAITS)
        book_leave();
    refresh();
    return true;
}

static bool done(const Row *r)
{
    const Text sure = {"The running game ends, and what you have not saved is lost. Confirm once more to begin.", "今のゲームは終了し、セーブしていない内容は失われます。もう一度決定すると始めます。"};
    switch (r->id) {
    case DO_REST: return deed(DEED_REST, v.who, 0);
    case DO_ITEM: return deed(DEED_ITEM, v.who, v.item);
    case DO_FILL: return deed(DEED_FILL, v.who, v.item);
    case DO_SECRETS: return deed(DEED_SECRETS, v.who, 0);
    case DO_GO: return deed(DEED_GO, v.room, 0);
    case DO_SKIP: return deed(DEED_TIME, v.skip, 0);
    case DO_PLACES: return deed(DEED_PLACES, 0, 0);
    case DO_DOGMA: return deed(DEED_DOGMA, 0, 0);
    case DO_SCENARIOS: return deed(DEED_SCENARIOS, 0, 0);
    case DO_EVAS: return deed(DEED_NEW_EVAS, 0, 0);
    case DO_WEAPONS: return deed(DEED_NEW_WEAPONS, 0, 0);
    case DO_MENU: return deed(DEED_MENU, 0, 0);
    case DO_CAMERA: return deed(DEED_CAMERA, 0, 0);
    case DO_SWITCH: return deed(DEED_SWITCH, v.successor, 0);
    case DO_SCENARIO:
        if (answer != SAY(sure)) {
            answer = SAY(sure);
            return true;
        }
        extras_show = (Show){.kind = SHOW_SCENARIO, .id = v.scenario, .who = v.hero};
        break;
    case DO_BATTLE:
        extras_show = (Show){SHOW_BATTLE, v.angel & 0xFF, v.angel >> 8, v.player, v.angel == 15 || v.angel == 30 ? 17 : v.episode, v.city, v.evas};
        break;
    default:
        extras_show = (Show){.kind = r->id / SCENES, .id = r->id >> 8 & 0xFF, .more = r->id & 0xFF, .who = cheat_player()};
        break;
    }
    book_leave();
    return true;
}

static const char *note(const Row *r)
{
    static int last;
    static char text[120];
    const Text bag = {"%d of 16 items. Confirm adds one.", "いま%d個、最大１６個です。決定で追加します。"};
    const Text marked = {"Cheats were used in this playthrough. Its achievements are off.", "このデータではチートが使われているため、実績は無効です。"};
    const Text scene = {"Confirm shows it. Your game waits, and comes back afterwards just as it is now.", "決定で再生します。今のゲームは中断し、終わると元のところに戻ります。"};
    const int id = r->id ? r->id : -(int)(r->value ? r->count : 0);
    if (id != last)
        last = id, answer = NULL;
    if (answer)
        return answer;
    if (r->id >= SCENES)
        return SAY(scene);
    if (r->id > INFO)
        return NULL;
    if (r->id == DO_ITEM) {
        snprintf(text, sizeof(text), SAY(bag), cheat_bag(v.who));
        return text;
    }
    return (r->id == WHO || r->id == EARNED || (r->id == EVERYTHING && options.extras)) && cheat_used() ? SAY(marked) : NULL;
}

void extras_open(void)
{
    if (!v.who)
        v.who = cheat_player();
    for (unsigned i = 0; !v.player && i < SDL_arraysize(fighters); i++)
        if (fighters[i].value == v.who)
            v.player = v.who;
    if (!v.player)
        v.player = fighters->value;
    if (v.other == v.who)
        v.other = v.who % CHEAT_PEOPLE + 1;
    if (v.successor == cheat_player())
        v.successor = cheat_player() % CHEAT_PEOPLE + 1;
    developers = options.developers;
    answer = NULL;
    refresh();
    list_achievements();
    add_pages();
    book_open(&book);
}
