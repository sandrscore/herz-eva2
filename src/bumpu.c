/* bumpu.c: a weighted random pick (分布). Weights are added per key; a draw picks a key with
 * probability proportional to its weight and may remove it. */
#include "common.h"
#include "game_assert.h"

#define MAXSLOT 64

typedef struct BumpuSlot {
    unsigned short key;
    unsigned short weight;
} BumpuSlot;

typedef struct Bumpu {
    BumpuSlot slot[MAXSLOT];
    int maxslot;                    /* +0x100 slots in use */
    int total;                      /* +0x104 sum of the weights */
    int none;                       /* +0x108 returned when nothing is drawn */
} Bumpu;

#define my D_0031C310
extern Bumpu D_0031C310;

typedef struct BumpuPeople {
    char pad[0x54];
    unsigned char cid[3];           /* +0x54 */
} BumpuPeople;

extern int func_0010CC00(int n);                                /* random below n */
extern int func_00159D20(void);                                 /* the stat player */
extern void *func_001BD148(void *p, int c, int n);              /* memset */

/* Remove slot i. */
void func_00168350(int i)
{
    int j;

    my.total -= my.slot[i].weight;
    for (j = i; j < my.maxslot; j++)
        __builtin_memcpy(&my.slot[j], &my.slot[j + 1], sizeof(BumpuSlot));
    my.maxslot--;
}

/* Clear the table; none is what a draw returns when nothing is picked. */
void func_001683C8(int none)
{
    func_001BD148(&my, 0, sizeof(my));
    my.none = none;
}

void func_00168410(int key, int weight)
{
    BumpuSlot *s;

    if (weight > 0) {
#line 95
        ASSERT(my.maxslot<MAXSLOT);
        my.total += weight;
        s = &my.slot[my.maxslot++];
        s->weight = weight;
        s->key = key;
    }
}

int func_001684A8(int remove)
{
    int sum = 0;
    int r = func_0010CC00(my.total);
    int i;
    int key;

    for (i = 0; i < my.maxslot; i++) {
        sum += my.slot[i].weight;
        if (r < sum) {
            key = my.slot[i].key;
            if (remove == 1)
                func_00168350(i);
            return key;
        }
    }
    return my.none;
}

/* Which of the three persons is the stat player: 1 for the first, 2 for the second, and 1
 * again for the third. */
int func_00168560(BumpuPeople *p)
{
    if (p->cid[0] == func_00159D20())
        return 1;
    if (p->cid[1] == func_00159D20())
        return 2;
    if (p->cid[2] == func_00159D20())
        return 1;
    return 0;
}
