/* Streamed BGM: three pieces (D_001D7D90) play from host files through a libsk stream, mono or
 * stereo, with a task that refills the IOP buffers 16 KB at a time. */
#include "common.h"
#include "game_assert.h"

#define NULL 0

INCLUDE_RODATA("asm/nonmatchings/soundstr", D_001FE850);

INCLUDE_RODATA("asm/nonmatchings/soundstr", D_001FE868);

INCLUDE_RODATA("asm/nonmatchings/soundstr", D_001FE880);

typedef struct HHTask HHTask;

typedef struct StrChan {                /* 0x74, one voice of the stream */
    int pad0;
    unsigned char c4;
    unsigned char voice;                /* +5 */
    unsigned char c6;
    unsigned char c7;
    unsigned short vol_l;               /* +8 */
    unsigned short vol_r;
    short pitch;                        /* +0xC */
    short padE;
    short adsr1;                        /* +0x10 */
    short adsr2;
    int spu_addr;                       /* +0x14 */
    int spu_size;
    int spu_x;
    int iop_addr;                       /* +0x20 */
    int iop_size;
    int iop_x;
    int iop_addr2;                      /* +0x2C */
    int iop_size2;
    int iop_x2;
    char pad38[0x74 - 0x38];
} StrChan;

typedef struct StrBuf {                 /* 0x10 */
    int pad0;
    char *buf;                          /* +4 uncached */
    int size;
    int fill;                           /* +0xC */
} StrBuf;

typedef struct StrAttr {                /* 0x440, passed to the stream commands */
    char pad0[0x18];
    int x18;
    int x1C;
    StrChan ch[2];                      /* +0x20 */
    char pad108[0x3C0 - 0x108];
    StrBuf buf[2];                      /* +0x3C0 */
    char pad3E0[0x440 - 0x3E0];
} StrAttr;

typedef struct StrFile {                /* the host file being streamed */
    char *name;
    int size;
    int eof;
    int pos;
    int loops;
} StrFile;

typedef struct SoundStr {               /* 0x4B0 */
    int stream_id;
    int track_id;
    char pad8[0x38];
    StrAttr attr;                       /* +0x40 */
    int mode;                           /* +0x480 1 mono, 3 stereo */
    int playing;
    int stopping;
    StrFile file;                       /* +0x48C */
    int stereo;                         /* +0x4A0 */
    int loop;                           /* +0x4A4 */
    HHTask *task;
    int active;                         /* +0x4AC */
} SoundStr;

typedef struct StrPiece {
    int stereo;
    char *name;
} StrPiece;

typedef struct StrChanCfg {
    int spu_addr;                       /* -1: allocate */
    int pad4;
    int buf;
} StrChanCfg;

typedef struct StrVol {
    int l;
    int r;
} StrVol;

extern SoundStr D_00288400;
#define sndstr D_00288400
extern StrPiece D_001D7D90[3];
extern StrChanCfg D_001D7D58[2];
extern StrVol D_001D7D70;
extern StrVol D_001D7D78;
extern StrVol D_001D7D80;
extern StrVol D_001D7D88;

extern void func_0019BE00(const char *fmt, ...);
extern void func_001051D0(const char *file, int line, const char *expr);
extern HHTask *hhTaskMake(void (*func)(void), int prio);
extern void hhTaskKill(HHTask *t);
extern void hhTaskTrans(void);
extern int func_001AC638();
extern int func_001AC6E8();
extern int func_001ACE68();
extern int func_001AD660(int size);                             /* SPU alloc */
extern void func_001AD870(int addr);                            /* SPU free */
extern int func_001A0D40(unsigned int size);                    /* sceSifAllocIopHeap */
extern void func_001A0EA8(int p);                               /* sceSifFreeIopHeap */
extern void func_00107488(void);
extern int func_00146D40(const char *name);                     /* host file size */
extern int func_00147058(const char *name, void *dst, int offset, int size);  /* host file read */
extern void func_0010F278(void);
extern int func_0010EEB8(void);
extern int func_0010F570(int w0, StrAttr *a);
extern int func_0010F5A8(int w0, StrAttr *a);
extern int func_0010F5E0(int w0, StrAttr *a, int w2);
extern int func_0010F618(int w0, StrAttr *a, int w2);
extern int func_0010F650(int w0, StrAttr *a, int w2);
extern int func_0010F688(int w0, StrAttr *a);

void func_00110E90(void);
void func_00110F20(SoundStr *s);
void func_00110F98(SoundStr *s);
void func_00110FF0(SoundStr *s);
void func_001110D0(StrAttr *a, int ch, StrVol *vol);
void func_00111290(SoundStr *s);
void func_001112F8(StrAttr *a, int ch);
void func_00111368(StrFile *f, char *name);
void func_001113A8(StrFile *f);
void func_00111438(SoundStr *s);
func_001115B0(SoundStr *s);
void func_00111620(SoundStr *s);
void func_00111660(char *buf, int flag);
void func_00111698(void);

void func_00110D08(void)
{
    func_0019BE00("SoundStrInit()\n");
    func_00110F20(&sndstr);
    sndstr.active = 0;
}

void func_00110D48(void)
{
    func_0019BE00("SoundStrExit()\n");
    func_00110F98(&sndstr);
}

int func_00110D70(void)
{
    return sndstr.file.loops;
}

/* Starts stream piece no (1..3); loop nonzero plays it on without the end flags. */
void func_00110D80(int no, int loop)
{
    SoundStr *s = &sndstr;
    StrPiece *p;

    if ((unsigned int)(no - 1) >= 3) {
        func_0019BE00("ストリーム曲番号が異常です\n", no);
        return;
    }
    p = &D_001D7D90[no - 1];
    if (s->active) {
        func_00110E90();
    }
    s->loop = loop;
    s->stereo = p->stereo;
    s->mode = s->stereo ? 3 : 1;
    func_00110FF0(s);
    func_00111368(&s->file, p->name);
    func_00111438(s);
    if (func_0010F5E0(s->track_id, &s->attr, s->mode) >= 0) {
        s->playing = 1;
        s->stopping = 0;
    }
    s->task = hhTaskMake(func_00111698, 10);
    s->active = 1;
}

void func_00110E90(void)
{
    SoundStr *s = &sndstr;

    if (s->active) {
        hhTaskKill(s->task);
        if (s->playing) {
        wait:
            if (func_0010F618(s->track_id, &s->attr, s->mode) != 0) {
                goto wait;
            }
            s->stopping = 1;
            func_001115B0(s);
            func_00111620(s);
        }
        func_001113A8(&s->file);
        func_00111290(s);
        s->active = 0;
    }
}

void func_00110F20(SoundStr *s)
{
    int id;

    s->stream_id = id = func_001AC638(10, -1);
    func_0019BE00("bind stream %d\n", id);
    s->track_id = id = func_001AC638(5, 0, s->stream_id);
    func_0019BE00("bind track %d\n", id);
    func_001ACE68(s->track_id, 0xE0, &s->attr);
    s->playing = 0;
}

void func_00110F98(SoundStr *s)
{
    int id;

    id = func_001AC6E8(5, s->track_id);
    func_0019BE00("unbind track %d\n", id);
    id = func_001AC6E8(10, s->stream_id);
    func_0019BE00("unbind stream %d\n", id);
}

void func_00110FF0(SoundStr *s)
{
    StrAttr *a;

    a = &s->attr;
    a->x18 = 0;
    a->x1C = 0;
    if (s->stereo) {
        if (func_0010EEB8() == 1) {
            func_001110D0(a, 0, &D_001D7D70);
            func_001110D0(a, 1, &D_001D7D78);
        } else {
            func_001110D0(a, 0, &D_001D7D80);
            func_001110D0(a, 1, &D_001D7D80);
        }
    } else {
        func_001110D0(a, 0, &D_001D7D88);
    }
    func_0010F650(s->track_id, a, s->mode);
}

#ifdef NON_MATCHING /* the -1 and 0xEB3 constants swap registers (a1/a3) */
void func_001110D0(StrAttr *a, int ch, StrVol *vol)
{
    StrChan *c;
    StrChanCfg *cfg;
    StrBuf *b;
    int spu2_addr;
    unsigned int size;

    c = &a->ch[ch];
    cfg = &D_001D7D58[ch];
    c->voice = ch + 0x15;
    c->c6 = 2;
    c->c7 = 0x1F;
    c->c4 = 0;
    b = &a->buf[ch];
    c->pitch = 0xEB3;
    spu2_addr = cfg->spu_addr;
    c->vol_l = vol->l;
    c->vol_r = vol->r;
    c->adsr1 = 0xFF;
    c->adsr2 = 0xDFCA;
    if (spu2_addr == -1) {
        spu2_addr = func_001AD660(0x4000);
#line 490
        ASSERT(spu2_addr>=0 && "No Enough memory in SPU2");
        func_0010F278();
    }
    c->spu_x = 0;
    c->spu_size = 0x4000;
    c->spu_addr = spu2_addr;
    size = 0x20000;
    {
        int iop_addr;

retry:
    iop_addr = func_001A0D40(size);
    if (iop_addr == NULL) {
        size -= 0x4000;
        if (size < 0x10000) {
#line 508
            ASSERT(iop_addr!=NULL && "No enough memory in IOP");
        }
        goto retry;
    }
    c->iop_addr = iop_addr;
    c->iop_size = size;
    c->iop_x = 0;
    }
    {
        int iop_addr;

    iop_addr = func_001A0D40(0x4000);
#line 521
    ASSERT(iop_addr!=NULL && "No enough memory in IOP");
    c->iop_addr2 = iop_addr;
    c->iop_size2 = 0x4000;
    c->iop_x2 = 0;
    }
    func_00107488();
    b->buf = (char *)(cfg->buf | 0x20000000);
    b->size = 0x4000;
    b->fill = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/soundstr", func_001110D0);
#endif

void func_00111290(SoundStr *s)
{
    StrAttr *a;

    a = &s->attr;
    if (s->stereo) {
        func_001112F8(a, 0);
        func_001112F8(a, 1);
    } else {
        func_001112F8(a, 0);
    }
    func_0010F688(s->track_id, a);
}

void func_001112F8(StrAttr *a, int ch)
{
    StrChan *c;

    c = &a->ch[ch];
    if (D_001D7D58[ch].spu_addr == -1) {
        func_001AD870(c->spu_addr);
    }
    func_001A0EA8(c->iop_addr2);
    func_001A0EA8(c->iop_addr);
}

void func_00111368(StrFile *f, char *name)
{
    f->name = name;
    f->size = func_00146D40(name);
    f->pos = 0;
    f->eof = 0;
    f->loops = 0;
}

void func_001113A8(StrFile *f)
{
}

/* Reads the first 16 KB of a channel's data. */
void func_001113B0(SoundStr *s, int ch)
{
    StrFile *f;
    StrBuf *b;

    f = &s->file;
    b = &s->attr.buf[ch];
    f->eof = 0;
    if (ch == 0) {
        f->pos = 0;
    }
    func_00147058(s->file.name, b->buf, f->pos, 0x4000);
    if (s->loop == 0) {
        func_00111660(b->buf, 0);
    }
    f->pos += 0x4000;
    b->fill = 0x4000;
}

void func_00111438(SoundStr *s)
{
    if (s->stereo) {
        func_001113B0(s, 0);
        func_001113B0(s, 1);
    } else {
        func_001113B0(s, 0);
    }
}

#ifdef NON_MATCHING /* the return value lives in v1 and is moved to v0 at the end */
/* Refills a channel's buffer once the stream has taken it; sets the end flags at the end of the file. */
int func_00111488(SoundStr *s, int ch)
{
    StrFile *f;
    StrBuf *b;
    char *buf;
    int i;
    int ret;

    f = &s->file;
    b = &s->attr.buf[ch];
    ret = 0;
    if (b->fill == 0 && f->eof == 0) {
        buf = b->buf;
        func_00147058(f->name, buf, f->pos, 0x4000);
        if (s->loop == 0) {
            func_00111660(buf, 0);
        }
        f->pos += 0x4000;
        if (f->pos >= f->size) {
            f->loops++;
            if (s->loop) {
                f->pos = 0;
            } else {
                if (s->stereo) {
                    for (i = 0; i < 2; i++) {
                        b = &s->attr.buf[i];
                        buf = b->buf;
                        buf[0x3FF1] = 7;
                    }
                } else {
                    buf[0x3FF1] = 7;
                }
                f->eof = 1;
            }
        }
        ret = 1;
        b->fill = 0x4000;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/soundstr", func_00111488);
#endif
func_001115B0(SoundStr *s)
{
    if (s->playing) {
        if (s->stereo) {
            func_00111488(s, 0);
            func_00111488(s, 1);
        } else {
            func_00111488(s, 0);
        }
        func_0010F570(s->track_id, &s->attr);
    }
}

void func_00111620(SoundStr *s)
{
    if (s->playing) {
        func_0010F5A8(s->track_id, &s->attr);
        if (s->stopping) {
            s->playing = 0;
        }
    }
}

/* Sets the loop flag byte of every 16-byte ADPCM block. */
void func_00111660(char *buf, int flag)
{
    int i;

    for (i = 0x3FF0; i >= 0; i -= 0x10) {
        buf[i + 1] = flag;
    }
}

void func_00111690(void)
{
}

void func_00111698(void)
{
    while (1) {
        hhTaskTrans();
        if (sndstr.playing) {
            func_00111620(&sndstr);
            func_001115B0(&sndstr);
        }
    }
}
