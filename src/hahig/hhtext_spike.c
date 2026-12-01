#include "hh_assert.h"
#define NULL ((void *)0)
#define HH_ASSERT(e) \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = "", D_0021583C = __FILE__, \
                D_00215840 = __LINE__, FUN_00134b58("")))

typedef struct { char pad0[7]; unsigned char lines; } TextFont;
typedef struct { char pad0[32]; TextFont *font; } TextParent;
typedef struct { char pad0[208]; int depth; } HHDraw;
typedef struct HHObj {
    char pad0[212]; void (*draw)(struct HHObj *);
    char pad1[228 - 216]; void *work;
    char pad2[244 - 232]; unsigned short objtype;
} HHObj;
typedef struct TextData {
    int pad0;
    short w, h;              /* +4, +6 */
    short y, x;              /* +8, +10 */
    signed char alpha;       /* +12 */
    char pad1[3];
    int cursor;              /* +16 */
    int buf;                 /* +20 */
    short n2;                /* +24 */
    short cnt;               /* +26 */
    short pad2;
    short lines;             /* +30 */
    TextParent *parent;      /* +32 */
    HHDraw *draw;            /* +36 */
    HHObj *obj;              /* +40 */
    int depth;               /* +44 */
    int a48, a52;            /* +48, +52 */
    short *tail;             /* +56 */
    char pad3[76 - 60];
} TextData;

extern HHObj   *FUN_00121040(void);
extern void     FUN_00131b70(HHObj *);
extern void     FUN_00131af8(HHObj *);
extern TextData *FUN_0014a740(int kind, int size);
extern void     FUN_00122778(HHObj *obj, int scene);
extern void     FUN_00122820(void *obj, void (*fn)(HHObj *));
extern int      FUN_00131408(int n);
extern HHDraw  *FUN_0012b8a0(int scene);
extern void     FUN_001214e0(HHDraw *d, HHObj *obj);
extern void     FUN_00122a40(void *obj, int flags);
extern void     FUN_0012b458(HHDraw *d);
extern void     FUN_001236d8(HHObj *obj, const char *name);

HHObj *hh_text_create_00132968(TextParent *parent, int w, int h, int scene)
{
    int n = w * h;
    int n2 = n * 2;
    HHObj *obj = FUN_00121040();
    TextData *td;

    obj->objtype = 0x5854;
    obj->draw = FUN_00131b70;
    td = FUN_0014a740(1, sizeof(TextData) + (n * 16 + h) * 2);
    FUN_00122778(obj, scene);
    FUN_00122820(obj, FUN_00131af8);
    obj->work = td;
#line 938
    HH_ASSERT(td != NULL);
    td->w = w;
    td->h = h;
    td->n2 = n2;
    td->x = 0;
    td->y = 0;
    td->cnt = 0;
    td->cursor = 0;
    td->alpha = -128;
    td->buf = FUN_00131408(1);
    td->parent = parent;
    td->draw = FUN_0012b8a0(scene);
    td->depth = td->draw->depth;
    td->lines = parent->font->lines;
    td->a48 = 0;
    td->a52 = 0;
    FUN_001214e0(td->draw, obj);
    FUN_00122a40(td->draw, 128);
    FUN_00122820(td->draw, 0);
    td->obj = obj;
    td->tail = (short *)((char *)td + sizeof(TextData) + n * 32);
    FUN_0012b458(td->draw);
    FUN_00122a40(obj, 1792);
    FUN_001236d8(obj, "TEXT");
    return obj;
}
