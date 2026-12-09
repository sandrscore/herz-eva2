/* Movie player: the audio decoder (SPU2 stream through an IOP ring buffer), the video
 * decoder, the stream reader and the display. */
#include "common.h"

#define NULL ((void *)0)

typedef unsigned int u_long128 __attribute__((mode(TI)));

/* Audio stream header (40 bytes: the "SShd" block, then the "SSbd" block header). */
typedef struct AudioHdr {
    char id[4];                     /* "SShd" */
    int size;
    int type;                       /* 0 PCM big endian, 1 PCM little endian, 2 ADPCM */
    int rate;
    int ch;
    int interSize;
    int loopStart;
    int loopEnd;
    char bodyId[4];                 /* "SSbd" */
    int bodySize;
} AudioHdr;

/* Audio decoder state. */
typedef struct AudioDec {
    int state;                      /* +0x00 0 header, 1 preset, 2 playing, 3 paused */
    AudioHdr hdr;                   /* +0x04 */
    int hdrCount;                   /* +0x2C */
    unsigned char *data;            /* +0x30 EE ring buffer */
    int put;                        /* +0x34 */
    int count;                      /* +0x38 bytes waiting */
    int size;                       /* +0x3C */
    int totalBytes;                 /* +0x40 */
    int iopBuff;                    /* +0x44 */
    int iopBuffSize;                /* +0x48 */
    int iopLastPos;                 /* +0x4C */
    int iopPausePos;                /* +0x50 */
    int totalBytesSent;             /* +0x54 */
    int iopZero;                    /* +0x58 */
    int iopZeroSize;                /* +0x5C */
} AudioDec;

/* The movie player's buffers. */
typedef struct Movie {
    void *mpegBuff;                 /* +0x00 */
    int mpegBuffSize;               /* +0x04 */
    void *rgb32;                    /* +0x08 decoded picture */
    void *path3tag;                 /* +0x0C two upload chains */
    unsigned char *demux;           /* +0x10 */
    int demuxSize;                  /* +0x14 */
    unsigned char *audio;           /* +0x18 */
    int audioSize;                  /* +0x1C */
    int iopBuff;                    /* +0x20 */
    int iopBuffSize;                /* +0x24 */
    void *zero;                     /* +0x28 */
    int iopZero;                    /* +0x2C */
} Movie;
extern Movie D_0031F868;

/* libmpeg decoder (fields from use). */
typedef struct Mpeg {
    int width;
    int height;
    int frameCount;
    char unkC[0x44];
} Mpeg;

/* libgraph display environment. */
typedef struct GsDispfb {
    unsigned long FBP : 9;
    unsigned long FBW : 6;
    unsigned long PSM : 5;
    unsigned long pad20 : 12;
    unsigned long DBX : 11;
    unsigned long DBY : 11;
    unsigned long pad54 : 10;
} GsDispfb;

typedef struct GsDispEnv {
    unsigned long pmode;
    unsigned long smode2;
    GsDispfb dispfb;
    unsigned long display;
    unsigned long bgcolor;
} GsDispEnv;

extern int D_001D3910;                                          /* debug flags */
extern AudioDec D_0031FCC8;
extern int D_0031FCC0;                                          /* audio started */
extern int (*D_0031FD28)(void *buf, int size);                  /* movie read */
extern int D_0031FD2C;
extern int D_00323D40;
extern u_long128 *D_00323D44;                                   /* two upload chains */
/* The IPU ring buffer. */
extern unsigned char *D_00323D48;                               /* start */
extern int D_00323D4C;                                          /* size */
extern unsigned char *D_00323D50;                               /* write */
extern unsigned char *D_00323D54;                               /* DMA start */
extern unsigned char *D_00323D58;                               /* DMA end */
extern unsigned char D_0031FD40[0x4000];                        /* file read buffer */
extern unsigned int D_0031F8C0[256];                            /* one 16x16 block */

#define UNCACHED(p) ((void *)(((unsigned int)(p) & 0x0FFFFFFF) | 0x20000000))

/* libcdvd file. */
typedef struct CdlFile {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} CdlFile;

typedef struct CdRMode {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} CdRMode;

/* The open movie file. */
typedef struct StrFile {
    int isOnCD;                     /* +0x00 */
    int size;                       /* +0x04 */
    CdlFile fp;                     /* +0x08 */
    unsigned int iopBuf;            /* +0x2C CD stream buffer */
    int fd;                         /* +0x30 */
} StrFile;
extern StrFile D_00323D60;
extern int D_001F1480;                                          /* host read pending */
extern const char D_00215280[];                                 /* _ctype_ (newlib) */
#define islower(c) ((D_00215280 + 1)[(int)(c)] & 2)

/* libmpeg callback data. */
typedef struct MpegCbStr {
    int type;
    Mpeg *mp;
    unsigned char *data;            /* +0x08 */
    int len;                        /* +0x0C */
} MpegCbStr;

typedef struct MpegCbErr {
    int type;
    char *msg;                      /* +0x04 */
} MpegCbErr;

typedef struct SifDma {
    void *data;
    int addr;
    int size;
    int mode;
} SifDma;

extern int func_001433A8(const char *fmt, ...);                /* debug print */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001935F0();                                     /* sceSdRemote */
extern void func_0019A520(int n);                               /* FlushCache */
extern int func_0019A660(SifDma *d, int n);                     /* sceSifSetDma */
extern int func_0019A640(int id);                               /* sceSifDmaStat */
extern void *func_0014A790(int align, int size);                /* memalign */
extern int func_001A0D40(int size);                             /* sceSifAllocIopHeap */
extern void func_001A0EA8(int p);                               /* sceSifFreeIopHeap */
extern void func_0014A530(void *p);                             /* free */
extern char *func_001BC298(const char *s, int c);               /* strchr */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
extern int func_001BE594(const char *a, const char *b);         /* strcmp */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_00196AA0(int bufmax, int bankmax, int iopbuf);  /* sceCdStInit */
extern int func_001958C0(CdlFile *fp, const char *name);        /* sceCdSearchFile */
extern int func_00196AD0(unsigned int lsn, CdRMode *mode);      /* sceCdStStart */
extern int func_00196B68(void);                                 /* sceCdStStop */
extern int func_00196BA0(int sectors, void *buf, int mode, unsigned int *err); /* sceCdStRead */
extern int func_0019DF00(const char *name, int flags);          /* sceOpen */
extern int func_0019E188(int fd);                               /* sceClose */
extern int func_0019E308(int fd, int offset, int whence);       /* sceLseek */
extern int func_0019E540(int fd, void *buf, int n);             /* sceRead */
extern int func_0019EA60(int fd, int req, void *arg);           /* sceIoctl */
extern void *func_001BCF94(void *dst, const void *src, int n);  /* memcpy */
extern int func_001A3D88(Mpeg *mp, unsigned char *p, int n);    /* sceMpegDemuxPss */
extern int func_00143678(const char *name, int arg);            /* host file open */
extern int func_00143740(void *buf, int size);                  /* host file read */
extern int func_001436F0(void);                                 /* host file close */
extern int func_0019AD80(int cause);                            /* DisableIntc */
extern int func_0019ADE8(int cause);                            /* EnableIntc */
extern void func_00196F80(int a, int b, int c, int d);          /* sceGsResetGraph */
extern void func_00197120(void);                                /* sceGsResetPath */
extern void func_00197238(GsDispEnv *e, int psm, int w, int h, int dx, int dy); /* sceGsSetDefDispEnv */
extern void func_001975B0(GsDispEnv *e);                        /* sceGsPutDispEnv */
extern int func_00197A10(int a);                                /* sceGsSyncV */
extern void func_00197AA8(int a, int b);                        /* sceGsSyncPath */
extern void func_001A4610(void);                                /* sceMpegInit */
extern void func_001A46C0(Mpeg *mp, void *buf, int size);       /* sceMpegCreate */
extern void func_001A3DA8(Mpeg *mp, int type, int ch, void *cb, void *data); /* sceMpegAddStrCallback */
extern void func_001A4B10(Mpeg *mp, int type, void *cb, void *data);  /* sceMpegAddCallback */
extern int func_001A4918(Mpeg *mp, void *rgb32, int mbcount);   /* sceMpegGetPicture */
extern int func_001A4A40(Mpeg *mp);                             /* sceMpegIsEnd */
extern void func_001A4A60(Mpeg *mp);                            /* sceMpegReset */
extern void func_001A48D0(Mpeg *mp);                            /* sceMpegDelete */

void func_00183C20(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos);
int func_00183CE8(int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1);
int func_00183E50(int iop, void *ee, int size);
void func_00183EC0(int vol);
void func_00183F28(int vol);
void func_00183758(AudioDec *ad);
void func_001837D8(AudioDec *ad);
void func_00183FE0(void *tags, unsigned char *image, int step, int x, int y, int w, int h);
void func_00184248(unsigned long *p, unsigned int spr, unsigned int addr, unsigned int irq,
                   unsigned int id, unsigned int pce, unsigned int qwc);
void func_00184298(void *p, long regs, int nreg, int flg, int prim, int pre, int eop, int nloop);
void func_001842E8(void *p, int addr, long data);
void func_00184318(void *p, int dbp, int dbw, int dpsm);
void func_00184348(void *p, int dir, int dsax, int dsay);
void func_00184378(void *p, unsigned int rrw, int rrh);
void func_001843A0(void *p, unsigned int xdir);
void *func_00184400(int size, const char *name);
int func_00184498(int size, const char *name);
void func_00184710(int (*read)(void *buf, int size), Movie *m);
int func_00184C00(Mpeg *mp, MpegCbStr *cb, void *data);
int func_00184D48(Mpeg *mp, MpegCbStr *cb, void *data);
int func_00184E18(Mpeg *mp, void *cb, void *data);
int func_00184F80(Mpeg *mp, void *cb, void *data);
int func_00185000(Mpeg *mp, MpegCbErr *cb, void *data);
int func_00185038(Mpeg *mp, int wait);
void func_001838A0(AudioDec *ad, unsigned char **p1, int *n1, unsigned char **p2, int *n2);
void func_00183948(AudioDec *ad, int size);
void func_00183FA8(void *tags, unsigned char *image, int x, int y, int w, int h);
void func_001850F8(int a);
int func_00185188(const char *name);
int func_00185498(void);
int func_001854F0(void *buf, int size);
int func_00183A70(AudioDec *ad);
int func_00183A58(AudioDec *ad);
void func_00183840(AudioDec *ad);
void func_00183858(AudioDec *ad);
void func_00183F70(void *tags, unsigned char *image, int x, int y, int w, int h);
void func_001843C0(void *tag);
int func_00183668(void);

/* A model viewer (0x234 bytes): camera, root, two models and three lights. */
typedef struct HHLight HHLight;
typedef struct ViewVec { float v[4]; } ViewVec;                 /* word-aligned copy */

typedef struct ViewLight {
    ViewVec dir;
    ViewVec color;
} ViewLight;

typedef struct Viewer {
    HHObject *camera;               /* +0x000 */
    HHObject *root;                 /* +0x004 */
    HHObject *model[2];             /* +0x008 */
    int i10, i14;
    float f18;                      /* +0x018 (not int: the clear schedules as another type) */
    int i1C;                        /* +0x01C */
    int i20;                        /* +0x020 */
    int i24, i28;
    int i2C;                        /* +0x02C */
    char pad30[0xA4 - 0x30];
    int iA4;                        /* +0x0A4 */
    int iA8;                        /* +0x0A8 */
    int iAC;                        /* +0x0AC */
    char padB0[0x10];
    char sel[3];                    /* +0x0C0 */
    char cur;                       /* +0x0C3 */
    char use[3];                    /* +0x0C4 light in use */
    char ambientOn;                 /* +0x0C7 */
    ViewVec color[3];               /* +0x0C8 */
    ViewVec ambient;                /* +0x0F8 */
    HHLight *light[3];              /* +0x108 */
    HHObject *arrow[3];             /* +0x114 */
    char pad120[0x14];
    char b134;                      /* +0x134 */
    char pad135[0x234 - 0x135];
} Viewer;

/* The scene's lights. */
typedef struct HHScene {
    int i0;
    HHLight *light[3];              /* +0x04 */
    HHLight *ambient;               /* +0x10 */
} HHScene;

extern ViewLight D_001F1490[3];                                 /* default lights */
extern ViewVec D_001F14F0;                                      /* default ambient */
extern ViewVec D_001F1500;                                      /* root position */
extern ViewVec D_001F1510;                                      /* camera position */
extern ViewVec D_001F1520;                                      /* light off (black) */
extern float D_001F1530[];                                      /* arrow triangle */

extern HHObject *hhObjectCreate(void);
extern void hhObjectDestroy(HHObject *obj);
extern void hhObjectEulerSet(HHObject *self, int x, int y, int z);
extern HHObject *func_00112B20(void);                           /* camera create */
extern void func_00112CB8(HHObject *camera, int angle);         /* camera field of view */
extern void func_00112DA0(HHObject *camera, HHObject *target);  /* camera target */
extern HHObject *func_0011DDA0();                               /* model create */
extern HHLight *func_00117AE0(float *dir);                      /* light create */
extern void hhLightColorSet(HHLight *self, float *col);
extern void hhLightColorRGBSet(HHLight *self, float r, float g, float b);
extern void hhLightDirectionSet(HHLight *self, float *dir);
extern void func_00117CD8(HHLight *self, float *dir);           /* light direction get */
extern void func_00198988(sceVu0FVECTOR v0, sceVu0FVECTOR v1);  /* sceVu0Normalize */
extern HHScene *func_00139138(void);                            /* current scene */
extern void func_00139158(HHScene *scene, HHObject *camera);    /* scene camera set */
extern void func_001213D8(HHObject *obj, int show);
extern void func_00122A40(HHObject *self, int layer);
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFTri(HHObject *prim, float *tri, unsigned int col);
extern void func_00189160(Viewer *v);
extern void func_00189178(Viewer *v);
extern void func_001892A0(Viewer *v);
extern void func_00189308(Viewer *v);

static inline void view_pos_set(HHObject *obj, ViewVec *pos)
{
    *(ViewVec *)obj->pos = *pos;
    obj->flags |= 0x440000;
}

void func_00185930(Viewer *v);
void func_00185A60(Viewer *v);
void func_00185B20(Viewer *v);
void func_00185B58(Viewer *v);
void func_00185BB0(Viewer *v);
void func_00185CA0(Viewer *v, int no);
void func_00185D30(HHObject *arrow, HHLight *light);
HHObject *func_00185DC8(HHLight *light);

int func_00183698(AudioDec *ad, unsigned char *buf, int size, int iopbuf, int iopsize,
                  void *work, int a, int n)
{
    ad->data = buf;
    ad->size = size;
    ad->iopBuffSize = iopsize;
    ad->iopBuff = iopbuf;
    ad->iopZero = a;
    ad->iopZeroSize = n;
    ad->state = 0;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
    func_001BD148(work, 0, n);
    func_00183E50(ad->iopZero, work, n);
    func_00183EC0(0x3FFF);
    return 1;
}

int func_00183738(void)
{
    func_00183EC0(0);
    return 1;
}

void func_00183758(AudioDec *ad)
{
    ad->state = 3;
    func_00183F28(0);
    ad->iopPausePos = (func_001935F0(1, 0x80E0, 0, 2, 0, 0) & 0xFFFFFF) - ad->iopBuff;
    func_001935F0(1, 0x80D0, 0, 0, ad->iopZero, 0x4000, ad->iopZeroSize);
}

void func_001837D8(AudioDec *ad)
{
    func_00183F28(0x7FFF);
    func_001935F0(1, 0x80E0, 0, 0x13, ad->iopBuff, ad->iopBuffSize / 1024 * 1024, ad->iopBuff + ad->iopPausePos);
    ad->state = 2;
}

void func_00183840(AudioDec *ad)
{
    func_001837D8(ad);
}

void func_00183858(AudioDec *ad)
{
    func_00183758(ad);
    ad->state = 0;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
}

/* The free space to fill: up to two pieces (p1, n1) and (p2, n2). */
void func_001838A0(AudioDec *ad, unsigned char **p1, int *n1, unsigned char **p2, int *n2)
{
    int a, b, hp, rd;

    if (ad->state == 0) {
        hp = ad->hdrCount;
        *n1 = 40 - hp;
        *p1 = (unsigned char *)&ad->hdr + hp;
        *n2 = ad->size;
        *p2 = ad->data;
        return;
    }
    rd = ad->put;
    a = ad->size - rd;
    b = ad->size - ad->count;
    if (a >= b) {
        *n1 = b;
        *p1 = ad->data + rd;
        *n2 = 0;
        *p2 = NULL;
        return;
    }
    *n1 = a;
    *p1 = ad->data + rd;
    *p2 = ad->data;
    *n2 = b - (ad->size - ad->put);
}

/* Commits size bytes written after func_001838A0; prints the header once it is complete. */
void func_00183948(AudioDec *ad, int size)
{
    int n;

    if (ad->state == 0) {
        n = 40 - ad->hdrCount;
        if (size < n)
            n = size;
        ad->hdrCount += n;
        size -= n;
        if (ad->hdrCount >= 40) {
            ad->state = 1;
            func_001433A8("-------- audio information --------------------\n");
            func_001433A8("[%c%c%c%c]\n"
                          "header size:                            %d\n"
                          "type(0:PCM big, 1:PCM little, 2:ADPCM): %d\n"
                          "sampling rate:                          %dHz\n"
                          "channels:                               %d\n"
                          "interleave size:                        %d\n"
                          "interleave start block address:         %d\n"
                          "interleave end block address:           %d\n",
                          ad->hdr.id[0], ad->hdr.id[1], ad->hdr.id[2], ad->hdr.id[3],
                          ad->hdr.size, ad->hdr.type, ad->hdr.rate, ad->hdr.ch,
                          ad->hdr.interSize, ad->hdr.loopStart, ad->hdr.loopEnd);
            func_001433A8("[%c%c%c%c]\n"
                          "data size:                              %d\n",
                          ad->hdr.bodyId[0], ad->hdr.bodyId[1], ad->hdr.bodyId[2], ad->hdr.bodyId[3],
                          ad->hdr.bodySize);
        }
    }
    ad->put = (ad->put + size) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}

/* The IOP buffer has been filled once. */
int func_00183A58(AudioDec *ad)
{
    return ad->totalBytesSent >= ad->iopBuffSize;
}

/* Sends what fits of the EE buffer to the IOP buffer; returns the bytes sent. */
int func_00183A70(AudioDec *ad)
{
    int pd0, d0, pd1, d1;
    int pos, s, cnt, len0, len1;
    unsigned char *ps0, *ps1;
    int ret = 0;

    switch (ad->state) {
    case 0:
        return 0;
    case 1:
        pos = ad->totalBytesSent % ad->iopBuffSize;
        pd0 = ad->iopBuff + pos;
        d0 = ad->iopBuffSize - ad->totalBytesSent;
        pd1 = 0;
        d1 = 0;
        break;
    case 2:
        pos = (func_001935F0(1, 0x8100, 0) & 0xFFFFFF) - ad->iopBuff;
        func_00183C20(&pd0, &d0, &pd1, &d1, ad, pos);
        break;
    case 3:
        return 0;
    }
    s = (ad->put - ad->count + ad->size) % ad->size;
    cnt = ad->count / 1024 * 1024;
    ps0 = ad->data + s;
    ps1 = ad->data;
    len0 = ad->size - s < cnt ? ad->size - s : cnt;
    len1 = cnt - len0;
    if (d0 + d1 >= 1024 && len0 + len1 >= 1024)
        ret = func_00183CE8(pd0, d0, pd1, d1, ps0, len0, ps1, len1);
    ad->count -= ret;
    ad->totalBytesSent += ret;
    ad->iopLastPos = (ad->iopLastPos + ret) % ad->iopBuffSize;
    return ret;
}

/* The free area of the IOP ring buffer, in whole kilobytes, given its play position. */
void func_00183C20(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos)
{
    int len = (pos + ad->iopBuffSize - ad->iopLastPos - 1024) % ad->iopBuffSize;

    if (pos - ad->iopLastPos >= 0 && pos - ad->iopLastPos < 1024) {
        *pd0 = ad->iopBuff;
        *d0 = 0;
        *pd1 = ad->iopBuff;
        *d1 = 0;
        return;
    }
    len = len / 1024 * 1024;
    if (ad->iopBuffSize - ad->iopLastPos >= len) {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = len;
        *pd1 = 0;
        *d1 = 0;
        return;
    }
    *pd0 = ad->iopBuff + ad->iopLastPos;
    *d0 = ad->iopBuffSize - ad->iopLastPos;
    *pd1 = ad->iopBuff;
    *d1 = len - (ad->iopBuffSize - ad->iopLastPos);
}

/* Copies two EE pieces into two IOP pieces; returns the bytes copied. */
int func_00183CE8(int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1)
{
    int diff;

    if (d0 + d1 < s0 + s1) {
        diff = s0 + s1 - (d0 + d1);
        if (diff >= s1) {
            s0 -= diff - s1;
            s1 = 0;
        } else {
            s1 -= diff;
        }
    }
    if (d0 <= s0) {
        func_00183E50(pd0, ps0, d0);
        func_00183E50(pd1, ps0 + d0, s0 - d0);
        func_00183E50(pd1 + s0 - d0, ps1, s1);
    } else if (s1 >= d0 - s0) {
        func_00183E50(pd0, ps0, s0);
        func_00183E50(pd0 + s0, ps1, d0 - s0);
        func_00183E50(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
    } else {
        func_00183E50(pd0, ps0, s0);
        func_00183E50(pd0 + s0, ps1, s1);
    }
    return s0 + s1;
}

/* EE to IOP DMA, waiting for it to finish. */
int func_00183E50(int iop, void *ee, int size)
{
    SifDma d;
    int id;

    if (size <= 0)
        return 0;
    d.data = ee;
    d.addr = iop;
    d.size = size;
    d.mode = 0;
    func_0019A520(0);
    id = func_0019A660(&d, 1);
    while (func_0019A640(id) >= 0)
        ;
    return size;
}

/* Master volume of both cores. */
void func_00183EC0(int vol)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_001935F0(1, 0x8010, i | 0x980, vol);
        func_001935F0(1, 0x8010, i | 0xA80, vol);
    }
}

/* Input volume of core 0. */
void func_00183F28(int vol)
{
    func_001935F0(1, 0x8010, 0xF80, vol);
    func_001935F0(1, 0x8010, 0x1080, vol);
}

void func_00183F70(void *tags, unsigned char *image, int x, int y, int w, int h)
{
    func_00183FE0(tags, image, 0x400, x, y, w, h);
}

void func_00183FA8(void *tags, unsigned char *image, int x, int y, int w, int h)
{
    func_00183FE0(tags, image, 0, x, y, w, h);
}

/* DMA chain that uploads a w x h picture to the GS at (x, y), one 16x16 macroblock per
 * transfer; step is the picture's bytes per macroblock (0 repeats one block). */
void func_00183FE0(void *tags, unsigned char *image, int step, int x, int y, int w, int h)
{
    unsigned long *p = (unsigned long *)(((unsigned int)tags & 0x0FFFFFFF) | 0x20000000);
    int mbx = w >> 4;
    int mby = h >> 4;
    int i, j, eop;

    func_00184248(p, 0, 0, 0, 1, 0, 3);
    p += 2;
    func_00184298(p, 0xE, 1, 0, 0, 0, 0, 2);
    p += 2;
    func_00184318(p, 0, 10, 0);
    p += 2;
    func_00184378(p, 16, 16);
    p += 2;
    for (j = 0; j < mbx; j++) {
        for (i = 0; i < mby; i++) {
            eop = i == mby - 1 && j == mbx - 1;
            func_00184248(p, 0, 0, 0, 1, 0, 4);
            p += 2;
            func_00184298(p, 0xE, 1, 0, 0, 0, 0, 2);
            p += 2;
            func_00184348(p, 0, x + j * 16, y + i * 16);
            p += 2;
            func_001843A0(p, 0);
            p += 2;
            func_00184298(p, 0, 0, 2, 0, 0, eop, 0x40);
            p += 2;
            func_00184248(p, 0, (unsigned int)image & 0x0FFFFFFF, 0, 3, 0, 0x40);
            p += 2;
            image += step;
        }
    }
    do {
        func_00184248(p, 0, 0, 0, 7, 0, 0);     /* end tag; not a tail call */
    } while (0);
}

/* DMA tag. */
void func_00184248(unsigned long *p, unsigned int spr, unsigned int addr, unsigned int irq,
                   unsigned int id, unsigned int pce, unsigned int qwc)
{
    *p = (unsigned long)spr << 63 | (unsigned long)(addr & ~0xF) << 32 | (unsigned long)irq << 31 |
         (unsigned long)id << 28 | (unsigned long)pce << 26 | (unsigned long)qwc;
}

/* GIF tag. */
void func_00184298(void *p, long regs, int nreg, int flg, int prim, int pre, int eop, int nloop)
{
    int *w = p;

    w[0] = eop << 15 | nloop;
    w[1] = pre << 14 | prim << 15 | flg << 26 | nreg << 28;
    w[2] = regs & 0xFFFFFFFF;
    w[3] = regs >> 32;
}

/* A+D register write. */
void func_001842E8(void *p, int addr, long data)
{
    int *w = p;

    w[2] = addr;
    w[1] = data >> 32;
    w[0] = data & 0xFFFFFFFF;
    w[3] = 0;
}

/* BITBLTBUF. */
void func_00184318(void *p, int dbp, int dbw, int dpsm)
{
    func_001842E8(p, 0x50, (long)dpsm << 56 | (long)dbw << 48 | (long)dbp << 32);
}

/* TRXPOS. */
void func_00184348(void *p, int dir, int dsax, int dsay)
{
    func_001842E8(p, 0x51, (long)dir << 59 | (long)dsay << 48 | (long)dsax << 32);
}

/* TRXREG. */
void func_00184378(void *p, unsigned int rrw, int rrh)
{
    func_001842E8(p, 0x52, (long)rrh << 32 | (unsigned long)rrw);
}

/* TRXDIR. */
void func_001843A0(void *p, unsigned int xdir)
{
    func_001842E8(p, 0x53, (unsigned long)xdir);
}

/* Starts a GIF (channel 2) DMA chain. */
void func_001843C0(void *tag)
{
    *(volatile int *)0x1000A030 = (int)tag & 0x0FFFFFFF;
    *(volatile int *)0x1000A020 = 0;
    *(volatile int *)0x1000A000 = 0x105;
}

/* EE memory or a hang. */
void *func_00184400(int size, const char *name)
{
    void *p = func_0014A790(0x40, size);

    if (p == NULL) {
        func_001433A8("Cannot allocate %d bytes of EE memory for %s\n", size, name);
        for (;;)
            ;
    }
    func_001433A8("Allocated %7d bytes of  EE memory for %s\n", size, name);
    return p;
}

/* IOP memory or a hang. */
int func_00184498(int size, const char *name)
{
    int p = func_001A0D40(size);

    if (p == 0) {
        func_001433A8("Cannot allocate %d bytes of IOP memory for %s\n", size, name);
        for (;;)
            ;
    }
    func_001433A8("Allocated %7d bytes of IOP memory for %s\n", size, name);
    return p;
}

void func_00184528(void)
{
    D_0031F868.mpegBuff = func_00184400(0x152F6C, "mpeg work area");
    D_0031F868.mpegBuffSize = 0x152F6C;
    D_0031F868.rgb32 = func_00184400(0x12C000, "rgb32 buffer");
    D_0031F868.path3tag = func_00184400(0x38600, "path 3 tags");
    D_0031F868.demux = func_00184400(0x30000, "demux buffer");
    D_0031F868.demuxSize = 0x30000;
    D_0031F868.audio = func_00184400(0xC000, "audio buffer");
    D_0031F868.audioSize = 0xC000;
    D_0031F868.iopBuff = func_00184498(0x6000, "audio buffer");
    D_0031F868.iopBuffSize = 0x6000;
    D_0031F868.zero = func_00184400(0x800, "zero buffer");
    D_0031F868.iopZero = func_00184498(0x800, "zero buffer");
}

void func_00184628(void)
{
    func_0014A530(D_0031F868.mpegBuff);
    func_0014A530(D_0031F868.rgb32);
    func_0014A530(D_0031F868.path3tag);
    func_0014A530(D_0031F868.demux);
    func_0014A530(D_0031F868.audio);
    func_001A0EA8(D_0031F868.iopBuff);
    func_0014A530(D_0031F868.zero);
    func_001A0EA8(D_0031F868.iopZero);
}

/* Plays a movie file: from the host with debug flag 4, otherwise from the disc. */
void func_00184688(const char *name)
{
    if (D_001D3910 & 4) {
        if (func_00143678(name, 0) == 0) {
            func_00184710(func_00143740, &D_0031F868);
            func_001436F0();
        }
    } else {
        if (func_00185188(name)) {
            func_00184710(func_001854F0, &D_0031F868);
            func_00185498();
        }
    }
}

#ifdef NON_MATCHING /* the original moves the GetPicture error block (print and hang) out of the loop, before its body; everything else matches */
/* Decodes and shows the movie until it ends or the player skips it. */
void func_00184710(int (*read)(void *buf, int size), Movie *m)
{
    Mpeg mp;
    GsDispEnv disp;
    int intr;
    int odd = 1;
    int x, y;

    intr = func_0019AD80(2);
    func_001935F0(1, 0x8070, 2, 0);
    func_00196F80(0, 1, 2, 0);
    func_00197120();
    D_00323D44 = m->path3tag;
    func_001A4610();
    func_00183698(&D_0031FCC8, m->audio, m->audioSize, m->iopBuff, m->iopBuffSize, m->zero,
                  m->iopZero, 0x800);
    D_0031FCC0 = 0;
    func_001850F8(0);
    func_001850F8(0);
    func_001A46C0(&mp, m->mpegBuff, m->mpegBuffSize);
    func_001A3DA8(&mp, 0, 0, func_00184C00, NULL);
    func_001A3DA8(&mp, 2, 0, func_00184D48, NULL);
    func_001A4B10(&mp, 1, func_00184E18, NULL);
    func_001A4B10(&mp, 4, func_00184F80, NULL);
    func_001A4B10(&mp, 0, func_00185000, NULL);
    D_00323D40 = 0;
    D_00323D48 = m->demux;
    D_00323D4C = m->demuxSize;
    D_00323D50 = m->demux + 16;
    D_00323D54 = m->demux;
    D_00323D58 = m->demux + 16;
    D_0031FD28 = read;
    while (func_00185038(&mp, 1))
        ;
    func_00197238(&disp, 0, 0x200, 0x1C0, 0, 0);
    disp.dispfb.DBX = 64;
    disp.dispfb.DBY = 16;
    disp.dispfb.FBW = 10;
    func_001975B0(&disp);
    while (func_00197A10(0) == 1)
        ;
    while (!func_001A4A40(&mp)) {
        *(volatile int *)0x10000010 = 0x83;
        *(volatile int *)0x10000000 = 0;
        if (func_001A4918(&mp, m->rgb32, 1200) < 0) {
            func_001433A8("sceMpegGetPicture failed\n");
            for (;;)
                ;
        }
        if (mp.frameCount == 0) {
            x = (640 - mp.width) / 2;
            y = (480 - mp.height) / 2;
            func_00183F70(D_00323D44, m->rgb32, x, y, mp.width, mp.height);
            func_00183F70(D_00323D44 + 0x1C30, m->rgb32, x, y + 480, mp.width, mp.height);
            D_0031FD2C = (float)mp.width * mp.height * 0.000151f;
        }
        func_00197AA8(0, 0);
        func_001843C0(odd ? D_00323D44 + 0x1C30 : D_00323D44);
        func_00183A70(&D_0031FCC8);
        if (!D_0031FCC0 && func_00183A58(&D_0031FCC8)) {
            func_00183840(&D_0031FCC8);
            D_0031FCC0 = 1;
        }
        while (*(volatile unsigned int *)0x10000000 < 500)
            func_00185038(&mp, 0);
        while (func_00197A10(0) == 1)
            ;
        if (func_00183668())
            break;
        if (odd) {
            odd = 0;
            disp.dispfb.FBP = 0x96;
        } else {
            odd = 1;
            disp.dispfb.FBP = 0;
        }
        func_001975B0(&disp);
    }
    func_00183858(&D_0031FCC8);
    func_001A4A60(&mp);
    func_001A48D0(&mp);
    func_001850F8(0);
    func_001850F8(0);
    func_001935F0(1, 0x8070, 2, 1);
    if (intr)
        func_0019ADE8(2);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184710);
#endif

/* Video stream callback: copies the demuxed data into the IPU ring buffer. */
int func_00184C00(Mpeg *mp, MpegCbStr *cb, void *data)
{
    int free = D_00323D54 - D_00323D50;
    int over;

    if (free < 0)
        free += D_00323D4C;
    if (free == 0 && D_00323D54 == D_00323D58)
        free = D_00323D4C;
    if (free < cb->len)
        return 0;
    over = D_00323D50 - D_00323D48 + cb->len - D_00323D4C;
    if (over > 0) {
        func_001BCF94(UNCACHED(D_00323D50), cb->data, cb->len - over);
        func_001BCF94(UNCACHED(D_00323D48), cb->data + (cb->len - over), over);
        D_00323D50 = D_00323D48 + over;
    } else {
        func_001BCF94(UNCACHED(D_00323D50), cb->data, cb->len);
        D_00323D50 += cb->len;
    }
    return 1;
}

/* Audio stream callback: copies the data (less its 4-byte sub-header) into the audio decoder. */
int func_00184D48(Mpeg *mp, MpegCbStr *cb, void *data)
{
    unsigned char *p0, *p1;
    int n0, n1, over;

    func_001838A0(&D_0031FCC8, &p0, &n0, &p1, &n1);
    cb->len -= 4;
    cb->data += 4;
    over = cb->len - n0;
    if (n0 + n1 < cb->len)
        return 0;
    if (over > 0) {
        func_001BCF94(p0, cb->data, cb->len - over);
        func_001BCF94(p1, cb->data + (cb->len - over), over);
    } else {
        func_001BCF94(p0, cb->data, cb->len);
    }
    func_00183948(&D_0031FCC8, cb->len);
    return 1;
}

/* No-data callback: starts a DMA of up to 4 KB of the ring buffer to the IPU. */
int func_00184E18(Mpeg *mp, void *cb, void *data)
{
    int n, size;
    unsigned char *end, *next;

    D_00323D54 = D_00323D58;
    n = D_00323D50 - D_00323D58;
    if (n < 0)
        n += D_00323D4C;
    while (n < 0x1000) {
        if (!func_00185038(mp, 1)) {
            func_001433A8("End of stream presumed\n");
            n += 15;
            break;
        }
        n = D_00323D50 - D_00323D58;
        if (n < 0)
            n += D_00323D4C;
    }
    size = n & ~15;
    if (size > 0x1000)
        size = 0x1000;
    next = D_00323D54 + size;
    end = D_00323D48 + D_00323D4C;
    if (end < next) {
        size = end - D_00323D54;
        next = D_00323D54 + size;
    }
    *(volatile int *)0x1000B420 = size / 16;
    *(volatile int *)0x1000B410 = (int)D_00323D54;
    *(volatile int *)0x1000B400 = 0x101;
    D_00323D58 = next;
    if (next >= end)
        D_00323D58 = next - D_00323D4C;
    return 1;
}

/* Timer callback: keeps feeding the demuxer for the frame's decode time. */
int func_00184F80(Mpeg *mp, void *cb, void *data)
{
    int end = *(volatile int *)0x10000000 + D_0031FD2C;

    while (*(volatile int *)0x10000000 < end)
        func_00185038(mp, 0);
    return 1;
}

int func_00185000(Mpeg *mp, MpegCbErr *cb, void *data)
{
    func_001433A8("MPEG decoding error: '%s'\n", cb->msg);
    for (;;)
        ;
}

#ifdef NON_MATCHING /* the original rebuilds the read buffer's address from its %hi in s0 at each use; this keeps it whole */
/* Reads more of the file when the buffer is used up (waiting for data if wait), then
 * passes what is left to the demuxer; returns the bytes it took. */
int func_00185038(Mpeg *mp, int wait)
{
    unsigned char *p;
    int n;

    if (D_00323D40) {
        p = D_0031FD40 + sizeof(D_0031FD40) - D_00323D40;
    } else {
        do {
            n = D_0031FD28(D_0031FD40, sizeof(D_0031FD40));
            D_00323D40 = n;
            if (n) {
                p = D_0031FD40;
                goto feed;
            }
        } while (wait);
        return n;
    }
feed:
    n = func_001A3D88(mp, p, D_00323D40);
    D_00323D40 -= n;
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185038);
#endif

/* Fills both frame buffers with one colour. */
void func_001850F8(int color)
{
    unsigned int *p = UNCACHED(D_0031F8C0);
    int i;

    for (i = 255; i >= 0; i--)
        p[i] = color;
    func_00183FA8(D_00323D44, (unsigned char *)D_0031F8C0, 0, 0, 640, 960);
    func_001843C0(D_00323D44);
    func_00197AA8(0, 0);
}

/* Opens "cdrom0:\\NAME" as a CD stream, anything else through the file system
 * ("host0:" when no device is given). */
#define toupper(c) __extension__ ({ __typeof__(c) __x = (c); islower(__x) ? (__x - 0x20) : __x; })
int func_00185188(const char *filename)
{
    char fn[256];
    char devname[64];
    CdRMode mode;
    int r;
    char *body;
    const char *ver;
    int i, len;

    body = func_001BC298(filename, ':');
    if (body != NULL) {
        func_001BED68(devname, filename, body - filename);
        devname[body - filename] = 0;
        body++;
        if (func_001BE594(devname, "cdrom0") == 0) {
            len = func_001BE7EC(body);
            D_00323D60.isOnCD = 1;
            for (i = 0; i < len; i++) {
                if (body[i] == '/')
                    body[i] = '\\';
                body[i] = toupper(body[i]);
            }
            ver = func_001BC298(filename, ';') ? "" : ";1";
            func_001BE248(fn, "%s%s", body, ver);
        } else {
            D_00323D60.isOnCD = 0;
            func_001BE248(fn, "%s:%s", devname, body);
        }
    } else {
        __builtin_strcpy(devname, "host0");
        D_00323D60.isOnCD = 0;
        func_001BE248(fn, "%s:%s", devname, filename);
    }
    func_001433A8("file: %s\n", fn);
    if (D_00323D60.isOnCD) {
        D_00323D60.iopBuf = func_001A0D40(0x28010);
        func_00196AA0(0x50, 5, (D_00323D60.iopBuf + 15) / 16 * 16);
        if (!func_001958C0(&D_00323D60.fp, fn)) {
            func_001433A8("Cannot open '%s'(sceCdSearchFile)\n", fn);
            return 0;
        }
        D_00323D60.size = D_00323D60.fp.size;
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = 0;
        func_00196AD0(D_00323D60.fp.lsn, &mode);
    } else {
        D_00323D60.fd = func_0019DF00(fn, 0x8001);
        do
            func_0019EA60(D_00323D60.fd, 1, &r);
        while (r == 1);
        if (D_00323D60.fd < 0) {
            func_001433A8("Cannot open '%s'(sceOpen)\n", fn);
            return 0;
        }
        D_00323D60.size = func_0019E308(D_00323D60.fd, 0, 2);
        if (D_00323D60.size < 0) {
            func_001433A8("sceLseek() fails (%s): %d\n", fn, D_00323D60.size);
            func_0019E188(D_00323D60.fd);
            return 0;
        }
        if (func_0019E308(D_00323D60.fd, 0, 0) < 0) {
            func_001433A8("sceLseek() fails (%s)\n", fn);
            func_0019E188(D_00323D60.fd);
            return 0;
        }
        D_001F1480 = 0;
    }
    return 1;
}

int func_00185498(void)
{
    if (D_00323D60.isOnCD) {
        func_00196B68();
        func_001A0EA8(D_00323D60.iopBuf);
    } else {
        func_0019E188(D_00323D60.fd);
    }
    return 1;
}

/* Reads size bytes; 0 while a host read is still running. */
int func_001854F0(void *buf, int size)
{
    unsigned int err;
    int r;
    int count;

    if (D_00323D60.isOnCD) {
        count = func_00196BA0(size >> 11, buf, 0, &err) << 11;
    } else {
        if (!D_001F1480) {
            func_0019E540(D_00323D60.fd, buf, size);
            D_001F1480 = 1;
        }
        func_0019EA60(D_00323D60.fd, 1, &r);
        if (r) {
            count = 0;
        } else {
            D_001F1480 = 0;
            count = size;
        }
    }
    return count;
}

/* Sets up a viewer: camera, root, two models and three lights with arrows. */
void func_001855A0(Viewer *v)
{
    int i;

    func_001BD148(v, 0, sizeof(Viewer));
    v->camera = func_00112B20();
    v->root = hhObjectCreate();
    v->model[0] = func_0011DDA0();
    v->model[1] = func_0011DDA0();
    v->sel[0] = 0;
    v->sel[1] = 0;
    v->cur = -1;
    v->sel[2] = 0;
    v->b134 = 0;
    v->i20 = 0;
    v->i1C = 0;
    v->i2C = 0;
    v->iA4 = 0;
    view_pos_set(v->camera, &D_001F1510);
    view_pos_set(v->root, &D_001F1500);
    v->f18 = 0.0f;
    hhObjectEulerSet(v->camera, 0, 0x8000, 0);
    func_00112CB8(v->camera, 0x1E8E);
    v->iA8 = -1;
    v->iAC = -1;
    for (i = 0; i < 3; i++)
        v->light[i] = func_00117AE0(D_001F1490[i].dir.v);
    func_00185A60(v);
    func_00185B20(v);
    func_00185B58(v);
    func_00185930(v);
    do {
        func_00189160(v);
    } while (0);
}

void func_00185728(Viewer *v)
{
    int i;

    func_00189178(v);
    hhObjectDestroy(v->camera);
    hhObjectDestroy(v->root);
    hhObjectDestroy(v->model[0]);
    hhObjectDestroy(v->model[1]);
    for (i = 0; i < 3; i++)
        hhObjectDestroy((HHObject *)v->light[i]);
    func_00185BB0(v);
}

/* Copies a viewer, with its own root and models. */
void func_001857A0(Viewer *src, Viewer *dst)
{
    *dst = *src;
    dst->root = hhObjectCreate();
    dst->model[0] = func_0011DDA0();
    dst->model[1] = func_0011DDA0();
    func_001892A0(dst);
}

void func_001858B0(Viewer *v)
{
    func_00189308(v);
    hhObjectDestroy(v->root);
    hhObjectDestroy(v->model[0]);
    hhObjectDestroy(v->model[1]);
}

/* Points the camera at the root and makes it the scene's camera. */
void func_001858E8(Viewer *v)
{
    HHObject *camera;
    HHScene *scene;

    func_00112DA0(v->camera, v->root);
    camera = v->camera;
    scene = func_00139138();
    do {
        func_00139158(scene, camera);
    } while (0);
}

/* Puts the viewer's lights into the scene. */
void func_00185930(Viewer *v)
{
    HHLight *light;
    int i;

    for (i = 0; i < 3; i++) {
        hhLightColorSet(v->light[i], v->use[i] ? v->color[i].v : D_001F1520.v);
        light = v->light[i];
        func_00139138()->light[i] = light;
        func_00185CA0(v, i);
    }
    if (v->ambientOn)
        hhLightColorRGBSet(func_00139138()->ambient, v->ambient.v[0], v->ambient.v[1], v->ambient.v[2]);
    else
        hhLightColorRGBSet(func_00139138()->ambient, 0.0f, 0.0f, 0.0f);
}

void func_00185A60(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++) {
        v->use[i] = 1;
        hhLightDirectionSet(v->light[i], D_001F1490[i].dir.v);
        v->color[i] = D_001F1490[i].color;
    }
}

void func_00185B20(Viewer *v)
{
    v->ambientOn = 1;
    v->ambient = D_001F14F0;
}

void func_00185B58(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++)
        v->arrow[i] = func_00185DC8(v->light[i]);
}

void func_00185BB0(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++)
        hhObjectDestroy(v->arrow[i]);
}

void func_00185BF8(Viewer *v, int show)
{
    int i;

    for (i = 0; i < 3; i++)
        func_001213D8(v->arrow[i], show);
}

void func_00185C50(Viewer *v)
{
    int i;

    for (i = 0; i < 3; i++)
        func_00185CA0(v, i);
}

/* Shows light no's arrow, pointing along the light, while the light is in use. */
void func_00185CA0(Viewer *v, int no)
{
    if (v->use[no]) {
        func_001213D8(v->arrow[no], 1);
        func_00185D30(v->arrow[no], v->light[no]);
    } else {
        func_001213D8(v->arrow[no], 0);
    }
}

void func_00185D30(HHObject *arrow, HHLight *light)
{
    ViewVec p;
    sceVu0FVECTOR dir;
    sceVu0FVECTOR n;

    func_00117CD8(light, dir);
    func_00198988(n, dir);
    p.v[0] = -n[0];
    p.v[1] = -n[1];
    p.v[2] = -n[2];
    view_pos_set(arrow, &p);
}

/* A small triangle that marks a light. */
HHObject *func_00185DC8(HHLight *light)
{
    HHObject *prim = hhPrimCreate(10);

    func_0012B458(prim);
    func_0012B7A0(prim);
    hhPrimAddFTri(prim, D_001F1530, 0x800000FF);
    func_0012B4A8(prim);
    func_00122A40(prim, 0);
    hhObjectEulerSet(prim, 0, 0, 0);
    prim->scale[0] = prim->scale[1] = prim->scale[2] = 0.0025f;
    prim->flags |= 0x440000;
    prim->flags = (prim->flags & ~0x200000) | 0x200000;
    func_001213D8(prim, 1);
    return prim;
}
