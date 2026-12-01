typedef unsigned int u32;
typedef struct ChrPkt { int pad0; int pad1; u32 *pkt; unsigned int room; int pad4[2]; struct ChrSub *sub; } ChrPkt; /* pkt +8, room +12, sub +24 */
typedef struct ChrSub { int first; } ChrSub;
typedef struct { u32 w0; } ChrTex;
typedef struct { char pad0[28]; ChrTex *tex; int id; } ChrEnt;   /* 36 bytes */
typedef struct { int pad0; int flag; } ChrCfg;

extern ChrPkt *D_00323DD0;
extern ChrPkt  D_00323DD8;
extern ChrEnt *D_00323DC8;
extern unsigned int D_00323DCC;
extern ChrCfg  D_001F16A0;
extern int     FUN_0018dae8(int err);
extern ChrPkt *FUN_0018c248(ChrPkt *p);
extern void    FUN_0018bf98(ChrSub *s, int first);

int chara_0018cec8(int id)
{
    ChrTex *tex = 0;
    unsigned int i;
    u32 *p;

    if (D_00323DD0 == 0)
        return FUN_0018dae8(3);
    if (D_00323DD0->room < 2) {
        if (D_00323DD0 == &D_00323DD8) {
            FUN_0018bf98(D_00323DD0->sub, D_00323DD0->sub->first);
        } else if ((D_00323DD0 = FUN_0018c248(D_00323DD0)) == 0) {
            return FUN_0018dae8(0);
        }
    }
    for (i = 0; i < D_00323DCC; i++) {
        if (D_00323DC8[i].id == id) {
            tex = D_00323DC8[i].tex;
            break;
        }
    }
    if (tex == 0)
        return FUN_0018dae8(5);
    {
        u32 w = tex->w0 & 0x7fffffff;
        *D_00323DD0->pkt = 0x50000000;
        p = D_00323DD0->pkt;
        p[1] = w;
    }
    D_00323DD0->pkt = p + 4;
    p[2] = D_001F16A0.flag << 31;
    p[3] = D_001F16A0.flag << 31;
    D_00323DD0->room--;
    return 0;
}
