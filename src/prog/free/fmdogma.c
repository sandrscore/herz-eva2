#include "common.h"
#include "im.h"
#include "shell.h"
#include "fmmap.h"

/* The Central Dogma: a maze of pictures, where one picks a way at each turn. */
#define WAY(x) ((x) & 0xF)          /* how one gets there */
#define END(n) ((n) << 4)           /* what waits at a dead end */
#define MAP_CITY 0x1F
#define MAP_NERV 0x20

struct Room {
    unsigned short kind;
    short pic;
    struct Room *next[5];
};

/* A secret one can come across. */
struct Secret {
    signed char card;               /* the ID card it takes */
    signed char no;
    signed char level;              /* what one knows of it afterwards */
    int minutes;
};

extern int D_free_01FD558C;                 /* the game stands still */

static const char *pictures[] = {
    "dogma_a1",
    "dogma_a2",
    "dogma_a3",
    "dogma_a4",
    "dogma_a5",
    "dogma_a6",
    "dogma_a7",
    "dogma_a8",
    "dogma_a9",
    "dogma_b1",
    "dogma_b2",
    "dogma_b3",
    "dogma_c1",
    "dogma_d1",
    "dogma_j1",
    "dogma_k1",
};

/* The maze and its texts are at the end. */
extern Room dogma_rooms[];
extern char *dogma_ways[];
extern char *dogma_arrived[];
extern char dogma_locked[], dogma_deadend[], dogma_nerv[], dogma_city[], dogma_magi[], dogma_range[];

/* The player walks in: gives the map where they come out. */
int fmDogmaManualMove(int cid)
{
    int minutes;
    int ignore, archive, map;

    D_free_01FD558C = 0;
    ignore = fcAIStateTrapIgnoreGet(cid);
    fcAIStateTrapIgnore(cid, -1);
    func_free_01F40D00(6);
    archive = func_001509E0("game/dogma.har");
    func_00169BE0(__FUNCTION__, 4, 8);
    func_free_01F46C20();
    map = func_free_01F46428(cid, dogma_rooms, &minutes);
    func_free_01F46C50();
    func_00150A50(archive);
    func_free_01F40DA0(60);
    fcAIStateTrapIgnore(cid, ignore);
    return map;
}

/* The sound of a place. */
int func_free_01F46340(int way)
{
    int se;

    switch (way) {
    case 0:
        se = 0xA03E;
        break;
    case 3:
        se = 0xA03D;
        break;
    case 12:
        se = 0xA043;
        break;
    default:
        return -1;
    }
    return func_0010FBB0(se);
}

/* A locked door opens. */
void func_free_01F463A8(int card)
{
    int se;
    int wait = 0;

    switch (card) {
    case 1:
        se = 0x2040;
        break;
    case 2:
        se = 0x2041;
        wait = 180;
        break;
    case 3:
        se = 0x2042;
        wait = 180;
        break;
    default:
        return;
    }
    func_0010FBB0(se);
    if (wait > 0)
        hhTaskSleep(wait);
}

int func_free_01F46428(int cid, Room *room, int *minutes)
{
    const char *choice[4];
    char text[128];
    Room *prev = NULL;
    int se = -1;
    int i, n, way, card, pic, map;

    *minutes = 0;
    while (1) {
        pic = func_free_01F46AE8(room->pic);
        way = WAY(room->kind);
        if (se != -1)
            func_0010FEE0(se);
        se = func_free_01F46340(way);
        switch (way) {
        case 9:
            card = 1;
            goto door;
        case 10:
            card = 2;
            goto door;
        case 11:
            card = 3;
        door:
            if (func_00166410(cid) >= card) {
                func_0010FBB0(0x203F);
                hhTaskSleep(120);
                func_free_01F46B68(pic);
                func_free_01F463A8(card);
                pic = -1;
                func_001BE248(text, dogma_arrived[way], func_001652F0(func_001663C0(cid)));
                func_00161CF8(0, text);
                break;
            }
            func_00161CF8(0, dogma_locked);
            room = prev;
            prev = NULL;
            goto leave;
        default:
            func_00161CF8(0, dogma_arrived[way]);
            break;
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            if (room->next[i]) {
                n++;
                choice[i] = dogma_ways[WAY(room->next[i]->kind)];
            } else {
                choice[i] = NULL;
            }
        }
        if (n == 0)
            break;
        prev = room;
        room = room->next[func_001615B0(choice)];
        func_0015AB40(10);
    leave:
        func_0010FBB0(0x203C);
        func_free_01F46B68(pic);
        for (i = 0; i < 90; i++)
            hhTaskTrans();
    }
    func_free_01F46B68(pic);
    if (se != -1)
        func_0010FEE0(se);
    switch (room->kind & 0xF0) {
    case END(1):
        func_free_01F46BE0(14, dogma_deadend);
        map = MAP_NERV;
        *minutes = 180;
        break;
    case END(2):
        func_free_01F46BE0(9, dogma_nerv);
        map = MAP_NERV;
        *minutes = 60;
        break;
    case END(3):
        func_free_01F46BE0(15, dogma_city);
        map = MAP_CITY;
        *minutes = 120;
        break;
    case END(4):
        pic = func_free_01F46AE8(12);
        se = func_free_01F46340(12);
        func_00161CF8(0, dogma_magi);
        func_free_01F468D8(cid, 0x36E);
        if (se != -1)
            func_0010FEE0(se);
        func_free_01F46B68(pic);
        map = MAP_NERV;
        *minutes = 120;
        break;
    case END(5):
        pic = func_free_01F46AE8(13);
        func_00161CF8(0, dogma_range);
        func_free_01F468D8(cid, 0x374);
        func_free_01F46B68(pic);
        map = MAP_NERV;
        *minutes = 120;
        break;
    case END(6):
        func_free_01F46C50();
        func_free_01F468B0(0x48);
        map = MAP_NERV;
        break;
    case END(7):
        func_free_01F46C50();
        func_free_01F468B0(0x49);
        map = MAP_NERV;
        break;
    case END(8):
        func_free_01F46C50();
        func_free_01F468B0(0x4A);
        map = MAP_NERV;
        break;
    case END(9):
        func_free_01F46C50();
        func_free_01F468B0(0x4B);
        map = MAP_NERV;
        break;
    case END(10):
        func_free_01F46C50();
        func_free_01F468B0(0x4C);
        map = MAP_NERV;
        break;
    default:
        func_00161CF8(0, "とりあえず終端につきました");
        map = MAP_NERV;
        break;
    }
    return map;
}

/* One of the secrets: a scripted event. */
void func_free_01F468B0(int number)
{
    func_free_01F410A8();
    func_free_01F3E098(number);
}

/* Train here as often as one likes, or go. */
void func_free_01F468D8(int cid, int number)
{
    const char *choice[4];
    char title[48];
    int i;

    for (i = 3; i >= 0; i--)
        choice[i] = NULL;
    func_free_01F3AAF0(number, cid, title);
    choice[0] = title;
    choice[1] = "外に出る";
    while (func_001615B0(choice) == 0) {
        if (func_free_01F46998(cid)) {
            fcIMFlowExec(cid, 0, number);
            func_free_01F3B300();
        }
    }
}

/* Nobody trains with a need that is worse than that. */
int func_free_01F46998(int cid)
{
    static const char *need[] = {
        NULL,
        "そんな事より、\n空腹で倒れそうだ…。",
        "そんな事より、\n喉が渇いて死にそうだ…。",
        "そんな事より、\n眠くて何も考えられない…。",
        "そんな事より、\nトイレの事しか考えられない…。",
        "そんな事より、シャワーでも浴びて\n清潔にならないと…。",
    };
    int order[6];
    int worst, value;
    int n = 1;

    func_001804F8(cid, order);
    if (order[n] == 5)
        n = 2;
    worst = order[n];
    func_001433A8("slot[%d]=%d(%d)\n", 1, order[1], func_00180300(cid, order[1]));
    func_001433A8("slot[%d]=%d(%d)\n", 2, order[2], func_00180300(cid, order[2]));
    func_001433A8("slot[%d]=%d(%d)\n", 3, order[3], func_00180300(cid, order[3]));
    func_001433A8("slot[%d]=%d(%d)\n", 4, order[4], func_00180300(cid, order[4]));
    func_001433A8("slot[%d]=%d(%d)\n", 5, order[5], func_00180300(cid, order[5]));
    value = func_00180300(cid, worst);
    func_001433A8("satis[%d] = %d\n", worst, value);
    if (value < 30) {
        func_00161CF8(0, need[worst]);
        return 0;
    }
    return 1;
}

/* A picture fades in, and out. */
int func_free_01F46AE8(int no)
{
    int spr = func_0014B898(pictures[no], 0, 0x24, 0x64);
    int v;

    func_0014B410(spr);
    for (v = 0; v <= 0x80; v += 8) {
        func_0014B6C8(spr, v);
        hhTaskTrans();
    }
    return spr;
}

void func_free_01F46B68(int spr)
{
    int v;

    if (spr == -1)
        return;
    for (v = 0x80; v > 0; v -= 8) {
        func_0014B6C8(spr, v);
        hhTaskTrans();
    }
    func_0014B988(spr);
}

void func_free_01F46BE0(int no, const char *text)
{
    int spr = func_free_01F46AE8(no);

    func_00161CF8(0, text);
    func_free_01F46B68(spr);
}

void func_free_01F46C20(void)
{
    func_free_01F3B300();
    func_free_01F74830();
    D_free_01FD558C = 1;
}

void func_free_01F46C50(void)
{
    if (D_free_01FD558C) {
        func_free_01F748D0();
        func_free_01F3B318();
        D_free_01FD558C = 0;
    }
}

/* Can a person come across it now? */
int func_free_01F46C90(int cid, Secret *s)
{
    if (func_00166410(cid) < s->card)
        return 0;
    return func_00167140(cid, s->no) == s->level - 1;
}

void func_free_01F46CF0(int cid, Secret *s)
{
    func_00167170(cid, s->no, s->level);
}

/* Another goes in: what they find, and where they come out. */
int func_free_01F46D10(int cid)
{
    Secret secrets[5] = {
        { 1, 1, 2, 240 },
        { 2, 0x13, 3, 240 },
        { 2, 0x10, 2, 240 },
        { 3, 0x17, 1, 240 },
        { 3, 0x18, 2, 240 },
    };
    int i;

    func_001433A8("%sがセントラルドグマに侵入\n", func_001697A8(cid));
    if (func_0010CC00(3) == 0) {
        func_001433A8("全体マップに到達\n");
        return func_free_01F46F08(cid, MAP_CITY, 120);
    }
    for (i = 0; i < 5; i++) {
        if (func_free_01F46C90(cid, &secrets[i]) && func_0010CC00(6) == 0) {
            func_001433A8("謎%dに到達\n", i + 1);
            func_free_01F46CF0(cid, &secrets[i]);
            return func_free_01F46F08(cid, MAP_NERV, secrets[i].minutes);
        }
    }
    if (func_00166410(cid) > 0 && func_0010CC00(4)) {
        func_001433A8("戦闘技能の訓練に到達\n");
        func_free_01F1C010(cid);
        return func_free_01F46F08(cid, MAP_NERV, 120);
    }
    if (func_00166410(cid) >= 2 && func_0010CC00(2)) {
        func_001433A8("ＭＡＧＩ端末に到達\n");
        func_free_01F1BB00(cid);
        return func_free_01F46F08(cid, MAP_NERV, 120);
    }
    func_001433A8("セントラルドグマで何も起きなかった\n");
    return func_free_01F46F08(cid, MAP_NERV, 120);
}

int func_free_01F46F08(int cid, int map, int minutes)
{
    GeomEnv *env;

    fmAutoMoveInit(cid);
    env = func_free_01F30240(cid, "DogmaAutomoveNextmapSet");
    env->until = func_0015ABD0() + minutes;
    return env->move.plan.map = map;
}

void fmDogmaAutomoveUpdate(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int map = func_free_01F4D128(cid);

    if (env->move.plan.map == 0) {
        func_001433A8("セントラルドグマ脱出！？(%d)\n", env->move.plan.map);
        return fmAutoMoveDone(cid, 0);
    }
    if (func_0015ABD0() >= env->until) {
        func_001433A8("セントラルドグマ脱出\n");
        fmAutoMoveDone(cid, 0);
    }
}

int func_free_01F47020(void)
{
    return 0;
}

int func_free_01F47028(void)
{
    return 0;
}

/* Where each way leads: the first number is how one gets there, the second the picture. */
Room dogma_rooms[65] = {
    { 0, 0, { &dogma_rooms[1], &dogma_rooms[2] } },
    { 1, 1, { &dogma_rooms[3], &dogma_rooms[4] } },
    { 2, 2, { &dogma_rooms[5], &dogma_rooms[6], &dogma_rooms[7] } },
    { 10, 10, { &dogma_rooms[8], &dogma_rooms[9], &dogma_rooms[10], &dogma_rooms[11] } },
    { 8, 8, { &dogma_rooms[12], &dogma_rooms[13] } },
    { 3, 3, { &dogma_rooms[14], &dogma_rooms[15] } },
    { 8 | END(1), 8, { NULL } },
    { 9 | END(5), 9, { NULL } },
    { 4 | END(2), 4, { NULL } },
    { 5 | END(4), 5, { NULL } },
    { 6, 6, { &dogma_rooms[16] } },
    { 7, 7, { &dogma_rooms[17] } },
    { 0, 0, { &dogma_rooms[18] } },
    { 9, 9, { &dogma_rooms[19], &dogma_rooms[20] } },
    { 10, 10, { &dogma_rooms[21] } },
    { 1, 1, { &dogma_rooms[22], &dogma_rooms[23] } },
    { 2, 2, { &dogma_rooms[24], &dogma_rooms[25], &dogma_rooms[26] } },
    { 3 | END(3), 3, { NULL } },
    { 4 | END(1), 4, { NULL } },
    { 5, 5, { &dogma_rooms[27] } },
    { 6, 6, { &dogma_rooms[28], &dogma_rooms[29] } },
    { 7, 7, { &dogma_rooms[30] } },
    { 8, 8, { &dogma_rooms[31] } },
    { 9, 9, { &dogma_rooms[32], &dogma_rooms[33], &dogma_rooms[34] } },
    { 0 | END(2), 0, { NULL } },
    { 1, 1, { &dogma_rooms[35], &dogma_rooms[36] } },
    { 2, 2, { &dogma_rooms[37], &dogma_rooms[38] } },
    { 3 | END(3), 3, { NULL } },
    { 8 | END(1), 3, { NULL } },
    { 11 | END(7), 11, { NULL } },
    { 4 | END(9), 4, { NULL } },
    { 5 | END(2), 5, { NULL } },
    { 6, 6, { &dogma_rooms[39], &dogma_rooms[40] } },
    { 7 | END(3), 7, { NULL } },
    { 0 | END(1), 0, { NULL } },
    { 10 | END(2), 10, { NULL } },
    { 11, 11, { &dogma_rooms[41], &dogma_rooms[42], &dogma_rooms[43] } },
    { 1 | END(3), 1, { NULL } },
    { 2, 2, { &dogma_rooms[44] } },
    { 10, 10, { &dogma_rooms[45] } },
    { 8, 8, { &dogma_rooms[46], &dogma_rooms[47] } },
    { 3, 3, { &dogma_rooms[48], &dogma_rooms[49] } },
    { 4, 4, { &dogma_rooms[50], &dogma_rooms[51] } },
    { 5 | END(1), 5, { NULL } },
    { 6 | END(2), 6, { NULL } },
    { 7, 7, { &dogma_rooms[52], &dogma_rooms[53], &dogma_rooms[54] } },
    { 0 | END(3), 0, { NULL } },
    { 1, 1, { &dogma_rooms[55], &dogma_rooms[56] } },
    { 2, 2, { &dogma_rooms[57] } },
    { 3 | END(8), 3, { NULL } },
    { 4 | END(1), 4, { NULL } },
    { 5 | END(2), 5, { NULL } },
    { 6 | END(3), 6, { NULL } },
    { 7, 7, { &dogma_rooms[58] } },
    { 0 | END(1), 0, { NULL } },
    { 1 | END(6), 1, { NULL } },
    { 2 | END(2), 2, { NULL } },
    { 3, 3, { &dogma_rooms[59], &dogma_rooms[60] } },
    { 4, 4, { &dogma_rooms[61], &dogma_rooms[62] } },
    { 10 | END(3), 10, { NULL } },
    { 8 | END(1), 8, { NULL } },
    { 9 | END(2), 9, { NULL } },
    { 8, 8, { &dogma_rooms[63] } },
    { 5, 5, { &dogma_rooms[64] } },
    { 6 | END(10), 6, { NULL } },
};

static char way0[] = "通路に沿って進む";
static char way1[] = "地下方向へ進む";
static char way2[] = "空気の流れて\nくる方向へ進む";
static char way3[] = "機械音がする\n方向へ進む";
static char way4[] = "次の角を\n左に曲がる";
static char way5[] = "次の角を\n右に曲がる";
static char way6[] = "梯子を登る";
static char way7[] = "梯子を降りる";
static char way8[] = "扉を無視して進む";
static char way9[] = "セキュリティー扉\nを開ける";
static char way10[] = "第二級警戒扉を\n開ける";
static char way11[] = "第一級警戒扉を\n開ける";
char *dogma_ways[] = {
    way0, way1, way2, way3, way4, way5, way6, way7, way8, way9, way10, way11
};

static char arrived0[] = "奥へと通路が伸びている。\n通路の脇には巨大なダクトが\n並行して設置してある…。";
static char arrived1[] = "通路の傾斜が弱くなってきた。\n照明が弱く、足元の配線に\n足を取られそうだ…。";
static char arrived2[] = "だんだん空気が冷たくなってきた。\n通路は幅が広くなってゆく…。";
static char arrived3[] = "照明の明るい回廊へと抜けた。\n天井も高く、機材運搬の\nリフトが移動している…。";
static char arrived4[] = "通路を左折した先の、狭いハッチを\nくぐると、ネズミが足元を走り\n抜けていった…。";
static char arrived5[] = "通路を右折すると、通路は瓦礫に\n覆われていた。\n瓦礫を避けて先へと進む…。";
static char arrived6[] = "さほど長くも無い梯子を登ると\nハッチをあけ、別区画に移動した。\n周囲を確認し、ハッチを閉める…。";
static char arrived7[] = "長い梯子を降りきると、そこは\n巨大な暗い空間であった。\nぐるり見渡し、行く先を探す…。";
static char arrived8[] = "脇にあった扉を無視して進むと、\n天井が低い通路に出くわした。\nしばらく中腰で先へと歩を進めた。";
static char arrived9[] = "%sを差し込むと、\n軽い機械音が響き、扉のロックが\n外れた…。";
static char arrived10[] = "%sを差し込むと、\n認証に時間がかかったものの、\n無事ロックが外れ、扉が開いた…。";
static char arrived11[] = "ゼーレの刻印があるカードリーダー\nに%sを通した。\n静かに巨大な扉が開いていく…。";
char *dogma_arrived[] = {
    arrived0, arrived1, arrived2, arrived3, arrived4, arrived5, arrived6, arrived7, arrived8, arrived9, arrived10, arrived11
};

char dogma_locked[] = "駄目だ、今所有するＩＤカードでは\nこの扉のロックは解除できない…。";
char dogma_deadend[] = "行き止まりだ、引き返そう。";
char dogma_nerv[] = "あれ、こんなとこに出た。";
char dogma_city[] = "ありゃ、外に出ちゃった。";
char dogma_magi[] = "行き止まりの空間には、複雑な配線が\nむき出しになっており、ＭＡＧＩへの\n直接端末も含まれているようだ…。";
char dogma_range[] = "空間が開けると、そこには\n廃棄された射撃場がある…。\n実銃と実弾も完備されてるが…。";
