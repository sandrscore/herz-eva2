#include "common.h"
#include "desktop_place.h"
#include "fmmap.h"
#include "f2info.h"
#include "desktop_pointer.h"

struct Shop {
    int stock, basket, text, capacity, money, total;
    int background;
    union {
        struct {
            int cursor, previous, x24;
        };
        int cursors[3];
    };
    int sash, backdrop, sheet, buttons;
    int parts[14];
    int frame, archive, cid, count;
    unsigned char items[0];
};

extern int D_free_01F8EA0C;
extern unsigned char D_free_01FB59F0[], D_free_01FB59F8[], D_free_01FB5A00[];

extern Basket D_free_01FE9F58[];

void func_free_01F78860(int cid)
{
    Basket *basket = func_free_01F78B88(cid);
    int i;
    basket->count = 0;
    for (i = 15; i >= 0; i--)
        *(basket->items + i) = 0;
}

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

void func_free_01F78C30(int index, void *arg)
{
    Shop *shop = arg;
    char price[256];
    int win = shop->text;
    int item = shop->items[index];

    func_0016B770(win);
    func_0016B830(win, (char *)D_free_01FB59F0, func_00165330(item));
    func_001507C8(price, D_free_01FB59F8, func_001652D0(item));
    func_0016B7F0(win, price);
}

void func_free_01F78CB0(int index, void *arg)
{
    Shop *shop = arg;
    char price[256];
    int win = shop->text;
    int item = func_free_01F789A8(shop->cid, index);

    func_0016B770(win);
    if (item) {
        func_0016B830(win, (char *)D_free_01FB59F0, func_00165330(item));
        func_001507C8(price, D_free_01FB59F8, func_001652D0(item));
        func_0016B7F0(win, price);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2shop", D_free_01FB59F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2shop", D_free_01FB59F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2shop", D_free_01FB5A00);

void func_free_01F78D40(Shop *shop)
{
    char name[64];
    int cid = shop->cid;
    int count = func_free_01F789E8(cid);
    int i;

    func_0016C550(shop->basket);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            func_001507C8(name, D_free_01FB5A00, func_001652F0(func_free_01F789A8(cid, i)));
            func_0016C490(shop->basket, name);
        }
    } else {
        func_0016C490(shop->basket, "何も有りません");
    }
    func_0016C780(shop->basket);
}

void func_free_01F78E10(int menu, void *arg)
{
#ifdef EVA2_DESKTOP
    if (desktop_hot(HOT_NONE, 0, 268, 74, 228, 136))    /* the pointer goes over to the other list */
        func_0016C680(menu);
#endif
    if (D_00215804 & 0x2000)
        func_0016C680(menu);
}

void func_free_01F78E48(int menu, void *arg)
{
#ifdef EVA2_DESKTOP
    if (desktop_hot(HOT_NONE, 0, 14, 74, 228, 136))
        func_0016C680(menu);
#endif
    if (D_00215804 & 0x8000)
        func_0016C680(menu);
}

void func_free_01F78E80(Shop *shop)
{
    char buf[64];
    int cid = shop->cid;
    int space = 16 - func_00165C68(cid);

    func_001507C8(buf, "%7D円", func_001657F0(cid));
    func_0014D1B8(shop->money);
    func_0014D1F8(shop->money, buf);
    func_001507C8(buf, "%7D円", func_free_01F78A90(cid));
    func_0014D1B8(shop->total);
    func_0014D1F8(shop->total, buf);
    func_001507C8(buf, "%2D／%2D", func_free_01F789E8(cid), space);
    func_0014D1B8(shop->capacity);
    func_0014D1F8(shop->capacity, buf);
}

void func_free_01F78F60(void *arg)
{
    Shop *shop = arg;
    int cursor = shop->cursor;
    if (cursor != shop->previous) {
        shop->previous = cursor;
        D_free_01F8EA0C = 0;
    }
    if (cursor != -1)
        func_0014B4A0(cursor, func_001B51E8(D_free_01F8EA0C * 6.28f / 40.0f) * 4.0f + 400.0f);
    if (++D_free_01F8EA0C >= 40)
        D_free_01F8EA0C = 0;
}

Shop *func_free_01F79020(int cid)
{
    char name[256];
    unsigned char color[4] = {32, 255, 128, 128};
    int i;
    Shop *shop = func_0014A420(sizeof(Shop) + func_001653F0());

    shop->count = func_free_01F78BA8(cid, shop->items);
    shop->cid = cid;
    shop->archive = func_001509E0("game/shop.har");
    shop->sash = func_0014BF30("sash23");
    shop->sheet = func_0014BF30("con00");
    shop->buttons = func_0014BF30("con01");
    PLACE(BAR);
    shop->backdrop = func_0014B898("nervback", 0, 0, 50);
    PLACE(MIDDLE);
    shop->frame = func_0014B898("conframe", 0, 0, 49);
    func_0014BDF0(shop->frame, color);
    shop->parts[0] = func_0014BB88(shop->sheet, 3, 0, 0, 48);
    shop->parts[1] = func_0014BB88(shop->sheet, 4, 0, 0, 48);
    shop->parts[8] = func_0014BB88(shop->buttons, 3, 314, 362, 48);
    shop->parts[9] = func_0014BB88(shop->buttons, 4, 338, 367, 48);
    shop->parts[10] = func_0014BB88(shop->buttons, 1, 420, 362, 48);
    shop->parts[11] = func_0014BB88(shop->buttons, 2, 420, 367, 48);
    shop->parts[12] = func_0014BB88(shop->buttons, 5, 400, 372, 48);
    shop->parts[13] = func_0014BB88(shop->buttons, 6, 400, 372, 48);
    shop->parts[5] = func_0014BB88(shop->sheet, 9, 15, 292, 48);
    shop->parts[4] = func_0014BB88(shop->sheet, 5, 25, 296, 48);
    shop->parts[7] = func_0014BB88(shop->sheet, 9, 15, 344, 48);
    shop->parts[6] = func_0014BB88(shop->sheet, 6, 25, 348, 48);
    shop->parts[3] = func_0014BB88(shop->sheet, 10, 307, 292, 48);
    shop->parts[2] = func_0014BB88(shop->sheet, 3, 315, 296, 48);
    shop->money = func_0014CFB0(99, 318, 8, 1, 48);
    shop->total = func_0014CFB0(99, 370, 8, 1, 48);
    shop->capacity = func_0014CFB0(377, 318, 5, 1, 48);
    func_0014D170(shop->money);
    func_0014D170(shop->total);
    func_0014D170(shop->capacity);
    shop->text = func_0016B728(25, 224, 21, 2, -1, 48);
    func_0016B930(shop->text);
    func_free_01F78E80(shop);

    shop->basket = func_0016C340(273, 80, 10, 5, shop->parts[0], 48);
    func_0016C4D0(shop->basket, func_free_01F78CB0, shop);
    func_0016C640(shop->basket, func_free_01F78E48, shop);
    func_0016C5E8(shop->basket);
    func_free_01F78D40(shop);
    shop->stock = func_0016C340(19, 80, 10, 5, shop->parts[1], 48);
    for (i = 0; i < shop->count; i++) {
        func_001507C8(name, D_free_01FB5A00, func_001652F0(shop->items[i]));
        func_0016C490(shop->stock, name);
    }
    func_0016C780(shop->stock);
    func_0016C4D0(shop->stock, func_free_01F78C30, shop);
    func_0016C640(shop->stock, func_free_01F78E10, shop);
    func_0016C5E8(shop->stock);
    for (i = 2; i >= 0; i--)
        *(shop->cursors + i) = -1;
    shop->background = func_00145498(func_free_01F78F60, shop);
    func_free_01F7A798(shop->sash, 1, 2, 48);
    return shop;
}

void func_free_01F794A8(Shop *shop)
{
    int i;
    func_0016C440(shop->stock);
    func_0016C440(shop->basket);
    func_0016B740(shop->text);
    func_0014D0A0(shop->money);
    func_0014D0A0(shop->total);
    func_0014D0A0(shop->capacity);
    for (i = 0; i < 14; i++)
        func_0014BCF8(shop->parts[i]);
    func_free_01F7A868();
    func_0014B988(shop->frame);
    func_0014BF50(shop->sheet);
    func_0014BF50(shop->buttons);
    func_0014BF50(shop->sash);
    func_0014B988(shop->backdrop);
    func_00150A50(shop->archive);
    func_00145530(shop->background);
    func_0014A530(shop);
}

void func_free_01F79570(Shop *shop)
{
    int frame;
    func_free_01F7A7B8(0x3F);
    func_0016C590(shop->stock);
    func_0016C590(shop->basket);
    func_0016C870(shop->basket);
    func_0016C870(shop->stock);
    func_0016B8A0(shop->text);
    func_0014D128(shop->money);
    func_0014D128(shop->total);
    func_0014D128(shop->capacity);
    func_0014B410(shop->parts[5]);
    func_0014B410(shop->parts[4]);
    func_0014B410(shop->parts[7]);
    func_0014B410(shop->parts[6]);
    func_0014B410(shop->parts[3]);
    func_0014B410(shop->parts[2]);
    for (frame = 0; frame <= 16; frame++) {
        int alpha = func_0014FAA0(0, 0x80, frame, 0x10);
        func_0014B6C8(shop->parts[5], alpha);
        func_0014B6C8(shop->parts[4], alpha);
        func_0014B6C8(shop->parts[7], alpha);
        func_0014B6C8(shop->parts[6], alpha);
        func_0014B6C8(shop->parts[3], alpha);
        func_0014B6C8(shop->parts[2], alpha);
        func_0016C7C0(shop->stock, alpha);
        func_0016C7C0(shop->basket, alpha);
        func_0016BC90(shop->text, alpha);
        func_0014D358(shop->money, alpha);
        func_0014D358(shop->total, alpha);
        func_0014D358(shop->capacity, alpha);
        hhTaskTrans();
    }
}

void func_free_01F796E0(Shop *shop)
{
    int frame;
    func_0014B458(shop->frame);
    func_0016C870(shop->basket);
    func_0016C870(shop->stock);
    for (frame = 0; frame <= 16; frame++) {
        int alpha = func_0014FAA0(0x80, 0, frame, 0x10);
        func_0014B6C8(shop->parts[5], alpha);
        func_0014B6C8(shop->parts[4], alpha);
        func_0014B6C8(shop->parts[7], alpha);
        func_0014B6C8(shop->parts[6], alpha);
        func_0014B6C8(shop->parts[3], alpha);
        func_0014B6C8(shop->parts[2], alpha);
        func_0014B6C8(shop->parts[8], alpha);
        func_0014B6C8(shop->parts[9], alpha);
        func_0014B6C8(shop->parts[10], alpha);
        func_0014B6C8(shop->parts[11], alpha);
        func_0014B6C8(shop->parts[12], alpha);
        func_0014B6C8(shop->parts[13], alpha);
        func_0016C7C0(shop->stock, alpha);
        func_0016C7C0(shop->basket, alpha);
        func_0016BC90(shop->text, alpha);
        func_0014D358(shop->money, alpha);
        func_0014D358(shop->total, alpha);
        func_0014D358(shop->capacity, alpha);
        hhTaskTrans();
    }
    func_free_01F7A810(0x3F);
}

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

static inline void show_warning(const char *message)
{
    func_free_01F799D0(message);
}

void func_free_01F79978(int item)
{
    switch (item) {
    case 11:
        show_warning("酒類販売に関し、法律上未成年者への\n酒類販売の行為は禁止されております。");
        return;
    case 30:
        show_warning("第３新東京市条例により、未成年者への\n有害図書の販売は禁止されております。");
        return;
    }
    return;
}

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

void func_free_01F79A58(Shop *shop, int basket)
{
    int left = basket == 0;
    int right = basket != 0;

    func_free_01F79A30(shop->parts[12], left);
    func_free_01F79A30(shop->parts[11], left);
    func_free_01F79A30(shop->parts[8], left);
    func_free_01F79A30(shop->parts[13], right);
    func_free_01F79A30(shop->parts[10], right);
    func_free_01F79A30(shop->parts[9], right);
    shop->cursor = !basket ? shop->parts[12] : shop->parts[13];
    func_0014B410(shop->frame);
    func_0014B5A0(shop->frame, !basket ? 307 : 413, 356);
}

void func_free_01F79B10(int cid)
{
    int stock = 0, basket = 0;
    int adult = func_001680D8(cid);
    Shop *shop = func_free_01F79020(cid);
    int item;

    func_free_01F79570(shop);
    while (1) {
        func_free_01F79A58(shop, 0);
        while (1) {
            func_0016C870(shop->basket);
            stock = func_0016C510(shop->stock, stock);
            if (func_0016C6C0(shop->stock) == 2)
                break;
            if (stock < 0)
                goto done;
            item = shop->items[stock];
            if (func_001653B0(item, 32) && !adult) {
                func_free_01F79978(item);
            } else if (func_free_01F78A38(shop->cid)) {
                if (func_free_01F79838(item)) {
                    func_free_01F788A8(shop->cid, item);
                    func_free_01F78E80(shop);
                    func_free_01F78D40(shop);
                }
            } else if (func_00165C68(shop->cid) >= 16) {
                func_free_01F79958();
            } else {
                func_free_01F79938();
            }
        }
        func_free_01F79A58(shop, 1);
        while (1) {
            func_0016C870(shop->stock);
            basket = func_0016C510(shop->basket, basket);
            if (func_0016C6C0(shop->basket) == 2)
                break;
            if (basket < 0)
                goto done;
            item = func_free_01F789A8(shop->cid, basket);
            if (func_free_01F789E8(shop->cid) > 0 && func_free_01F798B8(item)) {
                func_free_01F78918(shop->cid, basket);
                func_free_01F78D40(shop);
                func_free_01F78E80(shop);
            }
        }
    }
done:
    func_free_01F796E0(shop);
    func_free_01F794A8(shop);
}
