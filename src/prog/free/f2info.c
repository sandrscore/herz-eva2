#include "common.h"
#include "fmmap.h"
#include "f2info.h"

extern int D_free_01FE9F30;
extern ModelSet *D_free_01FEA098;

extern Basket D_free_01FE9F58[];

int func_free_01F76F80(int index)
{
    return index + 1;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F76F88);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77028);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77080);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F770A0);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77288);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77300);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77398);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77418);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77490);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77580);

void func_free_01F77690(int win)
{
    int frame;
    for (frame = 1; frame <= 8; frame++) {
        func_0014CC58(win, frame * 16);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F776E8(int win)
{
    int frame, fade = 96;
    for (frame = 3; frame >= 0; frame--, fade -= 32) {
        func_0014CC58(win, fade);
        hhTaskTrans();
    }
    hhTaskTrans();
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77748);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77868);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77908);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F779C0);

int func_free_01F77A08(int cid, int slot)
{
    if (func_00166838(cid, slot) == 11 && func_00168090(cid))
        return 0;
    return 1;
}

const char *func_free_01F77A50(int cid, int slot)
{
    int item = func_00166838(cid, slot);
    if (cid == 3 && item == 62)
        return "なんだか大切なものと感じた。";
    if (func_00168090(cid) && item == 11)
        return "未成年は飲酒禁止です。\nお酒は二十歳になってから。";
    return NULL;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77AD0);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77B28);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77D20);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77DD8);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77E80);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77F38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2info", D_free_01FB57A8);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F77FF0);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78088);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78210);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78320);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78440);

void func_free_01F784B8(void)
{
    D_free_01FE9F30 = func_00159D20();
    func_001063F8(9);
    func_free_01F77B28();
    func_free_01F77E80();
    func_free_01F78440();
    func_free_01F77F38();
    func_free_01F77DD8();
    func_001063F8(0);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78510);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F786F8);

void func_free_01F78828(void)
{
    func_free_01F4AF28();
    func_free_01F747F0();
    func_free_01F786F8();
    func_free_01F747C0();
    func_free_01F4AF58();
}

#ifdef NON_MATCHING /* The compiler decrements the pointer before the store. */
void func_free_01F78860(int cid)
{
    Basket *basket = func_free_01F78B88(cid);
    unsigned char *end = basket->items + 16;
    int i;
    basket->count = 0;
    for (i = 15; i >= 0; i--)
        *--end = 0;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78860);
#endif

int func_free_01F788A8(int cid, int item)
{
    Basket *basket = func_free_01F78B88(cid);
    if (basket->count + func_00165C68(cid) < 16) {
        basket->items[basket->count++] = item;
        return 1;
    }
    return 0;
}

void func_free_01F78918(int cid, int index)
{
    Basket *basket = func_free_01F78B88(cid);
    if (basket->count > 0) {
        int i;
        for (i = index; i < basket->count - 1; i++)
            basket->items[i] = basket->items[i + 1];
        basket->items[basket->count - 1] = 0;
        basket->count--;
    }
}

int func_free_01F789A8(int cid, int index)
{
    Basket *basket = func_free_01F78B88(cid);
    if (index < basket->count)
        return basket->items[index];
    return 0;
}

int func_free_01F789E8(int cid)
{
    return func_free_01F78B88(cid)->count;
}

int func_free_01F78A08(int cid)
{
    int space = 16 - func_00165C68(cid);
    return space < 0 ? 0 : space;
}

int func_free_01F78A38(int cid)
{
    Basket *basket = func_free_01F78B88(cid);
    int space = 16 - basket->count - func_00165C68(cid);
    return space < 0 ? 0 : space;
}

int func_free_01F78A90(int cid)
{
    Basket *basket = func_free_01F78B88(cid);
    int i, total = 0;
    for (i = 0; i < basket->count; i++)
        total += func_001652D0(basket->items[i]);
    return total;
}

void func_free_01F78B08(int cid)
{
    Basket *basket = func_free_01F78B88(cid);
    int i;
    for (i = 0; i < basket->count; i++) {
        if (func_00165C68(cid) >= 16)
            break;
        func_00165E08(cid, basket->items[i]);
    }
}

Basket *func_free_01F78B88(int cid)
{
    return &D_free_01FE9F58[cid - 1];
}

int func_free_01F78BA8(int cid, unsigned char *items)
{
    int i, count = 0;
    int limit = func_001653F0();
    for (i = 1; i < limit; i++)
        if (func_001653B0(i, 1))
            items[count++] = i;
    return count;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78C30);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78CB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2info", D_free_01FB59F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2info", D_free_01FB59F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2info", D_free_01FB5A00);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78D40);

void func_free_01F78E10(int menu)
{
    if (D_00215804 & 0x2000)
        func_0016C680(menu);
}

void func_free_01F78E48(int menu)
{
    if (D_00215804 & 0x8000)
        func_0016C680(menu);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78E80);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F78F60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2info", D_free_01FB5A30);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79020);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F794A8);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79570);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F796E0);

int func_free_01F79838(int item)
{
    int win = func_0014C5D0(0x4000, 220, 22, 2, 44);
    int choice;
    func_0014C6B0(win, "%sをカゴに入れますか？\n", func_001652F0(item));
    choice = func_0014C9F8(win, 0, 1);
    func_0014C610(win);
    return choice == 0;
}

int func_free_01F798B8(int item)
{
    int win = func_0014C5D0(0x4000, 220, 22, 2, 44);
    int choice;
    func_0014C6B0(win, "%sを棚に戻しますか？\n", func_001652F0(item));
    choice = func_0014C9F8(win, 0, 1);
    func_0014C610(win);
    return choice == 0;
}

void func_free_01F79938(void)
{
    func_free_01F799D0("買い物カゴがいっぱいなので、\n買い物カゴに商品を入れられません。");
}

void func_free_01F79958(void)
{
    func_free_01F799D0("アイテムがいっぱいなので、\n買い物カゴに商品を入れられません。");
}

#ifdef NON_MATCHING /* The second warning becomes a tail call. */
void func_free_01F79978(int item)
{
    switch (item) {
    case 11:
        func_free_01F799D0("酒類販売に関し、法律上未成年者への\n酒類販売の行為は禁止されております。");
        break;
    case 30:
        func_free_01F799D0("第３新東京市条例により、未成年者への\n有害図書の販売は禁止されております。");
        break;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79978);
#endif

void func_free_01F799D0(const char *message)
{
    int win = func_0014C5D0(0x4000, 220, 22, 2, 44);
    func_0014C6B0(win, message);
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_free_01F79A30(int sprite, int show)
{
    if (show)
        func_0014B410(sprite);
    else
        func_0014B458(sprite);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79A58);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79B10);

void func_free_01F79D18(void)
{
    D_free_01FEA098 = NULL;
}

#ifdef NON_MATCHING /* The final call becomes a tail call. */
void func_free_01F79D28(void)
{
    func_free_01F79E10();
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79D28);
#endif

void func_free_01F79D48(int show)
{
    if (D_free_01FEA098)
        func_0016CBC8(D_free_01FEA098, show);
}

static inline void load_map_models(int map)
{
    char name[32];
    D_free_01FEA098 = NULL;
    func_001BE248(name, "map/map%02d.har", map);
    if (func_00114A30(name) > 0) {
        func_00138580(3, 1);
        D_free_01FEA098 = func_0016C8B0(name);
        func_free_01F41048();
        func_free_01F40D00(0);
        func_free_01F79D48(1);
        func_00138648(3, 20);
        func_free_01F74830();
    }
}

void func_free_01F79D80(int map)
{
    load_map_models(map);
    return;
}

static inline void release_map_models(void)
{
    func_free_01F748D0();
    func_00138580(3, 20);
    func_free_01F41048();
    if (D_free_01FEA098)
        func_0016CA90(D_free_01FEA098);
    D_free_01FEA098 = NULL;
    func_00138648(3, 1);
}

void func_free_01F79E10(void)
{
    release_map_models();
    return;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79E78);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F79FC8);

int func_free_01F7A048(int cid)
{
    return fmAutoMoveDone(cid, 0);
}

int func_free_01F7A060(int map)
{
    return 0;
}

int func_free_01F7A068(int map)
{
    return 1;
}

int func_free_01F7A070(int map)
{
    return 1;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", fm2DMyRoom);

int func_free_01F7A268(int uid)
{
    if (func_0015CFF0(uid)) {
        int current = func_0015D170(uid);
        int maximum = func_0015D150(uid);
        func_001433A8("%s->%d/%d\n", func_0015D7F8(uid), current, maximum);
        return current * 100 / maximum;
    }
    return 0;
}

const char *func_free_01F7A300(void)
{
    switch (func_0015C830()) {
    case 1:
        return "軽微";
    case 2:
        return "中規模";
    case 3:
        return "甚大";
    case 4:
        return "壊滅的";
    default:
        return "未定義";
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F7A380);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2info", func_free_01F7A5A0);

void func_free_01F7A798(int sheet, int first, int last, int priority)
{
    func_0016A3D8(sheet, first, last, -1, priority);
}

void func_free_01F7A7B8(int id)
{
    int frame;
    func_00169B08(id, 36, 0, 112);
    for (frame = 1; frame <= 36; frame++) {
        func_0016A928(1, frame);
        hhTaskTrans();
    }
}

void func_free_01F7A810(int id)
{
    int frame;
    func_00169B08(id, 36, 112, 0);
    for (frame = 1; frame <= 36; frame++) {
        func_0016A928(0, frame);
        hhTaskTrans();
    }
}

void func_free_01F7A868(void)
{
    func_0016A4C8();
}
