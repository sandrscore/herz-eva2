/* Sound effects: four SE banks (slot 0 is resident, 1..3 are loaded per block from the seblock
 * table), the SESQ copy of slot 0, SE play/stop with a per-bank record of playing voices, and the
 * BGM bank loader. */
#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "game_assert.h"
#include "game/sound.h"

#define NULL 0
#define SEREC_SIZE 0x7F
#define eSE_NO_BLOCK 0

typedef struct SeRec {                  /* one playing SE voice */
    signed char use;
    signed char se;
    signed char flag;
} SeRec;

typedef struct SeLoadEnt {
    short slot;                         /* -1: none */
    signed char type;
    signed char track;
    char *name;
} SeLoadEnt;

typedef struct SeBlock {
    SeLoadEnt e[2];
} SeBlock;

typedef struct BgmEnt {                 /* 0xC */
    char *name;
    char pad4[3];
    signed char a7;
    signed char a8;
    char pad9[3];
} BgmEnt;

extern SdInfo D_00287BE8[4];            /* SE banks */
extern int D_00288310[4];               /* block loaded in each bank */
extern SdInfo D_00288320;               /* slot 0's data played as SESQ */
extern SdInfo D_00288370;               /* BGM */
extern signed char D_002883BC;          /* BGM status */
extern int D_002883C0;                  /* BGM loaded */
extern int D_002883C4;                  /* BGM volume, 16.16 */
extern SeBlock D_001D7868[0x36];        /* seblock */
extern int D_001D7BC8[4];               /* track per bank */
extern BgmEnt D_001D7BD8[];
#define seblock D_001D7868
#define se1_avail D_00288310[1]
#define se2_avail D_00288310[2]
#define se3_avail D_00288310[3]

extern int func_001433A8(const char *fmt, ...);
extern void func_0010D250(SdInfo *info);
extern void func_0010D438(SdInfo *info);
extern void func_0010D638(SdInfo *info);
extern void func_0010D668(SdInfo *info);
extern SdCmd *func_0010E650(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern SdCmd *func_0010E6E0(int a0, int a1, int a2, int a3, int a4, int a5);
extern SdCmd *func_0010E958(int w0, int w1, int w2);
extern SdCmd *func_0010E9C0();                                   /* stop (called with the track only) */
extern int func_0010EDD0(int a2, int a3);
extern void func_00110848(void);
extern int func_00110C38(int no);
extern int sceSifAllocSysMemory(int type, int size, int addr);         /* sceSifAllocSysMemory */
extern int sceSifFreeSysMemory(int addr);                             /* sceSifFreeSysMemory */
extern int func_001AD660(int size);                             /* SPU alloc */
extern void func_001AD870(int addr);                            /* SPU free */
extern int  func_001BE248(char *dst, const char *fmt, ...);  /* sprintf */
extern void func_0010D2F0(SdInfo *se, const char *path);
extern void *func_001BD148(void *p, int c, unsigned int n); /* memset (returns void *: affects codegen) */

func_0010FA98(SeLoadEnt *e);
void func_0010FB30(SdInfo *se, const char *name);
void func_0010FB98(SdInfo *info);
int func_0010FCE8(SdInfo *info, int se);
int func_0010FD60(SdInfo *info, int se);
int func_0010FDD8(SdInfo *info, int se);
func_00110068(SdInfo *info, int id);
void func_001100E8(SdInfo *info);
func_00110120(SdInfo *info, unsigned int id);
void func_001102D8(SdInfo *info);
int func_0010FBB0(int se);
void func_00110708(void);

/* SeLoad: loads the banks of SE block blk (1..0x34). */
void func_0010F818(int blk)
{
    SeBlock *b;
    int n;

    if (blk == 0) {
        return;
    }
#line 221
    ASSERT(blk>=1 && blk<(int)(sizeof(seblock)/sizeof(seblock[0])));
    b = &seblock[blk];
    n = 0;
    if (b->e[0].slot == -1 || D_00288310[b->e[0].slot] == blk) {
        n = 1;
    }
    if (b->e[1].slot == -1 || D_00288310[b->e[1].slot] == blk) {
        n++;
    }
    if (n == 2) {
        func_001433A8("SeLoad(%d):そのブロックは既にロードされている\n", blk);
        return;
    }
    if (b->e[0].slot == 1 || b->e[0].slot == 2 || b->e[1].slot == 1 || b->e[1].slot == 2) {
        if (se1_avail) {
            func_0010FB98(&D_00287BE8[1]);
            se1_avail = 0;
        }
        if (se2_avail) {
            func_0010FB98(&D_00287BE8[2]);
            se2_avail = 0;
        }
        if (se3_avail) {
            func_0010FB98(&D_00287BE8[3]);
            se3_avail = 0;
        }
    }
    if (b->e[0].slot != -1) {
        D_00288310[b->e[0].slot] = blk;
        func_0010FA98(&b->e[0]);
    }
    if (b->e[1].slot != -1) {
        D_00288310[b->e[1].slot] = blk;
        func_0010FA98(&b->e[1]);
    }
}

void func_0010F9E8(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        func_0010D250(&D_00287BE8[i]);
    }
}

void func_0010FA30(void)
{
    func_0010FB98(&D_00287BE8[1]);
    se1_avail = 0;
    func_0010FB98(&D_00287BE8[2]);
    se2_avail = 0;
    func_0010FB98(&D_00287BE8[3]);
    se3_avail = 0;
}

int func_0010FA88(void)
{
    return se1_avail;
}

func_0010FA98(SeLoadEnt *e)
{
    SdInfo *info;

    if (e->slot != -1) {
        info = &D_00287BE8[e->slot];
        func_0010FB98(info);
        if (e->name != NULL) {
            info->type = e->type;
            info->track = e->track;
            info->track_id = D_001D7BC8[e->slot];
            func_0010FB30(info, e->name);
        }
    }
}

void func_0010FB30(SdInfo *se, const char *name)
{
    char path[32];
    func_001BE248(path, "%s.bin", name);
    func_0010D2F0(se, path);
    se->vol = 127;
    se->pan = 64;
    func_001BD148(se->buf, 0, 381);
    se->state = -1;
}

void func_0010FB98(SdInfo *info)
{
    func_0010D668(info);
}

/* SePlay: bits 12-13 pick the bank, bit 14 plays bank 0 as SESQ, bit 15 keeps a record. */
int func_0010FBB0(int se)
{
    if (se == -1) {
        return -1;
    }
    switch (se & 0x3000) {
    default:
#line 388
        ASSERT(0);
    case 0:
        if (se & 0x4000) {
            return func_0010FCE8(&D_00288320, se) | 0x4000;
        }
        return func_0010FCE8(&D_00287BE8[0], se);
    case 0x1000:
        if (se1_avail == eSE_NO_BLOCK) {
            return -1;
        }
        return func_0010FCE8(&D_00287BE8[1], se) | 0x1000;
    case 0x2000:
        if (se2_avail == eSE_NO_BLOCK) {
            return -1;
        }
        return func_0010FCE8(&D_00287BE8[2], se) | 0x2000;
    case 0x3000:
        if (se3_avail == eSE_NO_BLOCK) {
            return -1;
        }
        return func_0010FCE8(&D_00287BE8[3], se) | 0x3000;
    }
}

int func_0010FCE8(SdInfo *info, int se)
{
    switch (info->type) {
    default:
#line 421
        ASSERT(0);
    case 2:
        return func_0010FDD8(info, se);
    case 10:
        return func_0010FD60(info, se);
    }
}

int func_0010FD60(SdInfo *info, int se)
{
    SdCmd *c;

    func_001433A8("_SePlaySESQ(info:%p,se:$%x)\n", info, se);
    c = func_0010E958(info->track_id, 0, se & 0x7F);
    if (se & 0x8000) {
        return func_0010E5E0(c);
    }
    return -1;
}

int func_0010FDD8(SdInfo *info, int se)
{
    SeRec *rec;
    int n;
    int id;
    int flag;
    int no;

    n = 0;
    id = (unsigned char)info->state;
    rec = info->buf;
    do {
        id++;
        if (id >= SEREC_SIZE) {
            id = 0;
        }
        if (rec[id].use == 0) {
            goto found;
        }
    } while (++n < SEREC_SIZE);
    func_001433A8("SE record over!!\n");
found:
    info->state = id;
    flag = (se >> 7) & 1;
    no = se & 0x7F;
    func_0010E650(info->track_id, id, info->track, flag, 0, no, (unsigned char)info->vol, (unsigned char)info->pan);
    if (se & 0x8000) {
        ((SeRec *)info->buf)[id].use = 1;
        ((SeRec *)info->buf)[id].se = no;
        ((SeRec *)info->buf)[id].flag = flag;
        return id;
    }
    return -1;
}
/* SeStop: id as returned by SePlay. */
func_0010FEE0(int id)
{
    if (id != -1) switch (id & 0x3000) {
    default:
#line 526
        ASSERT(0);
    case 0:
        if (id & 0x4000) {
            func_00110068(&D_00288320, id & ~0x7000);
            break;
        }
        func_00110068(&D_00287BE8[0], id & ~0x3000);
        break;
    case 0x1000:
#line 535
        ASSERT(se1_avail!=eSE_NO_BLOCK);
        func_00110068(&D_00287BE8[1], id & ~0x3000);
        break;
    case 0x2000:
#line 539
        ASSERT(se2_avail!=eSE_NO_BLOCK);
        func_00110068(&D_00287BE8[2], id & ~0x3000);
        break;
    case 0x3000:
#line 543
        ASSERT(se3_avail!=eSE_NO_BLOCK);
        func_00110068(&D_00287BE8[3], id & ~0x3000);
        break;
    }
}

func_00110068(SdInfo *info, int id)
{
    switch (info->type) {
    default:
#line 557
        ASSERT(0);
    case 2:
        func_00110120(info, id);
        return;
    case 10:
        do {
            func_001100E8(info);    /* not a tail call in the original */
        } while (0);
        return;
    }
}

void func_001100E8(SdInfo *info)
{
#line 581
    SK_CHECK(func_0010E5E0(func_0010E9C0(info->track_id)));
}

func_00110120(SdInfo *info, unsigned int id)
{
    SeRec *rec;

#line 595
    ASSERT(id>=0 && id<SEREC_SIZE);
    rec = (SeRec *)info->buf + id;
#line 597
    ASSERT(rec->use!=0);
    func_0010E5E0(func_0010E6E0(info->track_id, id, info->track, rec->flag, 0, rec->se));
    rec->use = 0;
}

/* SeStopAll: blk -1 every bank, 0 the resident ones, else the banks holding that block. */
func_001101D0(int blk)
{
    switch (blk) {
    case -1:
        if (se1_avail) {
            func_001102D8(&D_00287BE8[1]);
        }
        if (se2_avail) {
            func_001102D8(&D_00287BE8[2]);
        }
        if (se3_avail) {
            func_001102D8(&D_00287BE8[3]);
        }
    case 0:
        func_001102D8(&D_00288320);
        func_001102D8(&D_00287BE8[0]);
        return;
    default:
        if (se1_avail == blk) {
            func_001102D8(&D_00287BE8[1]);
        }
        if (se2_avail == blk) {
            func_001102D8(&D_00287BE8[2]);
        }
        if (se3_avail == blk) {
            func_001102D8(&D_00287BE8[3]);
        }
        return;
    }
}

void func_001102D8(SdInfo *info)
{
    func_0010D250(info);
    if (info->buf != NULL) {
        func_001BD148(info->buf, 0, SEREC_SIZE * sizeof(SeRec));
    }
}

/* SePlay with a volume and pan override (0xFF keeps the bank's). */
func_00110320(int se, int vol, int pan)
{
    SdInfo *info;
    unsigned char ovol;
    unsigned char opan;

    switch (se & 0x3000) {
    default:
#line 665
        ASSERT(0);
    case 0:
        info = &D_00287BE8[0];
        break;
    case 0x1000:
        info = &D_00287BE8[1];
        break;
    case 0x2000:
        info = &D_00287BE8[2];
        break;
    case 0x3000:
        info = &D_00287BE8[3];
        break;
    }
    ovol = info->vol;
    opan = info->pan;
    if (vol != -1) {
        info->vol = vol;
    }
    if (pan != -1) {
        info->pan = pan;
    }
    func_0010FBB0(se);
    info->vol = ovol;
    info->pan = opan;
}
void func_00110410(int vol)
{
    if (vol < 0) {
        func_001433A8("vol(%d)が小さすぎます\n", vol);
        vol = 0;
    }
    if (vol >= 0x80) {
        func_001433A8("vol(%d)が大きすぎます\n", vol);
        vol = 0x7F;
    }
    D_00287BE8[0].vol = vol;
    D_00287BE8[1].vol = vol;
    D_00287BE8[2].vol = vol;
    D_00287BE8[3].vol = vol;
}

unsigned char func_00110478(void)
{
    return D_00287BE8[0].vol;
}

/* The SESQ view of a bank: same data, song-type track 6. */
void func_00110488(SdInfo *info, SdInfo *src)
{
    func_0010D638(info);
    info->track_id = 6;
    info->type = 10;
    info->track = 0;
    info->bd_addr = src->bd_addr;
    info->bd_size = src->bd_size;
    info->hd_addr = src->hd_addr;
    info->hd_size = src->hd_size;
    info->sq_addr = src->sq_addr;
    info->sq_size = src->sq_size;
    func_0010D438(info);
}

void func_00110500(SdInfo *info)
{
    info->bd_addr = -1;
    info->hd_addr = -1;
    info->sq_addr = -1;
    func_0010D668(info);
}

/* pad to the BGM name table (16-byte aligned at 0x1FE480; .align would raise the section alignment) */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n\t.space 8\n# EVA2-ASM-END\n");
INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE480);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE490);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4A0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4B0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4C0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4D0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4E0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4F0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE500);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE510);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE520);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE530);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE540);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE550);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE560);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE570);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE580);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE590);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5A0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5B0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5C0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5D0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5E0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5F0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE600);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE610);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE620);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE630);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE640);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE650);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE660);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE670);

/* BgmInit: reserves the BGM bank's SPU and IOP areas. */
void func_00110528(void)
{
    int size;

    func_0010D638(&D_00288370);
    size = 0x7FA80;
    D_00288370.rsv_bd_addr = func_001AD660(size);
    D_00288370.rsv_bd_size = size;
    D_00288370.rsv_hd_addr = sceSifAllocSysMemory(0, 0x5000, 0);
    D_00288370.rsv_hd_size = 0x5000;
    D_00288370.rsv_sq_addr = sceSifAllocSysMemory(0, 0x7670, 0);
    D_00288370.rsv_sq_size = 0x7670;
    D_002883BC = 0;
    D_002883C0 = 0;
}

void func_001105C0(void)
{
    func_0010D668(&D_00288370);
    func_001AD870(D_00288370.rsv_bd_addr);
    sceSifFreeSysMemory(D_00288370.rsv_hd_addr);
    sceSifFreeSysMemory(D_00288370.rsv_sq_addr);
}

/* BgmLoad: bgm_NN.bin (1..30). */
func_00110600(int no)
{
    BgmEnt *e;

    if (no == D_002883C0) {
        func_001433A8("BgmLoad:既に bgm_%02d.bin は読み込まれています\n", no);
        return;
    }
    func_00110708();
    if (func_00110C38(no) == 0) {
        e = &D_001D7BD8[no - 1];
        D_002883C0 = no;
        D_00288370.track_id = 1;
        D_00288370.type = 0;
        D_00288370.track = 0;
        func_0010D2F0(&D_00288370, e->name);
        D_002883BC = 1;
        D_002883C4 = 0x7F0000;
        return func_0010EDD0(e->a7, e->a8);
    }
}
/* BgmUnload. */
void func_00110708(void)
{
    switch (D_002883BC) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
    case 4:
        func_00110848();
        break;
    }
    if (D_002883BC != 0) {
        D_002883BC = 0;
        D_002883C0 = 0;
        func_0010D668(&D_00288370);
    }
}
