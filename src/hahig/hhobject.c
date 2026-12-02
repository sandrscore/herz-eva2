#include "common.h"
#include "hh_assert.h"

#define NULL ((void *)0)
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

/* Object (0x130 bytes, pooled 64 per block; fields from use). */
typedef struct HHObject {
    sceVu0FMATRIX world;        /* +0x000 */
    sceVu0FMATRIX local;        /* +0x040 */
    sceVu0FVECTOR pos;          /* +0x080 */
    sceVu0FVECTOR quat;         /* +0x090 (w = 1) */
    float scale[4];             /* +0x0A0 */
    struct HHObject *prev;      /* +0x0B0 all-objects list */
    struct HHObject *next;      /* +0x0B4 (free-list link in the pool) */
    struct HHObject *parent;    /* +0x0B8 */
    struct HHObject *child;     /* +0x0BC */
    struct HHObject *sibling;   /* +0x0C0 */
    struct HHObject *group;     /* +0x0C4 group ring (self when alone) */
    int iC8;                    /* +0x0C8 */
    struct HHObject *ringCC;    /* +0x0CC ring (self when alone) */
    int draw;                   /* +0x0D0 in the draw chain */
    void (*free_func)(struct HHObject *self, void *work); /* +0x0D4 */
    void (*note_func)();        /* +0x0D8 */
    int iDC, iE0;               /* +0x0DC */
    void *work;                 /* +0x0E4 */
    void *userparam;            /* +0x0E8 */
    int id;                     /* +0x0EC */
    void *motion;               /* +0x0F0 */
    unsigned short objtype;     /* +0x0F4 */
    signed char drawprio;       /* +0x0F6 */
    signed char updateprio;     /* +0x0F7 */
    int iF8;                    /* +0x0F8 */
    int notemask;               /* +0x0FC */
    int i100;                   /* +0x100 */
    int flags;                  /* +0x104 0x80 inherit layer, 0x7C0 layer, 0x440000 transform dirty */
    int i108, i10C;             /* +0x108 */
    char name[0x20];            /* +0x110 */
} HHObject;

extern int D_001D8138;
extern HHObject *D_002BF2E8;                                   /* root object */
extern int D_002BFBB0, D_002BFBB4;
extern char *func_001BED68(char *d, const char *s, int n);     /* strncpy */
extern float func_00133318(float *dst, float *src);             /* quaternion copy */
extern void func_00198B88(sceVu0FMATRIX m0, sceVu0FMATRIX m1); /* sceVu0CopyMatrix */
extern void func_00129A68(HHObject *obj, int v);
extern void func_00128F98(void);
extern void func_00129BB8(HHObject *obj);
void func_00121C38(void);
void func_00121DD0(void);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_0011F858);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200608);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_get_by_handle);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200650);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200668);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_002006A8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_002006C8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", jtbl_002006D0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200728);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_update_chain_add);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200758);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200778);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_002007A0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_update_chain_del);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_draw_chain_add);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_draw_chain_del);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_free);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200848);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200870);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200898);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_002008B0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00120DD0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00120E50);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00120FF8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200900);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200918);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectCreate);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectDestroy);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001213D8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001214A8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001214E0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200A68);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectQuatGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectQuatSet);

#ifdef NON_MATCHING /* the original does not tail-call (same unexplained case as hhmodel's mesh load) */
void func_00121888(HHObject *self, float *quat)
{
    func_00133318(quat, self->quat);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00121888);
#endif

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001218B0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectRotVecSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00121AA8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00121B08);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectEulerSet);

float (*func_00121C00(HHObject *self))[4]
{
    return self->world;
}

int func_00121C08(void)
{
    if (D_001D8138 == 0) {
        func_00121C38();
        func_00121DD0();
    }
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00121C38);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00121DD0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122000);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122088);

void func_001222C8(void) {
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200BF8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001222D0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200C18);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectGetByName);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200C60);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200C90);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectNodeFindByName);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200CC0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectGroupMasterSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001225F8);

void func_00122760(int a, int b)
{
    D_002BFBB0 = a;
    D_002BFBB4 = b;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectDrawPrioSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122820);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122880);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122910);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122960);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001229B8);

void func_00122A10(void)
{
    func_00128F98();
    func_00129BB8(D_002BF2E8);
}

HHObject *func_00122A38(HHObject *self)
{
    return self->group;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122A40);

/* Layer bits, inherited from the parent while 0x80 is set. */
int func_00122AA0(HHObject *self)
{
    while (self->flags & 0x80)
        self = self->parent;
    return self->flags & 0x7C0;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122AD0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122B68);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122BA0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122C40);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122C88);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122D00);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122D88);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122E30);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectUserParamFuncSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122F50);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00122FA0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00123030);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001230D8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobject", D_00200D78);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00123110);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00123280);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectAttachByName);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectAttach);

HHObject *func_001234C8(HHObject *self)
{
    return self->parent == D_002BF2E8 ? NULL : self->parent;
}

HHObject *func_001234E0(HHObject *self)
{
    return self->child;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectLoadByID);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectLoadByName);

void func_001236B8(void)
{
    D_001D8138 = 1;
}

void func_001236C8(void)
{
    D_001D8138 = 0;
}

void func_001236D8(HHObject *self, const char *name)
{
    func_001BED68(self->name, name, 0x20);
}

char *func_001236F8(HHObject *self)
{
    return self->name;
}

void func_00123700(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_matrix_calc);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001239C0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001239F8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00123AB8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectNoteCurrentCountGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectNoteCurrentDataGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00123E10);

void func_00123E88(void) {
}

void func_00123E90(void) {
}

void func_00123E98(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectUpdatePrioSet);

void func_00123FB0(HHObject *self, int v)
{
    self->i108 = v;
    func_00129A68(self, v);
}

void func_00123FC8(HHObject *self, int v)
{
    self->i10C = v;
}

void func_00123FD0(HHObject *self, sceVu0FMATRIX m)
{
    func_00198B88(m, self->local);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hh_object_test_draw);

void func_00124078(void)
{
    char buf[0x400];
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", hhObjectDrawChainRefresh);

void func_00124120(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00124128);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00124298);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00124458);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00124518);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001245C8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001248F8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00124C20);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00124E00);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00124F50);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001251D8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00125390);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_001254D8);

void func_00125690(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00125698);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00125760);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00125A28);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00125D90);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00125F08);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00126110);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00126350);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobject", func_00126400);
