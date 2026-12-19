#include "common.h"
#include "im.h"

/* Developer menus: the position display, face and event tests ("../im/test.c"). */

#define PLAYER func_00159D20()

typedef struct TestWork {
    int number;                             /* event to run */
    int who[3];
    HHObject *task;                         /* +0x10 */
    HHObject *text;                         /* +0x14 */
    HHObject *box;                          /* +0x18 */
} TestWork;

typedef struct NavRect {
    char pad0[8];
    short x0, y0, x1, y1;                   /* +0x08 1/100 units */
} NavRect;

extern int D_free_01FB6000;                         /* hundred last picked */
extern int D_free_01FB6004;
extern TestWork D_free_01FB6008;

extern int func_free_01F41450(int map, float *pos);
extern void func_free_01F4D1E8(int cid, float *pos);
extern int func_free_01F70138(int map, int cid, int no, NavRect **r, int n);

const char *D_free_01F7A900[20] = {
    "", "シンジ　", "アスカ　", "レイ　　", "ミサト　", "ゲンドウ", "冬月　　", "リツコ　",
    "マヤ　　", "日向　　", "青葉　　", "加持　　", "ヒカリ　", "トウジ　", "ケンスケ", "カヲル　",
    "ペンペン", "ネルフ男", "ネルフ女", "コンビニ",
};
const char *D_free_01F7A950[20] = {
    "", "（通常）", "（怒り）", "（悲しみ）", "（笑い）", "（真剣）", "（発情）", "（困惑）",
    "（驚き）", "（不機嫌）", "（特殊Ａ）", "（特殊Ｂ）", "（特殊Ｃ）", "（特殊Ｄ）", "（特殊Ｅ）",
    "（特殊Ｆ）", "（特殊Ｇ）", "（特殊Ｈ）", "（特殊Ｉ）",
};
/* Faces each person has. */
int D_free_01F7A9A0[20] = {0, 11, 14, 12, 9, 9, 9, 18, 9, 9, 9, 9, 9, 11, 9, 11, 9, 1, 1, 1};
short D_free_01F7A9F0[4] = {0, 0, 188, 36};
/* Pad directions for +x, -x, -z and +z, by quarter turn of the camera. */
int D_free_01F7A9F8[4][4] = {
    {0x8000, 0x2000, 0x4000, 0x1000},
    {0x1000, 0x4000, 0x8000, 0x2000},
    {0x2000, 0x8000, 0x1000, 0x4000},
    {0x4000, 0x1000, 0x2000, 0x8000},
};

static inline int ang2deg(int a)
{
    return (a & 0xFFFF) * 360 / 65536;
}

static inline int rad2ang(float a)
{
    return (int)(a * 32768.0f / PI) & 0xFFFF;
}

static inline float deg2rad(int a)
{
    return (float)a * PI / 180.0f;
}

void func_free_01F00688(HHObject *self, void *work)
{
    float pos[4];
    char buf[256];
    int rot, hit;

    rot = ang2deg(func_free_01F4D228(PLAYER));
    func_free_01F4D1E8(PLAYER, pos);
    hit = func_free_01F41450(func_free_01F4D128(PLAYER), pos);
    func_001BE248(buf, "POS:[%5.2f,%5.2f,%5.2f]\nROT:[%3d]       HIT:[%d]", pos[0], pos[1], pos[2], rot, hit);
    hhTextCls(D_free_01FB6008.text);
    hhTextPrintf(D_free_01FB6008.text, buf);
}

static __inline__ void im_test_pos(HHObject *obj, float x, float y)
{
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->flags |= 0x440000;
}

void func_free_01F007A0(void)
{
    if (D_001D3910 & 0x20) {
        D_free_01FB6008.text = func_00132968(func_00113968(), 30, 22, 30);
        func_00132BC8(D_free_01FB6008.text, -1);
        func_001213D8(D_free_01FB6008.text, 1);
        im_test_pos(D_free_01FB6008.text, 16.0f, 16.0f);
        D_free_01FB6008.box = hhPrimCreate(31);
        func_0012B7A0(D_free_01FB6008.box);
        hhPrimAddFRect(D_free_01FB6008.box, D_free_01F7A9F0, 0x50202020);
        func_0012B4A8(D_free_01FB6008.box);
        func_001213D8(D_free_01FB6008.box, 1);
        im_test_pos(D_free_01FB6008.box, 14.0f, 14.0f);
        D_free_01FB6008.task = func_001171F8(func_free_01F00688, NULL, NULL);
    }
}

void func_free_01F008B0(void)
{
    if (D_001D3910 & 0x20) {
        func_001172A0(D_free_01FB6008.task);
        hhObjectDestroy(D_free_01FB6008.text);
        hhObjectDestroy(D_free_01FB6008.box);
    }
}

int func_free_01F00908(int start)
{
    int sno = func_0014DAB0(40, 40, 10, 8, -1);
    int i;

    for (i = 1; i < 20; i++)
        func_0014DCB0(sno, D_free_01F7A900[i]);
    start = func_0014DDF8(sno, start);
    func_0014DC50(sno);
    return start;
}

int func_free_01F009A8(int who, int start)
{
    int sno = func_0014DAB0(48, 48, 10, 9, -1);
    int i;

    for (i = 1; i <= D_free_01F7A9A0[who + 1]; i++)
        func_0014DD50(sno, "%s%s\n", D_free_01F7A900[who + 1], D_free_01F7A950[i]);
    start = func_0014DDF8(sno, start);
    func_0014DC50(sno);
    return start;
}

/* Face plates: pick a person and a face, change the size, blink and talk. */
void func_free_01F00AB8(void)
{
    Im im;
    int who = 0, expr, size, redraw;

    func_001BD148(&im, 0, sizeof(im));
    im.pas = PLAYER;
    im.face.slot = -1;
    im.number = 2;
    im.face.chara = 0;
    im.face.expr = 0;
    im.face.ofs = 0;
    while ((who = func_free_01F00908(who)) != -1) {
        expr = 0;
        size = 1;
        while ((expr = func_free_01F009A8(who, expr)) != -1) {
            im.face.chara = who + 1;
            im.face.expr = expr + 1;
            redraw = 1;
            im.face.size = size + 1;
            do {
                hhTaskTrans();
                if (D_00215804 & 0x4000 && size > 0) {
                    size--;
                    redraw = 1;
                }
                if (D_00215804 & 0x1000 && size < 2) {
                    size++;
                    redraw = 1;
                }
                if (D_00215808 & 4)
                    func_00162EC8(im.face.slot);
                else
                    func_00162E98(im.face.slot);
                if (D_00215808 & 8)
                    func_00162F68(im.face.slot);
                else
                    func_00162F38(im.face.slot);
                if (D_00215804 & 0x60)
                    goto next;
                if (redraw == 1) {
                    func_free_01F01FB0(&im, size + 1);
                    redraw = 0;
                    func_00162F68(im.face.slot);
                    func_00168E20(&im, im.face.chara, im.face.expr);
                    func_00162F38(im.face.slot);
                }
            } while (1);
next:;
        }
    }
    func_free_01F01F80(&im);
}

/* Pick an event number: the hundred, then the event. */
int func_free_01F00CA0(int kind)
{
    int list[100];
    char name[0x30];
    char text[0x30];
    int n = func_00168FE8(kind);
    int sno, i, from, to, count;

    for (;;) {
        sno = func_0014DAB0(0x4000, 0x4000, 9, 10, -1);
        for (i = 0; i < 10; i++)
            func_0014DD50(sno, "IM-%04d 〜 IM-%04d", i * 100, i * 100 + 99);
        D_free_01FB6000 = func_0014DDF8(sno, D_free_01FB6000);
        func_0014DC50(sno);
        if (D_free_01FB6000 < 0)
            return -1;
        from = D_free_01FB6000 * 100;
        to = MIN(n, from + 100);
        sno = func_0014DAB0(0x4000, 0x4000, 16, 10, -1);
        count = 0;
        for (i = from; i < to; i++) {
            if (func_00169000(i, 0)) {
                func_free_01F3AB68(i, text);
                func_001BED68(name, text, 33);
                name[32] = 0;
                func_0014DCB0(sno, name);
                list[count++] = i;
            }
        }
        D_free_01FB6004 = func_0014DDF8(sno, 0);
        func_0014DC50(sno);
        if (D_free_01FB6004 >= 0)
            return list[D_free_01FB6004];
    }
}

/* Pick someone in the same place as the player. */
int func_free_01F00E68(void)
{
    int list[CP_MAX];
    int player = PLAYER;
    int sno = func_0014DAB0(0x4000, 0x4000, 6, 5, -1);
    int i, sel, count = 0;

    for (i = 1; i < CP_MAX; i++) {
        if (i != player && (unsigned)(func_00159588(player, i) - 1) < 3) {
            list[count++] = i;
            func_0014DCB0(sno, D_free_01F7A900[i]);
        }
    }
    sel = func_0014DDF8(sno, 0);
    func_0014DC50(sno);
    if (sel >= 0)
        return list[sel];
    return -1;
}

int func_free_01F00F58(void)
{
    int sno = func_0014DAB0(0x4000, 0x4000, 3, 3, -1);
    int sel;

    func_0014DCB0(sno, "能動者");
    func_0014DCB0(sno, "受動者");
    func_0014DCB0(sno, "乱入者");
    sel = func_0014DDF8(sno, 0);
    func_0014DC50(sno);
    return sel;
}

int func_free_01F00FE8(void)
{
    int player = PLAYER;
    int i;

    for (i = 1; i < CP_MAX; i++)
        if (i != player && (unsigned)(func_00159588(player, i) - 1) < 3)
            return 1;
    return 0;
}

int func_free_01F01050(int start, int number, int *who)
{
    int sno = func_0014DAB0(0x4000, 0x4000, 8, 5, -1);

    func_0014DD50(sno, "IM-%04d", number);
    func_0014DD50(sno, "能動者：%s", D_free_01F7A900[who[0]]);
    func_0014DD50(sno, "受動者：%s", D_free_01F7A900[who[1]]);
    func_0014DD50(sno, "乱入者：%s", D_free_01F7A900[who[2]]);
    func_0014DD50(sno, "　＝　実行　＝　");
    start = func_0014DDF8(sno, start);
    func_0014DC50(sno);
    return start;
}

/* The player's part in the event. */
int func_free_01F01158(int *who)
{
    if (who[0] == PLAYER)
        return 1;
    if (who[1] == PLAYER)
        return 2;
    if (who[2] == PLAYER)
        return 4;
    return 0;
}

/* The player's partner. */
int func_free_01F011B8(int *who)
{
    if (who[0] == PLAYER)
        return who[1];
    if (who[1] == PLAYER)
        return who[0];
    if (who[2] == PLAYER)
        return who[0];
    return 0;
}

int func_free_01F01220(int start)
{
    int sno = func_0014DAB0(0x4000, 0x4000, 6, 8, -1);
    int i;

    func_0014E6B0(sno, 2);
    func_0014DCB0(sno, "該当なし");
    for (i = 1; i < CP_MAX; i++)
        func_0014DCB0(sno, D_free_01F7A900[i]);
    start = func_0014DDF8(sno, start);
    func_0014DC50(sno);
    return start;
}

/* Put a person on free ground inside an area of the player's map. */
void func_free_01F012D8(int cid, int no)
{
    float pos[4];
    NavRect *r;
    int map = func_free_01F4D128(PLAYER);
    int x, y;

    if (func_free_01F70138(map, cid, no, &r, 1) > 0) {
        pos[0] = (r->x0 + r->x1) * 0.005f;
        pos[1] = 0.0f;
        pos[2] = (r->y0 + r->y1) * 0.005f;
        if (func_free_01F41450(map, pos) == 0) {
            func_free_01F4BB70(cid, pos);
            return;
        }
        for (x = r->x0; x < r->x1; x++) {
            for (y = r->y0; y < r->y1; y++) {
                pos[0] = x / 100.0f;
                pos[1] = 0.0f;
                pos[2] = y / 100.0f;
                if (func_free_01F41450(map, pos) == 0) {
                    func_free_01F4BB70(cid, pos);
                    return;
                }
            }
        }
    }
    func_001051D0("../im/test.c", 606, "0");
}

void func_free_01F01480(void)
{
    int sel = 0, who;

    func_free_01F755D0(0);
    func_00110AC8(0x40, 10);
    while ((sel = func_free_01F01050(sel, D_free_01FB6008.number, D_free_01FB6008.who)) >= 0) {
        switch (sel) {
        case 0:
            D_free_01FB6008.number = func_0014F9D8(0x4000, 0x4000, D_free_01FB6008.number, 0, 999, 3, NULL, NULL);
            if (D_free_01FB6008.number < 0)
                D_free_01FB6008.number = 0;
            break;
        case 1:
            who = func_free_01F01220(D_free_01FB6008.who[0]);
            D_free_01FB6008.who[0] = who < 0 ? 0 : who;
            break;
        case 2:
            who = func_free_01F01220(D_free_01FB6008.who[1]);
            D_free_01FB6008.who[1] = who < 0 ? 0 : who;
            break;
        case 3:
            who = func_free_01F01220(D_free_01FB6008.who[2]);
            D_free_01FB6008.who[2] = who < 0 ? 0 : who;
            break;
        case 4: {
            Im im;

            im.kind = func_free_01F01158(D_free_01FB6008.who);
            im.number = D_free_01FB6008.number;
            im.act = D_free_01FB6008.who[0];
            im.pas = D_free_01FB6008.who[1];
            im.trd = D_free_01FB6008.who[2];
            im.face.expr = 0;
            im.face.chara = func_free_01F011B8(D_free_01FB6008.who);
            im.face.slot = -1;
            im.face.size = 1;
            func_00168950(&im);
            imInit(&im);
            func_001689A8(&im);
            imExit(&im);
            func_00168978(&im);
            break;
        }
        }
    }
    func_00110AC8(0x7F, 10);
    func_free_01F755D0(1);
}

/* Pad directions by the camera's angle around the player. */
int *func_free_01F01640(int rx, int ry, int dist)
{
    float eye[4], pos[4];

    float d;

    func_free_01F4D1E8(PLAYER, pos);
    d = dist / 100.0f;
    eye[0] = pos[0] + dist / 100.0f * func_001B51E8(deg2rad(rx)) * cosf(deg2rad(ry));
    eye[2] = pos[2] + d * cosf(deg2rad(rx)) * cosf(deg2rad(ry));
    return D_free_01F7A9F8[(ang2deg(rad2ang(func_001B5378(pos[0] - eye[0], pos[2] - eye[2]))) + 45) / 90];
}

void func_free_01F017F0(int rx, int ry, int dist)
{
    float eye[4], pos[4];
    int rot[3];

    float d;

    func_free_01F4D1E8(PLAYER, pos);
    d = dist / 100.0f;
    eye[0] = pos[0] + dist / 100.0f * func_001B51E8(deg2rad(rx)) * cosf(deg2rad(ry));
    eye[1] = pos[1] + d * func_001B51E8(deg2rad(ry)) + 1.2f;
    eye[2] = pos[2] + dist / 100.0f * cosf(deg2rad(rx)) * cosf(deg2rad(ry));
    rot[0] = ry * 182;
    rot[1] = rad2ang(func_001B5378(pos[0] - eye[0], pos[2] - eye[2]));
    rot[2] = 0;
    func_free_01F5A6B8(eye, rot);
}

/* Free camera; with circle held the pad moves the player. */
void func_free_01F01990(void)
{
    int dist = 200, rx = 0, ry = 0;

    for (;;) {
        hhTaskTrans();
        if (D_00215808 & 8) {
            float pos[4];
            int *dir;

            func_free_01F4D1E8(PLAYER, pos);
            dir = func_free_01F01640(rx, ry, dist);
            if (D_00215808 & dir[0])
                pos[0] += 0.002f;
            if (D_00215808 & dir[1])
                pos[0] -= 0.002f;
            if (D_00215808 & dir[2])
                pos[2] -= 0.002f;
            if (D_00215808 & dir[3])
                pos[2] += 0.002f;
            func_free_01F4BB70(PLAYER, pos);
        } else {
            if (D_00215808 & 0x8000)
                rx--;
            if (D_00215808 & 0x2000)
                rx++;
            if (D_00215808 & 0x1000)
                if (ry < 89)
                    ry++;
            if (D_00215808 & 0x4000)
                if (ry > 0)
                    ry--;
            if (D_00215808 & 1)
                if (dist > 100)
                    dist--;
            if (D_00215808 & 2)
                if (dist < 300)
                    dist++;
            if (D_00215804 & 0x40)
                return;
        }
        func_free_01F017F0(rx, ry, dist);
    }
}

void func_free_01F01B40(Im *im)
{
    if (D_001D3910 & 0x20 && im->kind)
        func_free_01F01990();
}

void func_free_01F01B80(void)
{
    Im im;
    int who = 0;

    while ((who = func_free_01F00908(who)) >= 0) {
        im.act = who + 1;
        im.pas = PLAYER;
        im.number = 53;
        im.kind = 1;
        imEffect(&im);
        im.number = 78;
        imEffect(&im);
    }
}

/* Keep the event running until circle is pressed. */
void func_free_01F01C08(Im *im)
{
    if (D_001D3910 & 0x20 && im->kind) {
        func_free_01F30CB8(im->act, 0);
        func_free_01F30CB8(im->pas, 0);
        func_free_01F30CB8(im->trd, 0);
        for (;;) {
            hhTaskTrans();
            if (D_00215804 & 0x20)
                break;
            if (D_001D3A38 % 60 == 0)
                func_free_01F3B170(im, 11);
        }
        func_free_01F30CB8(im->act, -1);
        func_free_01F30CB8(im->pas, -1);
        func_free_01F30CB8(im->trd, -1);
    }
}
