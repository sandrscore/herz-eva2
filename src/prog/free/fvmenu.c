#include "common.h"
#include "fmmap.h"
#include "fvmenu.h"

struct MenuEntry {
    unsigned short x0, number;
    unsigned char kind, x5;
    unsigned short mask;
    char pad8[8];
    short x, z;
    unsigned char disabled;
};

extern struct {
    HHObject *object;
    struct MenuEntry *entries[2][4];
    int count[2];
    int state, enabled, frame, window, width, current;
    int icons, sprite[4], column[4];
} D_free_01FE9DA0;
extern void (*D_free_01F8E418[])(int);
extern int D_free_01F8E4B8[6];
extern int D_free_01FE9DD0;

void func_free_01F749E8(void)
{
    D_free_01FE9DA0.object = func_001171F8(func_free_01F74B08, NULL, NULL);
    D_free_01FE9DA0.count[0] = 1;
    D_free_01FE9DA0.state = 1;
    D_free_01FE9DA0.frame = 0;
    D_free_01FE9DA0.window = -1;
    D_free_01FE9DA0.enabled = 0;
    D_free_01FE9DA0.current = 0;
    D_free_01FE9DA0.icons = 0;
}

static inline void close_menu(void)
{
    int i;
    if (D_free_01FE9DA0.window >= 0)
        func_0014C610(D_free_01FE9DA0.window);
    for (i = 0; i < D_free_01FE9DA0.icons; i++)
        if (D_free_01FE9DA0.sprite[i] >= 0)
            func_0014B988(D_free_01FE9DA0.sprite[i]);
    if (D_free_01FE9DA0.object)
        func_001172A0(D_free_01FE9DA0.object);
}

void func_free_01F74A40(void)
{
    close_menu();
    return;
}

void func_free_01F74AE8(int enabled)
{
    D_free_01FE9DD0 = enabled;
}

int func_free_01F74AF8(void)
{
    return D_free_01FE9DD0;
}

void func_free_01F74B08(HHObject *self, void *work)
{
    Vec4 pos;
    int map, rot, count;
    void (*update)(int);

    map = func_free_01F4D128(func_00159D20());
    fmCharaPosGet(func_00159D20(), &pos);
    rot = fmCharaRotGet(func_00159D20());
    count = 0;
    D_free_01FE9DA0.current ^= 1;
    if (D_free_01FE9DA0.enabled) {
        count = func_free_01F6FB18(map, &pos, rot, func_00159D20(), D_free_01FE9DA0.entries[D_free_01FE9DA0.current], 4);
        count = func_free_01F75288(D_free_01FE9DA0.entries[D_free_01FE9DA0.current], count);
        count = func_free_01F75398(D_free_01FE9DA0.entries[D_free_01FE9DA0.current], count);
    }
    update = D_free_01F8E418[D_free_01FE9DA0.state];
    D_free_01FE9DA0.count[D_free_01FE9DA0.current] = count;
    if (update)
        update(count);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4DF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4E90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4ED8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4EF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmenu", D_free_01FB4F90);

extern const char *D_free_01F8E430[4];

void func_free_01F74C20(void)
{
    Vec4 pos;
    char text[128], name[48];
    char *out;
    int i;
    if (D_free_01FE9DA0.count[D_free_01FE9DA0.current] <= 0)
        return;
    text[0] = 0;
    out = text;
    for (i = 0; i < D_free_01FE9DA0.count[D_free_01FE9DA0.current]; i++) {
        struct MenuEntry *entry = D_free_01FE9DA0.entries[D_free_01FE9DA0.current][i];
        if (!(entry->mask >> (func_00159D20() - 1) & 1))
            continue;
        switch (entry->kind) {
        case 1: {
            int map = func_free_01F4D128(func_00159D20());
            int door, state;
            pos.x = entry->x / 100.0f;
            pos.y = 0;
            pos.z = entry->z / 100.0f;
            door = func_free_01F415B0(map, &pos);
            if (door < 0)
                break;
            state = func_free_01F43C18(func_00159D20(), map, door);
            if (state == 5) {
                if (!func_00165700())
                    state = 3;
            }
            if (state >= 0) {
                const char *label = D_free_01F8E430[state];
                out += func_001BE248(out, "%s", i ? "・" : "");
                out += func_001BE248(out, "%s", label);
            }
            break;
        }
        case 2:
            if (!fcAIStateModeGet(func_00159D20()))
                func_free_01F3AB68(entry->number, name);
            else
                func_001BE248(name, "　立ちあがる");
            out += func_001BE248(out, "%s%s", i ? "・" : "", name);
            break;
        }
    }
    D_free_01FE9DA0.width = func_001BE7EC(text) / 2;
    if (D_free_01FE9DA0.width > 0) {
        D_free_01FE9DA0.width++;
        D_free_01FE9DA0.state = 2;
        D_free_01FE9DA0.frame = 0;
        D_free_01FE9DA0.window = func_0014C5F8(0, 0, D_free_01FE9DA0.width, 1, 3, 0x40);
        func_0014C6B0(D_free_01FE9DA0.window, " %s ", text);
        for (i = 0; i < D_free_01FE9DA0.icons; i++) {
            D_free_01FE9DA0.sprite[i] = func_0014B898("button04", 0, 0, 63);
            func_0014B410(D_free_01FE9DA0.sprite[i]);
        }
        func_free_01F75118();
    } else {
        D_free_01FE9DA0.icons = 0;
    }
}

void func_free_01F74F80(void)
{
    D_free_01FE9DA0.frame++;
    func_free_01F75118();
    if (D_free_01FE9DA0.frame >= 15)
        D_free_01FE9DA0.state = 3;
}

void func_free_01F74FD0(void)
{
    int i, changed = 0;
    if (!D_free_01FE9DA0.count[D_free_01FE9DA0.current])
        changed = 1;
    else if (D_free_01FE9DA0.count[0] != D_free_01FE9DA0.count[1])
        changed = 1;
    else {
        for (i = 0; i < D_free_01FE9DA0.count[0]; i++) {
            if (D_free_01FE9DA0.entries[0][i] != D_free_01FE9DA0.entries[1][i]) {
                changed = 1;
                break;
            }
        }
    }
    if (changed)
        D_free_01FE9DA0.state = 4;
}

void func_free_01F75068(void)
{
    int i;
    D_free_01FE9DA0.frame -= 2;
    func_free_01F75118();
    if (D_free_01FE9DA0.frame <= 0) {
        D_free_01FE9DA0.state = 1;
        D_free_01FE9DA0.frame = 0;
        func_0014C610(D_free_01FE9DA0.window);
        D_free_01FE9DA0.window = -1;
        for (i = 0; i < D_free_01FE9DA0.icons; i++)
            func_0014B988(D_free_01FE9DA0.sprite[i]);
        D_free_01FE9DA0.icons = 0;
    }
}

#ifdef NON_MATCHING /* Register allocation and scheduling differ. */
void func_free_01F75118(void)
{
    int duration = 15;
    int frame = D_free_01FE9DA0.state == 4 ? duration : D_free_01FE9DA0.frame;
    int x = 492 - D_free_01FE9DA0.width * 22 + (D_free_01FE9DA0.width * 11 + 40) * (duration - frame) / duration;
    int alpha, i;

    func_0014C2F0(D_free_01FE9DA0.window, x, 20);
    for (i = 0; i < D_free_01FE9DA0.icons; i++)
        func_0014B5A0(D_free_01FE9DA0.sprite[i], x + D_free_01FE9DA0.column[i] * 11 - 3, 20);
    alpha = (D_free_01FE9DA0.frame << 7) / duration;
    func_0014CC58(D_free_01FE9DA0.window, alpha);
    for (i = 0; i < D_free_01FE9DA0.icons; i++)
        func_0014B6C8(D_free_01FE9DA0.sprite[i], alpha);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmenu", func_free_01F75118);
#endif

int func_free_01F75288(struct MenuEntry **entries, int count)
{
    int i, n;
    for (i = 0; i < count; i++) {
        struct MenuEntry *entry = entries[i];
        if (entry->kind == 2 && (entry->disabled ||
            (!func_free_01F320B8(entry->number, func_00159D20(), 0) &&
             entry->number != 212 && entry->number != 737)))
            entries[i] = NULL;
    }
    n = 0;
    for (i = 0; i < count; i++)
        if (entries[i])
            entries[n++] = entries[i];
    return n;
}

int func_free_01F75398(struct MenuEntry **entries, int count)
{
    int i, j, n;
    for (i = 0; i < count; i++) {
        struct MenuEntry *entry = entries[i];
        if (entry->kind == 1 && !entry->disabled) {
            for (j = 0; j < 6; j++)
                if (func_free_01F320B8(D_free_01F8E4B8[j], func_00159D20(), 0))
                    break;
            if (j == 6)
                entries[i] = NULL;
        }
    }
    n = 0;
    for (i = 0; i < count; i++)
        if (entries[i])
            entries[n++] = entries[i];
    return n;
}
