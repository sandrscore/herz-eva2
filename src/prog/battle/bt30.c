#include "common.h"
#include "battle.h"

struct Xy { short x, y; };
struct Gw { int x0; short x4; short n; int pad[14]; int k[9]; struct Xy pos[9]; };
void func_battle_01F10A70(BtWork *arg0)
{
    struct Gw *g = (struct Gw *) arg0;
    BtCity *c = arg0->xDC;
    int i, j;
    struct Xy *p;
    g->n = 9;
    for (i = 0; i < g->n; i++) {
        p = &g->pos[i];
        g->k[i] = 0xF;
again:
        do {
        p->x = func_0010CC00(c->xC);
        p->y = func_0010CC00(c->xE * 7 / 8);
        } while (func_battle_01F439E8(c, p->x, p->y) != 0);
        for (j = 0; j < i; j++) {
            if (func_battle_01F40370((BtMiscInfo *) p, (BtMiscInfo *) &g->pos[j]) < 7.0f) {
                goto again;
            }
        }
    }
}
