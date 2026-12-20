#include "common.h"
#include "fmmap.h"
#include "f2info.h"

extern struct {
    int cid, archive;
    union {
        struct {
            int sheet, list_frame, text_frame, use, discard, sash;
        };
        int sprites[6];
    };
    int list, text;
} D_free_01FE9F30;

extern Basket D_free_01FE9F58[];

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

void func_free_01F77AD0(int slot, void *arg)
{
    func_0016B770(D_free_01FE9F30.text);
    func_0016B7F0(D_free_01FE9F30.text, (const char *)func_00165CE8(D_free_01FE9F30.cid, slot));
}

void func_free_01F77B28(void)
{
    int count, i;
    D_free_01FE9F30.archive = func_001509E0("free/status.har");
    D_free_01FE9F30.sash = func_0014B898("sash18", 0, 0, 128);
    func_free_01F7A798(D_free_01FE9F30.sash, 1, 2, 48);
    func_free_01F7A7B8(52);
    D_free_01FE9F30.sheet = func_0014B898("stitem01", 0, 0, 48);
    D_free_01FE9F30.list_frame = func_0014BB88(D_free_01FE9F30.sheet, 2, 0, 0, 48);
    D_free_01FE9F30.text_frame = func_0014BB88(D_free_01FE9F30.sheet, 3, 0, 0, 48);
    D_free_01FE9F30.use = func_0014BB88(D_free_01FE9F30.sheet, 5, 400, 320, 48);
    D_free_01FE9F30.discard = func_0014BB88(D_free_01FE9F30.sheet, 6, 400, 350, 48);
    func_0014B410(D_free_01FE9F30.list_frame);
    func_0014B410(D_free_01FE9F30.text_frame);
    func_0014B410(D_free_01FE9F30.use);
    func_0014B410(D_free_01FE9F30.discard);
    func_0014B6C8(D_free_01FE9F30.use, 64);
    func_0014B6C8(D_free_01FE9F30.discard, 64);
    D_free_01FE9F30.text = func_0016B728(36, 320, 15, 3, D_free_01FE9F30.text_frame, 48);
    func_0016B7F0(D_free_01FE9F30.text, "アイテムがありません。");
    count = func_00165C68(D_free_01FE9F30.cid);
    D_free_01FE9F30.list = func_0016C340(36, 80, 10, 8, D_free_01FE9F30.list_frame, 48);
    if (count > 0) {
        for (i = 0; i < count; i++)
            func_0016C490(D_free_01FE9F30.list, (const char *)func_00165C88(D_free_01FE9F30.cid, i));
        func_0016C4D0(D_free_01FE9F30.list, func_free_01F77AD0, NULL);
    }
    func_0016C780(D_free_01FE9F30.list);
}

void func_free_01F77D20(void)
{
    int count, i;
    func_0016C550(D_free_01FE9F30.list);
    count = func_00165C68(D_free_01FE9F30.cid);
    if (count == 0) {
        func_0016B770(D_free_01FE9F30.text);
        func_0016B7F0(D_free_01FE9F30.text, "アイテムがありません。");
        return;
    }
    for (i = 0; i < count; i++)
        func_0016C490(D_free_01FE9F30.list, (const char *)func_00165C88(D_free_01FE9F30.cid, i));
}

void func_free_01F77DD8(void)
{
    int i;
    func_0016C440(D_free_01FE9F30.list);
    func_0016B740(D_free_01FE9F30.text);
    func_0014B458(D_free_01FE9F30.list_frame);
    func_0014B458(D_free_01FE9F30.text_frame);
    func_0014B458(D_free_01FE9F30.use);
    func_0014B458(D_free_01FE9F30.discard);
    func_free_01F7A810(52);
    func_free_01F7A868();
    for (i = 0; i < 6; i++)
        func_0014B988(D_free_01FE9F30.sprites[i]);
    func_00150A50(D_free_01FE9F30.archive);
}

void func_free_01F77E80(void)
{
    int frame, duration = 8;
    for (frame = 1; frame <= duration; frame++) {
        int alpha = func_0014FAA0(0, 128, frame, duration);
        func_0016BC90(D_free_01FE9F30.text, alpha);
        func_0016C7C0(D_free_01FE9F30.list, alpha);
        func_0014B6C8(D_free_01FE9F30.use, alpha / 2);
        func_0014B6C8(D_free_01FE9F30.discard, alpha / 2);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F77F38(void)
{
    int frame, duration = 8;
    for (frame = 1; frame <= duration; frame++) {
        int alpha = func_0014FAA0(128, 0, frame, duration);
        func_0016BC90(D_free_01FE9F30.text, alpha);
        func_0016C7C0(D_free_01FE9F30.list, alpha);
        func_0014B6C8(D_free_01FE9F30.use, alpha / 2);
        func_0014B6C8(D_free_01FE9F30.discard, alpha / 2);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_free_01F77FF0(int slot)
{
    const char *name = (const char *)func_00165C88(D_free_01FE9F30.cid, slot);
    int win = func_0014C5D0(36, 320, 20, 3, -1);
    func_0014C6B0(win, "%sを捨てました。", name);
    func_0014C7A0(win);
    func_0014C610(win);
    func_free_01F3D988(D_free_01FE9F30.cid, slot);
}

int func_free_01F78088(int action, int slot)
{
    int win, item, answer;

    func_0016B930(D_free_01FE9F30.text);
    func_0014B458(D_free_01FE9F30.use);
    func_0014B458(D_free_01FE9F30.discard);
    win = func_0014C5D0(36, 320, 20, 3, -1);
    item = func_00166838(D_free_01FE9F30.cid, slot);
    if (action == 1) {
        if (func_001653B0(item, 8)) {
            func_0014C6B0(win, "%sを使いますか？", func_00165C88(D_free_01FE9F30.cid, slot));
            answer = func_0014C9F8(win, 0, 1);
        } else {
            func_0014C670(win, (const char *)func_00165DA8(D_free_01FE9F30.cid, slot));
            func_0014C7A0(win);
            answer = 1;
        }
    } else {
        func_0014C6B0(win, "%sを捨てます。\nよろしいですか？", func_00165C88(D_free_01FE9F30.cid, slot));
        answer = func_0014C9F8(win, 0, 1);
    }
    func_0014C610(win);
    if (action == 2 && answer == 0) {
        func_free_01F77FF0(slot);
        func_free_01F77D20();
    }
    func_0014B410(D_free_01FE9F30.use);
    func_0014B410(D_free_01FE9F30.discard);
    func_0016B8A0(D_free_01FE9F30.text);
    return answer;
}

void func_free_01F78210(int action)
{
    if (action == 0) {
        func_0014B6C8(D_free_01FE9F30.use, 64);
        func_0014B6C8(D_free_01FE9F30.discard, 64);
        func_0014B5A0(D_free_01FE9F30.use, 400, 320);
        func_0014B5A0(D_free_01FE9F30.discard, 400, 350);
    }
    if (action == 1) {
        func_0014B6C8(D_free_01FE9F30.use, 128);
        func_0014B6C8(D_free_01FE9F30.discard, 64);
        func_0014B5A0(D_free_01FE9F30.use, 386, 320);
        func_0014B5A0(D_free_01FE9F30.discard, 400, 350);
    }
    if (action == 2) {
        func_0014B6C8(D_free_01FE9F30.use, 64);
        func_0014B6C8(D_free_01FE9F30.discard, 128);
        func_0014B5A0(D_free_01FE9F30.use, 400, 320);
        func_0014B5A0(D_free_01FE9F30.discard, 386, 350);
    }
}

int func_free_01F78320(int action, int slot)
{
    while (1) {
        hhTaskTrans();
        if (D_00215814 & 0x1000) {
            func_0010FBB0(63);
            action = action == 1 ? 2 : 1;
        }
        if (D_00215814 & 0x4000) {
            func_0010FBB0(63);
            action = action == 1 ? 2 : 1;
        }
        if (D_00215804 & 0x43) {
            func_0010FBB0(79);
            action = 0;
            break;
        }
        if (D_00215804 & 0x2C) {
            func_0010FBB0(61);
            action = func_free_01F78088(action, slot) ? 0 : action;
            break;
        }
        func_free_01F78210(action);
    }
    func_free_01F78210(0);
    return action;
}

void func_free_01F78440(void)
{
    int slot = 0;
    while ((slot = func_0016C510(D_free_01FE9F30.list, slot)) >= 0) {
        int action = func_free_01F78320(1, slot);
        if (action == 1) {
            func_free_01F3D888(slot);
            break;
        }
        if (action == 2)
            slot = 0;
    }
}

void func_free_01F784B8(void)
{
    D_free_01FE9F30.cid = func_00159D20();
    func_001063F8(9);
    func_free_01F77B28();
    func_free_01F77E80();
    func_free_01F78440();
    func_free_01F77F38();
    func_free_01F77DD8();
    func_001063F8(0);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F78510);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F786F8);

void func_free_01F78828(void)
{
    func_free_01F4AF28();
    func_free_01F747F0();
    func_free_01F786F8();
    func_free_01F747C0();
    func_free_01F4AF58();
}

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

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F78C30);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F78CB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2item", D_free_01FB59F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2item", D_free_01FB59F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2item", D_free_01FB5A00);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F78D40);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F78E80);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F78F60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/f2item", D_free_01FB5A30);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F79020);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F794A8);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F79570);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F796E0);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F79A58);

INCLUDE_ASM("asm/prog/free/nonmatchings/f2item", func_free_01F79B10);
