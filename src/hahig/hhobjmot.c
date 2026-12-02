#include "common.h"
#include "hahig/hhobject.h"

extern void func_00122910(HHObject *self, int flags);
extern const char D_00201258[], D_00201320[], D_00201350[];

#define HHMOT_ASSERT_SELF()                                                                      \
    ((self != 0) ? 0 : (D_00215848 = D_00201320, D_00215844 = __FUNCTION__,                         \
                        D_0021583C = D_00201258, D_00215840 = __LINE__, func_00134B58(D_00201350)))
#define HHMOT_TRACK_MARKER 0x13

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001264E8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00126E28);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00126F88);

int func_001272F0(HHObject *self)
{
    return self->motion != 0 ? self->motion->frame.fixed : 0;
}

int func_00127308(HHObject *self)
{
    return self->motion != 0 ? self->motion->blend : 0;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127320);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127490);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127560);

void func_00127618(HHObject *self)
{
    func_00122910(self, 0x8);
}

void func_00127630(HHObject *self)
{
    func_00122910(self, 0x10000);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127648);

int func_00127708(HHObject *self)
{
    return self->flags;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127710);

#ifdef NON_MATCHING /* the original reuses the motion register for the clip load */
int func_001277C8(HHObject *self)
{
    int last = 0;

    if (self->motion != 0)
        last = self->motion->clip->end;
    return last;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001277C8);
#endif

float func_001277E8(HHObject *self)
{
    HHMotionData *motion = self->motion;
    float speed = 0.0f;

    if (motion != 0)
        speed = (float)motion->step / motion->clip->base_step;
    return speed;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127828);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001278C0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201228);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201238);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201240);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201258);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201270);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_002012A0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127920);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127AF0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127BB0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127D08);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127E10);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00127F18);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128038);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128130);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001281F0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", hhObjectMotionLoadByNameWithIP);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", hhObjectMotionLoadByIDWithIP);

int func_00128458(HHObject *self)
{
    return ((self->flags >> 3) ^ 1) & 1;
}

float func_00128470(HHObject *self)
{
    float step = 0.0f;

    if (self->motion != 0)
        step = self->motion->clip->base_step / 4096.0f;
    return step;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201320);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", hhObjectMotionMarkerIndexGet);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhobjmot", D_00201350);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", hhObjectMotionMarkerIDGet);

int hhObjectMotionMarkerIndexGet(HHObject *self, unsigned short id);
int hhObjectMotionMarkerFrameGet(HHObject *self, int index);
int func_00128748(HHObject *self, int index);
void func_00127320(HHObject *self, int frame);

int func_001286F0(HHObject *self, unsigned short id)
{
    int index;

    if (self->motion == 0)
        return 0;
    index = hhObjectMotionMarkerIndexGet(self, id);
    if (index == 0)
        return 0;
    return func_00128748(self, index);
}

int func_00128748(HHObject *self, int index)
{
    int frame = hhObjectMotionMarkerFrameGet(self, index);

    if (frame < 0)
        return 0;
    func_00127320(self, frame);
    return 1;
}

int hhObjectMotionMarkerFrameGet(HHObject *self, int index)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    int i;

#line 2315
    HHMOT_ASSERT_SELF();
    motion = self->motion;
    if (motion == 0)
        return -1;
    if (index == 0)
        return 0;

    clip = motion->clip;
    base = (unsigned char *)clip + 0x10;
    i = 0;
    while (i < clip->track_count) {
        if (base[clip->track_offset[i]] == HHMOT_TRACK_MARKER) {
            short *key = motion->tracks[i].key;
            return key[(index - 1) * 2] * 65536;
        }
        i++;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", hhObjectMotionMarkerCurrentIndexGet);

extern short D_002BFED8, D_002BFEDA, D_001D8148;

void func_001289B0(short a, short b)
{
    D_002BFED8 = a;
    D_002BFEDA = b;
}

void func_001289C8(short v)
{
    D_001D8148 = v;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001289D8);

int func_00128B08(HHObject *self, int index, int arg);

int func_00128A98(HHObject *self, unsigned short id, int arg)
{
    int index;

    if (self->motion == 0)
        return 0;
    index = hhObjectMotionMarkerIndexGet(self, id);
    if (index == 0)
        return 0;
    return func_00128B08(self, index, arg);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128B08);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128CD8);

int func_00128EA8(void)
{
    return 0;
}

void *hhObjectMotionControlDataGet(HHObject *self, int type)
{
    HHMotionData *motion;
    HHMotionClip *clip;
    unsigned char *base;
    int i;

#line 2636
    HHMOT_ASSERT_SELF();
    motion = self->motion;
    if (motion == 0)
        return 0;

    clip = motion->clip;
    base = (unsigned char *)clip + 0x10;
    i = 0;
    while (i < clip->track_count) {
        if (base[clip->track_offset[i]] == type)
            return motion->tracks[i].key;
        i++;
    }
    return 0;
}

typedef struct HHDrawScratch {
    HHObject *root;
    int count;
} HHDrawScratch;

extern HHDrawScratch *D_00215834;

void func_00128F98(void)
{
    D_00215834 = (HHDrawScratch *)0x70004000;
    D_00215834->count = 0;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00128FB0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129078);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129160);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129248);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129380);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129598);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129738);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_001298D0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129A68);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129BB8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129CA0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129E10);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129EA0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129EB8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_00129ED0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A068);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A138);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A1B8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A200);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A340);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A358);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A390);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A3C8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A3F8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A488);

void func_0012A490(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A498);

void func_0012A4A0(void) {
}

void func_0012A4A8(void) {
}

void func_0012A4B0(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A4B8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A508);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A528);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A5B0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A5C8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhobjmot", func_0012A5F0);
