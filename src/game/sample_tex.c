typedef unsigned long u_long;   /* EE: 64-bit */
typedef struct {
    u_long NLOOP:15; u_long EOP:1; u_long pad16:16; u_long id:14; u_long PRE:1;
    u_long PRIM:11; u_long FLG:2; u_long NREG:4; u_long REGS0:4; u_long REGS1:4;
    u_long REGS2:4; u_long REGS3:4; u_long REGS4:4; u_long REGS5:4; u_long REGS6:4;
    u_long REGS7:4; u_long REGS8:4; u_long REGS9:4; u_long REGS10:4; u_long REGS11:4;
    u_long REGS12:4; u_long REGS13:4; u_long REGS14:4; u_long REGS15:4;
} sceGifTag;

#define SCE_GS_TEX0_1    0x06
#define SCE_GS_TEX1_1    0x14
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP2_1 0x36
#define SCE_GS_PSMT8     19
#define SCE_GS_PSMT4     20
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long)(tbp) | ((u_long)(tbw) << 14) | ((u_long)(psm) << 20) | ((u_long)(tw) << 26) | \
     ((u_long)(th) << 30) | ((u_long)(tcc) << 34) | ((u_long)(tfx) << 35) | ((u_long)(cbp) << 37) | \
     ((u_long)(cpsm) << 51) | ((u_long)(csm) << 55) | ((u_long)(csa) << 56) | ((u_long)(cld) << 61))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u_long)(lcm) | ((u_long)(mxl) << 2) | ((u_long)(mmag) << 5) | ((u_long)(mmin) << 6) | \
     ((u_long)(mtba) << 9) | ((u_long)(l) << 19) | ((u_long)(k) << 32))

typedef struct {
    sceGifTag gif;                  /* +0 */
    u_long tex0, tex0addr;          /* +16 */
    u_long tex1, tex1addr;          /* +32 */
    u_long mip1, mip1addr;          /* +48 */
    u_long mip2, mip2addr;          /* +64 */
    int pad80;
    short w, h;                     /* +84 */
    short tw, th;                   /* +88 */
    unsigned short flags;           /* +92 */
    signed char psm, cpsm;          /* +94 */
    char pad96[122 - 96];
    short mxl;                      /* +122 */
    short size;                     /* +124 */
    short miptbp[6];                /* +126 */
    unsigned char miptbw[6];        /* +138 */
} Tex;

extern sceGifTag D_001FD760;
extern int FUN_0010b458(int n);                      /* log2 */
extern int FUN_0018eb40(int w, int h, int psm);       /* texture size */

void texture_0010b1f8(Tex *tex)
{
    int tbw;

    tex->tex0addr = SCE_GS_TEX0_1;
    tex->gif = D_001FD760;
    tex->tex1addr = SCE_GS_TEX1_1;
    tbw = (tex->w + 63) >> 6;
    if (tex->psm <= SCE_GS_PSMT4 && tex->psm >= SCE_GS_PSMT8)
        tbw = (tbw + 1) & ~1;
    tex->tex0 = SCE_GS_SET_TEX0(0, tbw, tex->psm, FUN_0010b458(tex->tw), FUN_0010b458(tex->th),
                                1, 0, 0, 0, 0, 0, 0);
    if (tex->flags & 2)
        tex->tex0 |= SCE_GS_SET_TEX0(0, 0, 0, 0, 0, 0, 0, 0, tex->cpsm, 0, 0, 1);
    tex->tex1 = SCE_GS_SET_TEX1(1, tex->mxl, 1, 2, 0, 0, 0);
    if (tex->mxl > 0) {
        int w = tex->w, h = tex->h, i, tbp = 0;
        for (i = 0; i < 6; i++) {
            tbp += FUN_0018eb40(w, h, tex->psm) >> 6;
            tex->miptbp[i] = tbp;
            w = (w + 1) >> 1; if (w == 0) w = 1;
            h = (h + 1) >> 1; if (h == 0) h = 1;
            tbw = (w + 63) >> 6;
            if (tex->psm <= SCE_GS_PSMT4 && tex->psm >= SCE_GS_PSMT8)
                tbw = (tbw + 1) & ~1;
            tex->miptbw[i] = tbw;
        }
        tex->gif.NLOOP = 4;
        tex->mip1addr = SCE_GS_MIPTBP1_1;
        tex->mip2addr = SCE_GS_MIPTBP2_1;
    }
    tex->size = (tex->gif.NLOOP + 1) << 4;
}
