/* Sound: the sound-kit (libsk) wrapper. The game queues commands in a ring of 32 (sdcom) that a
 * sound thread runs against the IOP; a command waits on the write semaphore when it needs the
 * result. Also the SPU and IOP bank loaders, the SPU clear and the SE slot set-up. */
#include "common.h"
#include "game_assert.h"

#define NULL 0

typedef struct sceSifDmaData {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

typedef struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

typedef struct ThreadParam {
    int status;
    void (*func)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
} ThreadParam;

typedef struct sceSdEffectAttr {
    int core;
    int mode;
    short depth_L;
    short depth_R;
    int delay;
    int feedback;
} sceSdEffectAttr;

/* One queued command: arguments as bytes, a short or words. */
typedef union SdArg {
    signed char b[8];
    short h;
    int w[5];
} SdArg;

typedef struct SdCmd {                  /* 0x1C */
    int cmd;                            /* 0 when free or done */
    int ret;
    SdArg a;
} SdCmd;

/* A loaded sound bank: SPU wave data (bd), IOP header (hd) and sequence (sq). */
typedef struct SdInfo {                 /* 0x4C */
    int bd_addr;
    int bd_size;
    int hd_addr;
    int hd_size;
    int sq_addr;
    int sq_size;
    int sq_id;                          /* +0x18 */
    int hdbd_id;
    int track_id;
    int track;                          /* +0x24 */
    int type;                           /* +0x28 sequence type: 0/1 midi, 2 sesq, 10 song */
    signed char vol;                    /* +0x2C */
    signed char pan;
    signed char state;
    char pad2F;
    void *buf;                          /* +0x30 */
    int rsv_bd_addr;                    /* +0x34 reserved areas, -1 if none */
    int rsv_bd_size;
    int rsv_hd_addr;
    int rsv_hd_size;
    int rsv_sq_addr;
    int rsv_sq_size;
} SdInfo;

#define CLEAR_SIZE 0x8000
#define strlen func_001BE7EC

extern SdCmd D_00287848[32];
#define sdcom_ring D_00287848
extern SdCmd *D_00287BC8;               /* read (thread) */
#define sdcom_rd D_00287BC8
extern SdCmd *D_00287BCC;               /* write (game) */
#define sdcom_wr D_00287BCC
extern int D_00287BD0;                  /* volumes set by func_0010EEF0 */
extern int D_00287BD4;
extern int D_00287BD8;
#define thid_sound D_00287BD8
extern int D_00287BDC;
#define sema_sdcom_read D_00287BDC
extern int D_00287BE0;
#define sema_sdcom_write D_00287BE0
extern int D_001D838C;                  /* nonzero while tasks run */
extern char D_002836B0[0x4000];         /* sound thread stack */
extern char D_0021D770[];               /* _gp */

typedef struct SpuBlk {                 /* SPU memory blocks (libsk spu2mem) */
    union {
        unsigned int w;
        struct {
            unsigned int addr : 31;
            unsigned int free : 1;
        } f;
    } u;
    int size;
    int pad;
} SpuBlk;
extern int D_001D7858;
extern int D_002876B0;                  /* SPU memory size */
extern SpuBlk D_002876B8[33];

extern SdInfo D_00287BE8[4];            /* SE slots */
extern char D_00287D18[4][12];
extern int D_00288310[4];
extern char D_00288320[];
extern char D_001D7868[];               /* SE bank names */

extern void func_001051D0(const char *file, int line, const char *expr);
extern int func_001433A8(const char *fmt, ...);
extern void *func_0014A420(int size);                           /* alloc */
extern void *func_0014A790(int align, int size);                /* aligned alloc */
extern void func_0014A530(void *p);                             /* free */
extern void *func_001BD148(void *p, int c, unsigned int n);     /* memset */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern int func_001BE248(char *dst, const char *fmt, ...);      /* sprintf */
extern int func_00114A30(const char *name);                     /* packed file size */
extern void hhFileLoadByName(const char *name, void *buf);
extern int func_00146D40(const char *name);                     /* host file size */
extern void func_00146FA8(const char *name, void *buf);         /* host file load */
extern void func_00135DC8(void *src, void *dst);                /* unzip */
extern void hhTaskTrans(void);
extern void func_0019A520(int);                                 /* FlushCache */
extern int func_0019A660(sceSifDmaData *d, int n);              /* sceSifSetDma */
extern int func_0019A640(int id);                               /* sceSifDmaStat */
extern int func_001A0DB0(int type, int size, int addr);         /* sceSifAllocSysMemory */
extern int func_001A0E30(int addr);                             /* sceSifFreeSysMemory */
extern int func_0019A2A0(SemaParam *p);                         /* CreateSema */
extern int func_0019A2B0(int sema);                             /* DeleteSema */
extern int func_0019A2C0(int sema);                             /* SignalSema */
extern int func_0019A2E0(int sema);                             /* WaitSema */
extern int func_0019A310(int sema, SemaParam *p);               /* ReferSemaStatus */
extern int func_0019A0A0(ThreadParam *p);                       /* CreateThread */
extern int func_0019A0B0(int thid);                             /* DeleteThread */
extern int func_0019A0C0(int thid, void *arg);                  /* StartThread */
extern int func_0019A0F0(int thid);                             /* TerminateThread */
extern int func_001AD660(int size);                             /* SPU alloc */
extern void func_001AD870(int addr);                            /* SPU free */
extern int func_001935F0();
extern int func_001ABA98();
extern int func_001ABB58();
extern int func_001ABC08();
extern int func_001ABCE0();
extern int func_001ABD88();
extern int func_001ABE48();
extern int func_001ABF00();
extern int func_001ABFB0();
extern int func_001AC050();
extern int func_001AC108();
extern int func_001AC1A8();
extern int func_001AC268();
extern int func_001AC310();
extern int func_001AC3E0();
extern int func_001AC490();
extern int func_001AC538();
extern int func_001ACE68();
extern void func_0010FA98(void *names);
extern void func_0010FB98(SdInfo *se);
extern void func_00110488(void *p, SdInfo *se);
extern void func_00110500(void *p);

void func_0010D438(SdInfo *info);
void func_0010D928(int *src, int *addr, unsigned int *size);
void func_0010DB48(int *src, int *addr, unsigned int *size);
void func_0010DEC0(void *arg);
SdCmd *func_0010E530(void);
void func_0010E5C0(void);
int func_0010E5E0(SdCmd *c);
SdCmd *func_0010E910(int track);
int func_0010EA18(int track);
int func_0010EA38(int a0, int a1, int src, int dst, int size);
int func_0010EAC0(int a0, int hd_addr, int hd_size, int bd_addr, int bd_size);
int func_0010EB48(int a1, int a2, int a3);
int func_0010EBB0(int a0, int a1, int addr, int size);
int func_0010EC28(int a0, int a1, int a4);
int func_0010EC90(int a1);
int func_0010ECD8(int a0, int a1);
int func_0010ED30(int a0, int a4);
int func_0010ED88(int a2);
int func_0010EE70(int f);
int func_0010EEB8(void);
void func_0010F070(int err, const char *file, int line);
void func_0010F278(void);
int func_0010F448(int cmd, int *a);

#define SK_CHECK(r) func_0010F070((r), __FILE__, __LINE__)

/* Clears SPU memory from 0x1C0000. */
void func_0010D118(void)
{
    sceSifDmaData tfr;
    unsigned int addr;
    int id;
    int ret;

    tfr.size = CLEAR_SIZE;
    tfr.data = (unsigned int)func_0014A420(CLEAR_SIZE);
    func_001BD148((void *)tfr.data, 0, CLEAR_SIZE);
    tfr.addr = func_001A0DB0(0, CLEAR_SIZE, 0);
    tfr.mode = 0;
    func_0019A520(0);
    while ((id = func_0019A660(&tfr, 1)) == 0) {
    }
    while (func_0019A640(id) >= 0) {
    }
    for (addr = 0x1C0000; addr < 0x200000; addr += CLEAR_SIZE) {
        ret = func_001ABB58(1, tfr.addr, addr, tfr.size);
#line 236
        SK_CHECK(ret); ASSERT(ret==CLEAR_SIZE);
    }
    func_001A0E30(tfr.addr);
    func_0014A530((void *)tfr.data);
}

void func_0010D250(SdInfo *info)
{
    func_0010E910(info->track_id);
}

void func_0010D268(int f)
{
    int mode;
    int ret;

    func_001433A8("SoundStereoSet(f:%d)\n", f);
    mode = f != 0;
    ret = func_0010EE70(mode);
#line 265
    ASSERT(ret==0);
    ret = func_0010EEB8();
#line 268
    ASSERT(ret==mode);
}

/* Loads a sound bank file into the info's areas. */
void func_0010D2F0(SdInfo *info, const char *name)
{
    char fname[32];
    int size;
    int *data;

    size = func_00114A30(name);
    if (size >= 0) {
        data = func_0014A420(size);
        hhFileLoadByName(name, data);
    } else {
#line 293
        ASSERT(strlen(name)<sizeof(fname)-8);
        func_001BE248(fname, "sound/%s", name);
        data = func_0014A420(func_00146D40(fname));
        func_00146FA8(fname, data);
    }
    info->bd_addr = info->rsv_bd_addr;
    info->bd_size = info->rsv_bd_size;
    func_0010D928((int *)((char *)data + data[1]), &info->bd_addr, (unsigned int *)&info->bd_size);
    info->hd_addr = info->rsv_hd_addr;
    info->hd_size = info->rsv_hd_size;
    func_0010DB48((int *)((char *)data + data[2]), &info->hd_addr, (unsigned int *)&info->hd_size);
    info->sq_addr = info->rsv_sq_addr;
    info->sq_size = info->rsv_sq_size;
    func_0010DB48((int *)((char *)data + data[3]), &info->sq_addr, (unsigned int *)&info->sq_size);
    func_0014A530(data);
    func_0010D438(info);
}

void func_0010D438(SdInfo *info)
{
    int ret;

    info->hdbd_id = func_0010EAC0(-1, info->hd_addr, info->hd_size, info->bd_addr, info->bd_size);
#line 330
    SK_CHECK(info->hdbd_id);
    ASSERT(info->hdbd_id>=0);
    info->track_id = func_0010EB48(info->track_id, info->hdbd_id, info->track);
#line 335
    SK_CHECK(info->track_id);
    ASSERT(info->track_id>=0);
    switch (info->type) {
    default:
#line 339
        ASSERT(0);
    case 0:
    case 1:
        info->sq_id = func_0010EBB0(0, -1, info->sq_addr, info->sq_size);
        ret = func_0010EC28(0, info->track_id, info->sq_id);
#line 345
        ASSERT(ret>=0);
        break;
    case 10:
        info->sq_id = func_0010EBB0(2, -1, info->sq_addr, info->sq_size);
        ret = func_0010EC28(2, info->track_id, info->sq_id);
#line 351
        ASSERT(ret>=0);
        break;
    case 2:
        info->sq_id = func_0010EBB0(3, -1, info->sq_addr, info->sq_size);
        ret = func_0010EC28(3, info->track_id, info->sq_id);
#line 357
        ASSERT(ret>=0);
        break;
    }
    info->state = 0;
    info->vol = 0x7F;
    info->pan = 0x40;
}

void func_0010D638(SdInfo *info)
{
    info->buf = NULL;
    info->track_id = -1;
    info->sq_id = -1;
    info->hdbd_id = -1;
    info->bd_addr = -1;
    info->hd_addr = -1;
    info->sq_addr = -1;
    info->rsv_hd_addr = -1;
    info->rsv_bd_addr = -1;
    info->rsv_sq_addr = -1;
}

/* Releases a sound bank. */
void func_0010D668(SdInfo *info)
{
    int track;
    int sq;
    int ret;

    track = info->track_id;
    if (track != -1) {
        info->track_id = -1;
        func_0010EA18(track);
        ret = func_0010EC90(track);
#line 404
        ASSERT(ret==0);
    }
    sq = info->sq_id;
    if (sq != -1) {
        info->sq_id = -1;
        if (track != -1) {
            switch (info->type) {
            default:
#line 412
                ASSERT(0);
            case 0:
            case 1:
                ret = func_0010ECD8(0, track);
#line 416
                ASSERT(ret==0);
                ret = func_0010ED30(0, sq);
#line 418
                ASSERT(ret==0);
                break;
            case 10:
                ret = func_0010ECD8(2, track);
#line 422
                ASSERT(ret==0);
                ret = func_0010ED30(2, sq);
#line 424
                ASSERT(ret==0);
                break;
            case 2:
                ret = func_0010ECD8(3, track);
#line 428
                ASSERT(ret==0);
                ret = func_0010ED30(3, sq);
#line 430
                ASSERT(ret==0);
                break;
            }
        }
    }
    if (info->hdbd_id != -1) {
        ret = func_0010ED88(info->hdbd_id);
#line 437
        ASSERT(ret==0);
        info->hdbd_id = -1;
    }
    if (info->bd_addr != -1) {
        if (info->rsv_bd_addr == -1) {
            func_001AD870(info->bd_addr);
        }
        info->bd_addr = -1;
    }
    if (info->hd_addr != -1) {
        if (info->rsv_hd_addr == -1) {
            ret = func_001A0E30(info->hd_addr);
#line 452
            ASSERT(ret==0);
        }
        info->hd_addr = -1;
    }
    if (info->sq_addr != -1) {
        if (info->rsv_sq_addr == -1) {
            ret = func_001A0E30(info->sq_addr);
#line 459
            ASSERT(ret==0);
        }
        info->sq_addr = -1;
    }
}

/* Sends wave data to SPU memory through an IOP buffer, 32 KB at a time. */
void func_0010D928(int *src, int *addr, unsigned int *size)
{
    sceSifDmaData tfr;
    unsigned int n;
    void *data;
    unsigned int spu_buf;
    int iop_buf;
    unsigned int dst;
    int id;

    n = (*src++ + 0x7F) & ~0x7F;
    data = func_0014A790(0x10, 0x8000);
#line 498
    ASSERT(data!=NULL);
    if (*addr != -1) {
        if (*size < n) {
            func_001433A8("UnzipToSpu():リザーブサイスが小さい\n");
#line 510
            ASSERT(0);
        }
        spu_buf = *addr;
    } else {
        spu_buf = func_001AD660(n);
#line 517
        ASSERT((int)spu_buf>=0);
        func_0010F278();
        *addr = spu_buf;
    }
    *size = n;
    dst = spu_buf;
    func_0019A520(0);
    iop_buf = func_001A0DB0(0, 0x8000, 0);
#line 528
    ASSERT(iop_buf!=NULL);
    tfr.addr = iop_buf;
    tfr.mode = 0;
    while (n != 0) {
        tfr.size = 0x8000;
        if (n < tfr.size) {
            tfr.size = (n + 0x7F) & ~0x7F;
        }
        func_001BCF94(data, src, tfr.size);
        func_0019A520(0);
        tfr.data = (unsigned int)data;
        src = (int *)((char *)src + tfr.size);
        while ((id = func_0019A660(&tfr, 1)) == 0) {
        }
        while (func_0019A640(id) >= 0) {
        }
        func_0010EA38(0, 1, tfr.addr, dst, tfr.size);
        n -= tfr.size;
        dst += tfr.size;
    }
    func_001A0E30(iop_buf);
    func_0014A530(data);
}

/* Unpacks a header or sequence into IOP memory. */
void func_0010DB48(int *src, int *addr, unsigned int *size)
{
    sceSifDmaData tfr[1];
    int id;

    tfr->size = *src;
    tfr->data = (unsigned int)func_0014A790(0x10, tfr->size);
#line 597
    ASSERT(tfr->data!=NULL);
    func_00135DC8(src + 1, (void *)tfr->data);
    if (*addr != -1) {
        if (*size < tfr->size) {
            func_001433A8("ret_size:%d,tfr->size:%d\n", *size, tfr->size);
            func_001433A8("UnzipToIop():リザーブサイズが小さい\n");
#line 607
            ASSERT(0);
        }
        tfr->addr = *addr;
    } else {
        tfr->addr = func_001A0DB0(0, tfr->size, 0);
#line 615
        ASSERT(tfr->addr!=NULL);
        *addr = tfr->addr;
    }
    *size = tfr->size;
    tfr->mode = 0;
    func_0019A520(0);
    while ((id = func_0019A660(tfr, 1)) == 0) {
    }
    while (func_0019A640(id) >= 0) {
    }
    func_0014A530((void *)tfr->data);
}

void func_0010DCA8(void)
{
    ThreadParam th;
    SemaParam sema;

    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sema_sdcom_read = func_0019A2A0(&sema);
#line 660
    ASSERT(sema_sdcom_read>=0);
    sema_sdcom_write = func_0019A2A0(&sema);
#line 661
    ASSERT(sema_sdcom_write>=0);
    th.stack = D_002836B0;
    th.stackSize = 0x4000;
    th.gpReg = D_0021D770;
    th.func = func_0010DEC0;
    th.initPriority = 3;
    thid_sound = func_0019A0A0(&th);
#line 671
    ASSERT(thid_sound>=0);
    func_0019A0C0(thid_sound, NULL);
    func_001BD148(sdcom_ring, 0, sizeof(sdcom_ring));
    sdcom_rd = sdcom_ring;
    sdcom_wr = sdcom_ring;
}

void func_0010DDD0(void)
{
    int ret;

    ret = func_0019A0F0(thid_sound);
#line 689
    ASSERT(ret==thid_sound);
    ret = func_0019A0B0(thid_sound);
#line 691
    ASSERT(ret==thid_sound);
    ret = func_0019A2B0(sema_sdcom_read);
#line 693
    ASSERT(ret==sema_sdcom_read);
    ret = func_0019A2B0(sema_sdcom_write);
#line 695
    ASSERT(ret==sema_sdcom_write);
}

#ifdef NON_MATCHING /* the nested core switches group cases 0 and 1 into one range (the original tests each), and the loop registers are hoisted in a different order */
/* The sound thread: runs queued commands against libsk. */
void func_0010DEC0(void *arg)
{
    SdCmd *c;
    SdArg *a;
    int ret;
    int i;
    sceSdEffectAttr attr;
    SemaParam sema;

    for (;;) {
        {
            func_0019A2E0(sema_sdcom_read);
            switch (sdcom_rd->cmd) {
            case 0:
                goto next;
            case 1: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001AC538(p->b[0], 0x11, p->b[1], p->b[2], p->b[3], p->b[4], p->b[5], p->b[6], p->b[7]);
                break;
            }
            case 2: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001AC538(p->b[0], 0x13, p->b[1], p->b[2], p->b[3], p->b[4], p->b[5], 0, 0);
                break;
            }
            case 3: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001AC050(p->b[0], 0, 0, p->b[1]);
                break;
            }
            case 4:
                ret = func_001AC050(sdcom_rd->a.b[0], 3, 0);
                break;
            case 5:
                ret = func_001AC050(sdcom_rd->a.b[0], 2, 0);
                break;
            case 6: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001AC050(p->b[0], 0x30, 0, p->b[2]);
                break;
            }
            case 7: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001AC108(p->b[0], p->w[1]);
                break;
            }
            case 9: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001ABB58(p->b[1], p->w[1], p->w[2], p->w[3]);
                break;
            }
            case 10: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001ABC08(3, p->b[0], p->w[1], p->w[2], p->w[3], p->w[4]);
                break;
            }
            case 12:
                a = &sdcom_rd->a;
                switch (a->b[0]) {
                default:
#line 705
                    ASSERT(0);
                case 0:
                case 1:
                    ret = func_001ABF00(0, a->b[1], a->w[1], a->w[2]);
                    break;
                case 2:
                    ret = func_001AC1A8(0, a->b[1], a->w[1], a->w[2]);
                    break;
                case 3:
                    ret = func_001AC3E0(0, a->b[1], a->w[1], a->w[2]);
                    break;
                }
                break;
            case 11: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001ABC08(5, p->b[1], p->b[2], p->b[3]);
                break;
            }
            case 13:
                a = &sdcom_rd->a;
                switch (a->b[0]) {
                default:
#line 720
                    ASSERT(0);
                case 0:
                case 1:
                    ret = func_001ABF00(5, a->b[1], a->b[4]);
                    break;
                case 2:
                    ret = func_001AC1A8(5, a->b[1], a->b[4]);
                    break;
                case 3:
                    ret = func_001AC3E0(5, a->b[1], a->b[4]);
                    break;
                }
                break;
            case 14:
                ret = func_001ABCE0(3, sdcom_rd->a.b[2]);
                break;
            case 15:
                ret = func_001ABCE0(5, sdcom_rd->a.b[1]);
                break;
            case 16:
                a = &sdcom_rd->a;
                switch (a->b[0]) {
                default:
#line 735
                    ASSERT(0);
                case 0:
                case 1:
                    ret = func_001ABFB0(0, a->b[4]);
                    break;
                case 2:
                    ret = func_001AC268(0, a->b[4]);
                    break;
                case 3:
                    ret = func_001AC490(0, a->b[4]);
                    break;
                }
                break;
            case 17:
                a = &sdcom_rd->a;
                switch (a->b[0]) {
                default:
#line 750
                    ASSERT(0);
                case 0:
                case 1:
                    ret = func_001ABFB0(5, a->b[1]);
                    break;
                case 2:
                    ret = func_001AC268(5, a->b[1]);
                    break;
                case 3:
                    ret = func_001AC490(5, a->b[1]);
                    break;
                }
                break;
            case 8:
                ret = func_001ABD88(sdcom_rd->a.b[0], 0x1F);
                break;
            case 18: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001ABA98(3, 0x84, p->b[2], p->b[3]);
                break;
            }
            case 19: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001AC310(p->w[0], 0, 10, p->w[1], p->w[2]);
                break;
            }
            case 20: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001AC310(p->w[0], 2, 10, p->w[3]);
                break;
            }
            case 21: {
                SdArg *p = &sdcom_rd->a;

                for (i = 0; i < 2; i++) {
                    func_001935F0(1, 0x8140, i, &attr);
                    attr.depth_L = p->h;
                    attr.depth_R = p->h;
                    func_001935F0(1, 0x8130, i, &attr);
                }
                ret = 0;
                break;
            }
            case 22:
                ret = func_001ABD88(0, 0x71, sdcom_rd->a.w[0]);
                break;
            case 23:
                ret = func_001ABE48(0, 0x71);
                break;
            case 24: {
                SdArg *p = &sdcom_rd->a;

                ret = func_001ABA98(3, 0x80, p->b[1], p->b[2]);
                break;
            }
            default:
                ret = func_0010F448(sdcom_rd->cmd, sdcom_rd->a.w);
                break;
            }
            c = sdcom_rd;
            sdcom_rd = c + 1;
            if (sdcom_rd >= &sdcom_ring[32]) {
                sdcom_rd = sdcom_ring;
            }
            c->ret = ret;
            c->cmd = 0;
        next:
            func_0019A310(sema_sdcom_write, &sema);
        }
        if (sema.count == 0) {
            func_0019A2C0(sema_sdcom_write);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/sound", func_0010DEC0);
#endif

/* Takes the next free command, waiting for the thread if the ring is full. */
static inline SdCmd *sdcom_get(void)
{
    SdCmd *c;
    SdCmd *p;

    c = NULL;
    p = sdcom_wr;
    if (p->cmd == 0) {
        sdcom_wr = p + 1;
        if (sdcom_wr >= &sdcom_ring[32]) {
            sdcom_wr = sdcom_ring;
        }
        c = p;
    }
    return c;
}

SdCmd *func_0010E530(void)
{
    SdCmd *c;

    while ((c = sdcom_get()) == NULL) {
        if (D_001D838C) {
            hhTaskTrans();
        } else {
            func_0019A2E0(sema_sdcom_write);
        }
    }
    return c;
}

void func_0010E5C0(void)
{
    func_0019A2C0(sema_sdcom_read);
}

int func_0010E5E0(SdCmd *c)
{
    do {
        if (D_001D838C) {
            hhTaskTrans();
        } else {
            func_0019A2E0(sema_sdcom_write);
        }
    } while (c->cmd != 0);
    return c->ret;
}

/* Queues a key-on without waiting for room; NULL if the ring is full. */
SdCmd *func_0010E650(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    SdCmd *c;

    c = sdcom_get();
    if (c == NULL) {
        return NULL;
    }
    c->a.b[0] = a0;
    c->cmd = 1;
    c->a.b[1] = a1;
    c->a.b[2] = a2;
    c->a.b[3] = a3;
    c->a.b[4] = a4;
    c->a.b[5] = a5;
    c->a.b[6] = a6;
    c->a.b[7] = a7;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E6E0(int a0, int a1, int a2, int a3, int a4, int a5)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[1] = a1;
    c->a.b[2] = a2;
    c->a.b[3] = a3;
    c->a.b[4] = a4;
    c->a.b[5] = a5;
    c->cmd = 2;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E778(int a0, int a1)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[1] = a1;
    c->cmd = 3;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E7D0(int a0)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->cmd = 4;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E818(int a0)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->cmd = 5;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E860(int a0, int a2)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[2] = a2;
    c->cmd = 6;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E8B8(int a0, int w1)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.w[1] = w1;
    c->cmd = 7;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E910(int track)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = track;
    c->cmd = 8;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E958(int w0, int w1, int w2)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.w[0] = w0;
    c->a.w[1] = w1;
    c->a.w[2] = w2;
    c->cmd = 19;
    func_0010E5C0();
    return c;
}

SdCmd *func_0010E9C0(int w0, int w3)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.w[0] = w0;
    c->a.w[3] = w3;
    c->cmd = 20;
    func_0010E5C0();
    return c;
}

int func_0010EA18(int track)
{
    return func_0010E5E0(func_0010E910(track));
}

int func_0010EA38(int a0, int a1, int src, int dst, int size)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[1] = a1;
    c->a.w[1] = src;
    c->a.w[2] = dst;
    c->a.w[3] = size;
    c->cmd = 9;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EAC0(int a0, int hd_addr, int hd_size, int bd_addr, int bd_size)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.w[1] = hd_addr;
    c->a.w[2] = hd_size;
    c->a.w[3] = bd_addr;
    c->a.w[4] = bd_size;
    c->cmd = 10;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EB48(int a1, int a2, int a3)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[1] = a1;
    c->a.b[2] = a2;
    c->a.b[3] = a3;
    c->cmd = 11;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EBB0(int a0, int a1, int addr, int size)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[1] = a1;
    c->a.w[1] = addr;
    c->a.w[2] = size;
    c->cmd = 12;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EC28(int a0, int a1, int a4)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[1] = a1;
    c->a.b[4] = a4;
    c->cmd = 13;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EC90(int a1)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[1] = a1;
    c->cmd = 15;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010ECD8(int a0, int a1)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[1] = a1;
    c->cmd = 17;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010ED30(int a0, int a4)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[0] = a0;
    c->a.b[4] = a4;
    c->cmd = 16;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010ED88(int a2)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[2] = a2;
    c->cmd = 14;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EDD0(int a2, int a3)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[2] = a2;
    c->a.b[3] = a3;
    c->cmd = 18;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EE28(int depth)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.h = depth << 8;
    c->cmd = 21;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EE70(int f)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.w[0] = f;
    c->cmd = 22;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EEB8(void)
{
    SdCmd *c;

    c = func_0010E530();
    c->cmd = 23;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EEF0(int l, int r)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.b[1] = l;
    D_00287BD0 = l;
    c->a.b[2] = r;
    D_00287BD4 = r;
    c->cmd = 24;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010EF58(void)
{
    return D_00287BD0;
}

int func_0010EF68(void)
{
    return D_00287BD4;
}

void func_0010EF78(void)
{
    func_001935F0(1, 0x8010, 0x980, 0x3FFF);
    func_001935F0(1, 0x8010, 0xA80, 0x3FFF);
    func_001935F0(1, 0x8010, 0x1180, 0x7FFE);
    func_001935F0(1, 0x8010, 0x1280, 0x7FFE);
}

void func_0010EFD8(SdInfo *info)
{
    func_001433A8("-----DumpSdinfo(%p)\n", info);
    func_001433A8("bd_addr:%08x,bd_size:%08x\n", info->bd_addr, info->bd_size);
    func_001433A8("hd_addr:%08x,hd_size:%08x\n", info->hd_addr, info->hd_size);
    func_001433A8("sq_addr:%08x,sq_size:%08x\n", info->sq_addr, info->sq_size);
    func_001433A8("track_id:%d\n", info->track_id);
    func_001433A8("hdbd_id:%d\n", info->hdbd_id);
    func_001433A8("sq_id:%d\n", info->sq_id);
}

void func_0010F070(int err, const char *file, int line)
{
    const char *s;

    if (err >= 0) {
        return;
    }
    switch (err) {
    case -100: s = "SCESK_EERROR_IN_ARGUMENT"; break;
    case -101: s = "SCESK_EINDEX_EXCEEDED"; break;
    case -102: s = "SCESK_EINVALID_ARGUMENT"; break;
    case -200: s = "SCESK_EERROR_IN_STATUS"; break;
    case -201: s = "SCESK_ENOT_BOUND"; break;
    case -202: s = "SCESK_EALREADY_BOUND"; break;
    case -299: s = "SCESK_EINVALID_STATUS"; break;
    case -300: s = "SCESK_EERROR_IN_RESOURCE"; break;
    case -301: s = "SCESK_ENOT_ALLOCATE"; break;
    case -302: s = "SCESK_ENOT_FREE"; break;
    case -303: s = "SCESK_ENOT_START"; break;
    case -304: s = "SCESK_ENOT_STOP"; break;
    case -310: s = "SCESK_ECOMMAND_NOT_FOUND"; break;
    case -400: s = "SCESK_EERROR_IN_CSL"; break;
    case -401: s = "SCESK_ECSL_INIT"; break;
    case -402: s = "SCESK_ECSL_LOAD"; break;
    default: s = "UNKOWN"; break;
    }
    func_001433A8("%s:%d Sound Error(%d:%s)\n", file, line, err, s);
}

const char *func_0010F210(int type)
{
    switch (type) {
    case 0: return "MIDI";
    case 1: return "SONG";
    case 2: return "SESQ";
    case 3: return "MSIN";
    }
    return "????";
}

#ifdef NON_MATCHING /* two loop-invariant constants (0x7FFFFFFF and 'o') are loaded in the other order */
void func_0010F278(void)
{
    SpuBlk *b;
    int nl;
    int use;
    int free;
    int maxfree;
    int used;

    nl = 2;
    b = D_002876B8;
    if (D_001D7858) {
        D_001D7858 = 0;
        D_002876B0 = b->size;
    }
    free = 0;
    use = 0;
    func_001433A8("----------spu2mem dump\n");
    maxfree = -1;
    for (; b < &D_002876B8[33]; b++) {
        if (b->u.w == 0) {
            nl = 0;
            func_001433A8("*");
        } else {
            if (nl == 0) {
                func_001433A8("\n");
            }
            used = (b->u.w >> 31) ^ 1;
            nl = 1;
            func_001433A8("%c[%08x-%08x:%08x]\n", used ? 'o' : 'x', b->u.f.addr, b->u.f.addr + b->size, b->size);
            if (used) {
                use += b->size;
            } else {
                free += b->size;
                maxfree = maxfree < b->size ? b->size : maxfree;
            }
        }
    }
    if (nl == 0) {
        func_001433A8("\n");
    }
    func_001433A8("use:%08x(%d%%),free:%08x(%d%%),maxfree:%08x\n", use, use * 100 / D_002876B0, free,
                  free * 100 / D_002876B0, maxfree);
}
#else
INCLUDE_ASM("asm/nonmatchings/sound", func_0010F278);
#endif
int func_0010F448(int cmd, int *a)
{
    int ret;

    switch (cmd) {
    default:
#line 1511
        ASSERT(0);
    case 27:
        ret = func_001ACE68(a[0], 0xE5, a[1], a[2]);
        break;
    case 28:
        ret = func_001ACE68(a[0], 0xEF, a[1], a[2]);
        break;
    case 25:
        ret = func_001ACE68(a[0], 0xE1, a[1], a[2]);
        break;
    case 26:
        ret = func_001ACE68(a[0], 0xE2, a[1]);
        break;
    case 29:
        ret = func_001ACE68(a[0], 0xEC, a[1]);
        break;
    case 30:
        ret = func_001ACE68(a[0], 0xED, a[1]);
        break;
    }
    return ret;
}

SdCmd *func_0010F520(int w0, int w1, int w2)
{
    SdCmd *c;

    c = func_0010E530();
    c->a.w[0] = w0;
    c->a.w[1] = w1;
    c->a.w[2] = w2;
    return c;
}

int func_0010F570(int w0, int w1)
{
    SdCmd *c;

    c = func_0010F520(w0, w1, 0);
    c->cmd = 29;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010F5A8(int w0, int w1)
{
    SdCmd *c;

    c = func_0010F520(w0, w1, 0);
    c->cmd = 30;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010F5E0(int w0, int w1, int w2)
{
    SdCmd *c;

    c = func_0010F520(w0, w1, w2);
    c->cmd = 27;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010F618(int w0, int w1, int w2)
{
    SdCmd *c;

    c = func_0010F520(w0, w1, w2);
    c->cmd = 28;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010F650(int w0, int w1, int w2)
{
    SdCmd *c;

    c = func_0010F520(w0, w1, w2);
    c->cmd = 25;
    func_0010E5C0();
    return func_0010E5E0(c);
}

int func_0010F688(int w0, int w1)
{
    SdCmd *c;

    c = func_0010F520(w0, w1, 0);
    c->cmd = 26;
    func_0010E5C0();
    return func_0010E5E0(c);
}

void func_0010F6C0(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        func_0010D638(&D_00287BE8[i]);
        D_00287BE8[i].buf = D_00287D18[i];
        D_00288310[i] = 0;
    }
    func_0010FA98(D_001D7868);
    func_00110488(D_00288320, D_00287BE8);
}

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FDFA8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FDFB8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FDFC8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FDFD8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FDFE8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FDFF8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE000);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE008);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE018);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE028);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE038);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE048);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE058);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE068);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE078);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE088);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE098);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE0A8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE0B8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE0C8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE0D8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE0E8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE0F8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE108);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE118);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE128);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE138);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE148);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE158);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE168);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE178);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE188);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE198);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE1A8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE1B8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE1C8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE1D8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE1E8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE1F8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE208);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE218);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE228);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE238);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE248);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE258);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE268);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE278);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE288);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE298);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE2A8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE2B8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE2C8);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE2D0);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE2E0);

INCLUDE_RODATA("asm/nonmatchings/sound", D_001FE2F0);

void func_0010F778(void)
{
    int i;

    func_00110500(D_00288320);
    for (i = 0; i < 4; i++) {
        if (i != 0 && D_00288310[i] != 0) {
            func_001433A8("SE[%d]が解放されていません\n", i);
        }
        func_0010FB98(&D_00287BE8[i]);
    }
}
