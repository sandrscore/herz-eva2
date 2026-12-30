/* The Extras page (extras.h). What it does to the game is in cheats.c. */
#include "extras.h"
#include "options.h"
#include "pages.h"
#include <stdio.h>

Show extras_show;
int extras_clock;
static bool developers, serving;                /* serving: the chosen Eva is there */
static struct {
    int who, money, at, skill, level, other, friendship, love, affection, item, secret, known, room, skip, eva, state, health;
    int angel, episode, player, evas, city;
} v = {.other = 2, .skill = 1, .item = 1, .secret = 1, .room = 1, .skip = 60, .eva = 2, .angel = 6, .episode = 1, .evas = 0xE, .city = 100};
static const char *answer;                      /* to what was done last, in place of the hint */

enum { WHO = 1, MONEY, AT, SKILL, LEVEL, OTHER, FRIENDSHIP, LOVE, AFFECTION, SECRET, KNOWN, EVA, STATE, HEALTH,
       DO_REST, DO_ITEM, DO_FILL, DO_SECRETS, DO_GO, DO_SKIP, DO_PLACES, DO_DOGMA, DO_SCENARIOS, DO_EVAS, DO_WEAPONS, DO_MENU, DO_BATTLE, SCENES = 0x10000 };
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
    {ACTION, {"All scenarios", "全シナリオ"}, {"On the title screen, once you have saved this game.", "セーブすると、タイトル画面で選べるようになります。"}, VERB("UNLOCK", "解放"), .id = DO_SCENARIOS},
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
static const Tab tabs[] = {
    {{"PEOPLE", "人物"}, ROWS(person_rows)}, {{"FEELINGS", "気持ち"}, ROWS(feeling_rows)}, {{"ITEMS", "持ち物"}, ROWS(item_rows)}, {{"WORLD", "世界"}, ROWS(world_rows)},
    {{"RULES", "ルール"}, ROWS(battle_rows), .list = true}, {{"EVAS", "エヴァ"}, ROWS(eva_rows)}, {{"BATTLE", "戦闘"}, ROWS(fight_rows)},
    {{"EVENTS", "イベント"}, ROWS(event_rows), .list = true}, {{"SCENES", "シーン"}, ROWS(scene_rows), true},
};

static void refresh(void)
{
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
    case MONEY: cheat_set(CHEAT_MONEY, v.who, 0, v.money); break;
    case AT: cheat_set(CHEAT_AT, v.who, 0, v.at); break;
    case LEVEL: cheat_set(CHEAT_SKILL, v.who, v.skill, v.level); break;
    case FRIENDSHIP: cheat_set(CHEAT_FRIENDSHIP, v.who, v.other, v.friendship); break;
    case LOVE: cheat_set(CHEAT_LOVE, v.who, v.other, v.love); break;
    case AFFECTION: cheat_set(CHEAT_AFFECTION, v.who, v.other, v.affection); break;
    case KNOWN: cheat_set(CHEAT_SECRET, v.who, v.secret, v.known); break;
    case STATE: cheat_set(CHEAT_EVA, v.eva, 0, v.state ? v.state : 100); break;
    case HEALTH: cheat_set(CHEAT_EVA, v.eva, 0, v.health); break;
    default: break;
    }
    answer = NULL;
    refresh();
}

static bool deed(Deed what, int a, int b)
{
    static const Text yes = {"Done.", "実行しました。"}, full = {"The bag is full.", "これ以上持てません。"},
        busy = {"Not now. It works in free roam, while you can walk about.", "今はできません。フリーモードで自由に動けるときに使えます。"},
        shut = {"You cannot go there now.", "今はそこへ行けません。"};
    if (!cheat_can(what, a)) {
        answer = SAY(*(what < DEED_WAITS ? &full : what == DEED_GO && cheat_can(DEED_TIME, 0) ? &shut : &busy));
        return false;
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
    const Text marked = {"Cheats were used in this playthrough. Its saves are marked.", "このデータではチートが使われています。セーブにも記録されます。"};
    const Text scene = {"Confirm shows it. Your game waits, and comes back afterwards just as it is now.", "決定で再生します。今のゲームは中断し、終わると元のところに戻ります。"};
    const int id = r->id ? r->id : -(int)(r->value ? r->count : 0);
    if (id != last)
        last = id, answer = NULL;
    if (answer)
        return answer;
    if (r->id >= SCENES)
        return SAY(scene);
    if (r->id == DO_ITEM) {
        snprintf(text, sizeof(text), SAY(bag), cheat_bag(v.who));
        return text;
    }
    return r->id == WHO && cheat_used() ? SAY(marked) : NULL;
}

void extras_open(void)
{
    static const Book book = {"エクストラ", "EXTRAS", tabs, SDL_arraysize(tabs), 562, changed, done, note};
    if (!v.who)
        v.who = cheat_player();
    for (unsigned i = 0; !v.player && i < SDL_arraysize(fighters); i++)
        if (fighters[i].value == v.who)
            v.player = v.who;
    if (!v.player)
        v.player = fighters->value;
    if (v.other == v.who)
        v.other = v.who % CHEAT_PEOPLE + 1;
    developers = options.developers;
    answer = NULL;
    refresh();
    book_open(&book);
}
