#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A0C0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A0D0);

/* Model draw state used by the VU1 program selector (fields from use). */
typedef struct HHLightSet { char pad0[332]; float w332, w336; } HHLightSet;
typedef struct HHMesh {
    char pad0[5];
    unsigned char n5, n6;        /* +5, +6: entry counts of two 4-byte tables at +40 */
    unsigned char local;         /* +7 */
    char pad8[2];
    unsigned short flags;        /* +10: 0x2, 0x4, 0x80 select program variants */
    signed char kind;            /* +12: < 5 selects another variant */
    char pad13[40 - 13];
    int tbl[1];                  /* +40: n6 + n5 4-byte entries, then an extension record */
} HHMesh;
typedef struct HHModelWork {
    char pad0[256];
    HHMesh *mesh;                /* +256 */
    char pad1[280 - 260];
    int i280, i284, i288;        /* +280 */
    char pad2[400 - 292];
    int i400;                    /* +400 */
    char pad3[412 - 404];
    int i412;                    /* +412 */
    int pad416;
    HHLightSet **lights;         /* +420 */
    float f424;                  /* +424 */
} HHModelWork;
typedef struct HHModel { char pad0[228]; HHModelWork *work; } HHModel;

/* VU1 microprogram DMA chains in .vutext. D_001C5BC0 is the default static-model program,
 * the hottest VU1 code in heavy scenes. */
extern char D_001C5BC0[], D_001C61F0[], D_001C68D0[], D_001C6FB0[], D_001C76A0[], D_001C7DB0[],
            D_001CA790[], D_001CAEB0[], D_001CB6E0[], D_001CBE00[], D_001CC640[], D_001CCE10[],
            D_001CD710[], D_001CDEF0[], D_001CE6E0[], D_001CEDC0[], D_001CF4E0[], D_001CFBE0[],
            D_001D0240[], D_001D0940[], D_001D1520[], D_001D1BD0[];

#ifdef NON_MATCHING /* logic exact; only the ext pointer arithmetic order differs (2 insns) */
/* Choose the VU1 microprogram for a model mesh from its material/draw flags. */
char *func_0011A0E0(HHModel *self)
{
    HHModelWork *w = self->work;
    HHMesh *m = w->mesh;
    unsigned char *ext = (unsigned char *)(m->tbl + m->n6) + m->n5 * 4;
    HHLightSet *l;

    if (m->local == 0) {
        if (w->f424 != 0.0f || w->i400 > 0)
            return D_001CFBE0;
        if (m->flags & 2)
            return D_001CF4E0;
        if (w->i412 != 0) {
            l = *w->lights;
            if (l->w332 != 0.0f || l->w336 != 0.0f)
                return D_001D1520;
            if (!(m->flags & 4))
                return D_001CE6E0;
            return m->kind < 5 ? D_001CC640 : D_001CD710;
        }
        if (!(m->flags & 4)) {
            if ((ext[7] & 2) || (!w->i280 && !w->i284 && !w->i288)) {
                l = *w->lights;
                if (l->w332 != 0.0f || l->w336 != 0.0f)
                    return (m->flags & 0x80) ? D_001D1BD0 : D_001C6FB0;
                return (m->flags & 0x80) ? D_001C76A0 : D_001C5BC0;
            }
            l = *w->lights;
            if (l->w332 != 0.0f || l->w336 != 0.0f)
                return (m->flags & 0x80) ? D_001D1BD0 : D_001D0940;
            return (m->flags & 0x80) ? D_001C7DB0 : D_001C68D0;
        }
        return m->kind < 5 ? D_001CA790 : D_001CB6E0;
    }
    if (w->f424 != 0.0f || w->i400 > 0)
        return D_001D0240;
    if (w->i412 != 0) {
        if (!(m->flags & 4))
            return D_001CEDC0;
        return m->kind < 5 ? D_001CCE10 : D_001CDEF0;
    }
    if (!(m->flags & 4))
        return D_001C61F0;
    return m->kind < 5 ? D_001CAEB0 : D_001CBE00;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A0E0);
#endif

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A390);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A4A8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A660);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A800);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011A968);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011AA90);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011ABF8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_001FFFD8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200000);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200030);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hh_model_mesh_block_packet_create);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_002000B0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_002000C8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hh_model_mesh_packet_create);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011C098);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011C2F8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200140);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200160);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200170);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200180);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011C440);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011C590);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011C918);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011C990);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_002001B0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", HahiGModelDraw);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011DDA0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011DF08);

void func_0011DF50(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011DF58);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011DFC0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_002001F0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011E038);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011E0F0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011E130);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelBoxCreate);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelAlphaSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011E710);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011E7C0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200248);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelMaterialTextureChange);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelAlphaDoubleDisable);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelVerDataGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelNorDataGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelUVDataGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelColDataGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelVerCountGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelVerOffsetGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelVerScaleGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelUVOffsetSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelTextureCountGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelTextureGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelTextureListGet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F0A8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F128);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F1A0);

void func_0011F258(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F260);

void func_0011F270(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F278);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F290);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F2A0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F308);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F318);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F328);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelZWriteEnableSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelZTestEnableSet);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelLightAssign);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_002003F8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200428);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhmodel", D_00200458);

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", hhModelMaterialAssign);

void func_0011F818(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhmodel", func_0011F820);
