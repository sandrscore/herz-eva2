/* The title menu's Quit, which the PS2 does not have. Its picture is made by hd/quit_item.py and becomes one of the game's
 * textures, so it fades and moves like the other items, and the HD pack can replace it. */
#include "common.h"
#include "hahig/hhobject.h"
#include "quit_item.inc"

enum { INDEXED = 0x13, ROW = 150, ROW_HEIGHT = 44 };   /* PSMT8. The others are 150 wide, too */

typedef struct Slot { HHObject *obj; short ox, oy, w, h; } Slot;       /* SprSlot in ezsprite.c */

extern Slot *D_002CAAD8[512];
extern int D_001D8230;                                          /* how many textures there are */
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);
extern void *func_001306D8(void);                               /* a new texture */
extern void func_00130E38(void *tex, int w, int h, int psm);    /* its picture */
extern unsigned char *func_00130ED8(void *tex);                 /* the pixels */
extern unsigned int *func_00130EE8(void *tex);                  /* the colors */
extern void func_00130D48(void *tex, int cells);
extern void func_00130DC8(void *tex, int cell, int x, int y, int w, int h);
extern int func_00130728(void *tex);                            /* release */
extern void func_0012FB00(HHObject *self, void *tex);
extern void func_0012FBB8(HHObject *self, int part);

/* An item like those cut from `sheet` */
int desktop_quit_item(int sheet, int x, int y, int prio)
{
    int no = func_0014BB88(sheet, 0, x, y, prio), i;
    unsigned int *colors;
    void *tex;

    if (no == -1)
        return -1;
    tex = func_001306D8();
    func_00130E38(tex, QUIT_WIDTH, QUIT_HEIGHT, INDEXED);
    D_001D8230++;
    __builtin_memcpy(func_00130ED8(tex), quit_alpha, sizeof(quit_alpha));
    colors = func_00130EE8(tex);
    for (i = 0; i < 256; i++)       /* white, as clear as the pixel says. The GS wants 8 to 15 and 16 to 23 the other way round. */
        colors[(i & 0xE7) | (i & 8) << 1 | (i & 16) >> 1] = 0xFFFFFF | (unsigned int)(i < 128 ? i : 128) << 24;
    func_00130D48(tex, 1);
    func_00130DC8(tex, 0, 0, 0, ROW, ROW_HEIGHT);
    func_0012FB00(D_002CAAD8[no]->obj, tex);
    func_0012FBB8(D_002CAAD8[no]->obj, 0);
    D_002CAAD8[no]->w = ROW, D_002CAAD8[no]->h = ROW_HEIGHT;
    func_00130728(tex);             /* the item keeps it */
    return no;
}
