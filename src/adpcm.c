#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* Voice playback: ADPCM voice clips streamed from \VOICE\VOICE.BIN by an IOP server (RPC id
 * 0xA1FA0101). Commands with 0x1000 (eaST) set send a data block; 0x8000 asks for a reply. */
typedef struct Adpcm {
    int cd[10];                     /* +0x00 sceSifClientData (cd[9]: serve) */
    int enabled;                    /* +0x28 */
    int streaming;                  /* +0x2C a CD stream read is in progress */
    int fd;                         /* +0x30 VOICE.BIN or -1 */
    int total;                      /* +0x34 clips */
    int lsn;                        /* +0x38 first sector of VOICE.BIN */
    int *buf;                       /* +0x3C uncached reply buffer */
} Adpcm;

typedef struct SceCdlFile {         /* sceCdlFILE */
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} SceCdlFile;

#define eaST 0x1000
#define TaskIsRun() D_001D838C

extern Adpcm D_002C9C80;
extern int D_002C9880[];                                        /* reply buffer (uncached alias) */
extern int D_001D838C;                                          /* nonzero while tasks run */
extern int D_001D3910;                                          /* debug flags */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void hhTaskTrans(void);
extern void func_0019C5A8(int mode);                            /* sceSifInitRpc */
extern int func_0019CCE8(void *cd, int id, int mode);           /* sceSifBindRpc */
extern int func_0019CEB8(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                         void *end_func, void *end_para);       /* sceSifCallRpc */
extern void func_00197A10(int a);
extern int func_00108448(SceCdlFile *file, const char *name);   /* sceCdSearchFile */
extern int func_00146A10(const char *name);                     /* archive open */
extern void func_001468F0(int fd);                              /* archive close */
extern int func_00146C40(int fd);                               /* archive entry count */
extern unsigned int func_00146C10(int fd, int index);           /* archive entry offset */
extern int func_00146988(int fd, int index, int a);             /* archive entry size */
extern int func_001966D8(int lsn);
extern int func_00195AE8(int mode);
int func_00141F78(void);
int func_00141F98(int command, int arg, int size);
int func_00142038(int command, int arg);
void func_00141988(void);
void func_00141A00(void);
int func_00141E98(int index);
void func_00141D58(void);

#define my D_002C9C80

/* Wait until the voice has stopped. */
void func_00141700(void)
{
    if (D_002C9C80.enabled) {
#line 98
        ASSERT(TaskIsRun());
        while (func_00141F78() != 0)
            hhTaskTrans();
    }
}

/* Wait while a voice is being set up. */
void func_00141768(void)
{
    if (D_002C9C80.enabled) {
#line 120
        ASSERT(TaskIsRun());
        while (func_00141F78() == 0x1000)
            hhTaskTrans();
    }
}

/* Wait for the CD stream read. */
void func_001417D8(void)
{
    if (D_002C9C80.enabled && D_002C9C80.streaming) {
#line 143
        ASSERT(TaskIsRun());
        while (func_00195AE8(1) != 0)
            hhTaskTrans();
        D_002C9C80.streaming = 0;
    }
}



void func_00141860(void)
{
    func_001BD148(&D_002C9C80, 0, sizeof(D_002C9C80));
    D_002C9C80.fd = -1;
    if (D_001D3910 & 0x400)
        return;
    D_002C9C80.enabled = 1;
    func_0019C5A8(0);
    for (;;) {
        if (func_0019CCE8(&D_002C9C80, 0xA1FA0101, 0) < 0) {
#line 178
            ASSERT(0);
        }
        if (D_002C9C80.cd[9] != 0)
            break;
        func_00197A10(0);
    }
    D_002C9C80.buf = (int *)((int)D_002C9880 | 0x20000000);
    func_00141F98(0x9000, (int)D_002C9C80.buf, 0x40);
    func_00141988();
}

void func_00141958(void)
{
    func_00141A00();
    func_001BD148(&D_002C9C80, 0, sizeof(D_002C9C80));
}

void func_00141988(void)
{
    SceCdlFile file;

    if (D_002C9C80.enabled) {
        if (func_00108448(&file, "\\VOICE\\VOICE.BIN;1")) {
            D_002C9C80.lsn = file.lsn;
            D_002C9C80.fd = func_00146A10("cdrom0:\\VOICE\\VOICE.BIN;1");
            D_002C9C80.total = func_00146C40(D_002C9C80.fd);
        }
        func_001433A8("AdpcmLoad. total:(%d)\n", D_002C9C80.total);
    }
}

void func_00141A00(void)
{
    if (D_002C9C80.enabled) {
        func_001468F0(D_002C9C80.fd);
        D_002C9C80.fd = -1;
    }
}

/* Start reading clip `index` from the CD stream. */
int func_00141A40(int index)
{
    int ret;

    if (D_002C9C80.enabled) {
        if (D_002C9C80.fd != -1 && index > 0) {
            if (index < D_002C9C80.total) {
                ret = func_001966D8(D_002C9C80.lsn + (func_00146C10(D_002C9C80.fd, index) >> 11));
                if (ret == 1) {
                    D_002C9C80.streaming = ret;
                    return ret;
                }
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* Play clip `index` (waits for the previous one). */
int func_00141AD0(int index)
{
    int lsn;

    if (D_002C9C80.enabled) {
        if (D_002C9C80.fd != -1 && index > 0) {
            if (index < D_002C9C80.total) {
                if (func_00141E98(index) > 0) {
                    func_00141700();
                    func_001417D8();
                    lsn = D_002C9C80.lsn + (func_00146C10(D_002C9C80.fd, index) >> 11);
                    func_001433A8("Adpcm. index:(%d) sector:[%08X]\n", index, lsn);
                    func_00142038(0x60, lsn);
                    func_00141768();
                    return 1;
                }
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

#ifdef NON_MATCHING /* registers: the original keeps the state in s0 and reuses the %hi register for the state address */
/* Play clip `index` as a state machine (0: start ... 4: done); returns the next state. */
int func_00141BA0(int index, int state)
{
    if (!D_002C9C80.enabled)
        return 4;
    if (D_002C9C80.fd == -1 || index <= 0)
        return 4;
    if (index >= D_002C9C80.total)
        return 4;
    if (func_00141E98(index) <= 0)
        return 4;
    switch (state) {
    case 0:
        if (func_00141F78() != 0)
            func_00142038(0x80, 0);
        state = 1;
    case 1:
        if (func_00141F78() != 0)
            return state;
        state = 2;
    case 2:
        if (D_002C9C80.streaming) {
            if (func_00195AE8(1) != 0)
                return state;
            D_002C9C80.streaming = 0;
        }
        state = 3;
        func_00142038(0x60, D_002C9C80.lsn + (func_00146C10(D_002C9C80.fd, index) >> 11));
    case 3:
        if (func_00141F78() != 0x1000)
            state = 4;
    }
    return state;
}
#else
INCLUDE_ASM("asm/nonmatchings/adpcm", func_00141BA0);
#endif

void func_00141CF0(int state)
{
    switch (state) {
    case 0:
        break;
    case 1:
        func_00141700();
        break;
    case 2:
        func_001417D8();
        break;
    case 3:
        func_00141768();
        do {                    /* the original does not tail-call */
            func_00141D58();
        } while (0);
        break;
    case 4:
        break;
    }
}

/* Stop the voice. */
void func_00141D58(void)
{
    if (D_002C9C80.enabled) {
        func_00141768();
        func_00142038(0x80, 0);
        func_00141700();
    }
}

/* Stop as a state machine. */
int func_00141DA0(int state)
{
    if (!D_002C9C80.enabled)
        return 4;
    switch (state) {
    case 0:
        state = 3;
    case 3:
        if (func_00141F78() == 0x1000)
            return state;
        func_00142038(0x80, 0);
        state = 1;
    case 1:
        if (func_00141F78() == 0)
            state = 4;
    }
    return state;
}

void func_00141E40(void)
{
    if (D_002C9C80.enabled && TaskIsRun()) {
        while (func_00141F78() != 0)
            hhTaskTrans();
    }
}

#ifdef NON_MATCHING /* the original loads the divisor first and keeps the length in a2 through the rounding */
/* Clip length (in frames). */
int func_00141E98(int index)
{
    int n;
    int ret = 0;

    if (D_002C9C80.enabled && D_002C9C80.fd != -1) {
        ret = func_00146988(D_002C9C80.fd, index, 0);
        ret -= 0x40;
        ret = (ret - ret / 16 * 2) * 4 / 1470;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/adpcm", func_00141E98);
#endif

#ifdef NON_MATCHING /* the original loads the command and the enabled flag (in a2) before the test */
void func_00141F20(int vol)
{
    int v = vol & 0x3FFF;

    if (D_002C9C80.enabled)
        func_00142038(0xB0, v | (v << 16));
}
#else
INCLUDE_ASM("asm/nonmatchings/adpcm", func_00141F20);
#endif

int func_00141F68(void)
{
    return D_002C9C80.total;
}

/* Server status: 0 idle, 0x1000 starting, other values playing. */
int func_00141F78(void)
{
    return func_00142038(0x80E0, 0);
}

#ifdef NON_MATCHING /* scheduling of the size rounding and the two command-bit tests */
int func_00141F98(int command, int arg, int size)
{
    void *send;
    int ssize;
    int qwc = (size + 15) / 16;
    int rsize = (command & 0x8000) ? 0x40 : 0;


    if (command & eaST) {
        send = (void *)arg;
        ssize = qwc * 16;
    } else {
        send = D_002C9C80.buf;
        *D_002C9C80.buf = arg;
        ssize = 16;
    }
    func_0019CEB8(&D_002C9C80, command, 0, send, ssize, D_002C9C80.buf, rsize, NULL, NULL);
    return *D_002C9C80.buf;
}
#else
INCLUDE_ASM("asm/nonmatchings/adpcm", func_00141F98);
#endif

int func_00142038(int command, int arg)
{
#line 651
    ASSERT(!(command & eaST));
    return func_00141F98(command, arg, 0x10);
}

INCLUDE_ASM("asm/nonmatchings/adpcm", func_00142090);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_00142158);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001421D8);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001421E8);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001421F8);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_00142210);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001423B8);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_00142430);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_00142608);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_00142668);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001426F8);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001427B0);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_00142878);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001428F0);

INCLUDE_ASM("asm/nonmatchings/adpcm", func_001429A0);
