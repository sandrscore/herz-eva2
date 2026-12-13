/* System start-up and the main loop (engine init/term, frame pacing, the vblank handler), IOP
 * module loading, and CD file reads (blocking, and a two-entry asynchronous queue). */
#include "common.h"
#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* A file found on the disc (sceCdlFILE). */
typedef struct CdFile {
    unsigned int lsn;               /* +0x00 */
    unsigned int size;              /* +0x04 */
    char name[16];
    unsigned char date[8];
    int pad20[4];
} CdFile;

/* One asynchronous read: 1 head sector, 3 body, 5 tail (even states wait). */
typedef struct CdReq {
    int state;                      /* +0x00 0 idle */
    int lsn;                        /* +0x04 */
    int off;                        /* +0x08 offset into the first sector */
    unsigned int size;              /* +0x0C bytes left */
    char *buf;                      /* +0x10 */
} CdReq;

typedef struct IopModule {
    const char *name;
    int (*args)(char *buf);         /* fills the argument block, returns its length */
} IopModule;

typedef struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

extern int D_001D3910;                                          /* debug flags */
extern unsigned char D_001D3914;                                /* whose debug output */
extern char D_001D3918[];                                       /* cdimg */
extern int D_001D3A38;
extern int D_001D3A3C;                                 /* vblank count */
extern int D_001D3A40;
extern int D_001D3A44;                                          /* dropped frames */
extern unsigned char D_001D3A48;                                /* paused */
extern int D_001D3A4C;                                          /* one more update */
extern int D_001D3A50;                                          /* pause pad port */
extern int D_001D3A54;                                          /* pause toggle buttons */
extern int D_001D3A58;                                          /* step buttons (held) */
extern int D_001D3A5C;                                          /* step buttons (repeat) */
extern signed char D_001D3A60[];                                /* per user: no pause control */
extern int D_001D3A6C;
extern IopModule D_001D3A70[];
extern IopModule D_001D3B10[];
extern char D_001D3B58[0x34];
extern char D_001D3B90[0x3E];
extern char D_001D3BD0[0x14];
extern int D_001D3BE8;                                          /* sceCdRMode */
extern int D_00216000;                                          /* system font */
extern int D_00216004;
extern int D_00217000;
extern void (*D_00219000)(void);                                /* per-update callback */
extern signed char D_00219004;                                  /* quit the main loop */
extern int D_00219008;
extern char D_00219010[0x800];                                  /* sector buffer */
extern CdReq D_00219810[2];
extern CdReq *D_00219838;                                       /* current request */
extern CdReq *D_0021983C;                                       /* next free request */
extern int D_00219AC0;
extern int D_00231AC8;
extern unsigned char D_00231AD0;
extern int D_00231B10;

extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern char *strcpy(char *d, const char *s);
extern int func_001BDCE0(void);                                /* rand */
extern void hhMemInit(void);
extern void hhTaskTrans(void);
extern int func_0014A420(char **argv);
extern int func_00119080(int a, char **argv);
extern void func_00119688(int a);
extern void func_001A24E0(int *p);
extern void func_00137220(int argc);
extern int func_00116780(const char *name);
extern void func_00116708(int font);
extern void func_00131BC8(int font);
extern void func_0012E168(int v);
extern void func_0013BE90(int v);
extern void func_001090D0(int field);
extern void func_00142158(int field);
extern void func_001421F8(int field);
extern void func_0012E410(const char *name);                    /* profile: begin */
extern void func_0012E5E0(const char *name);                    /* profile: end */
extern int func_0012A358(int port);                             /* pad: triggered */
extern int func_0012A390(int port);                             /* pad: held */
extern int func_0012F480(void);
extern void func_0012F470(int v);
extern int func_00140A78(void);
extern int func_00146E20(const char *name);
extern int func_00146E78(const char *name);
extern int func_00108448(CdFile *f, int name);                  /* find a file */
extern void func_00107D88(void);
extern int sceCdGetDiskType(void);                                 /* sceCdGetDiskType */
extern int func_001962F0(int mode);
extern int sceCdRead(int lsn, unsigned int sectors, void *buf, int *mode); /* sceCdRead */
extern int sceCdSync(int mode);                             /* sceCdSync */
extern int sceCdGetError(void);                                 /* sceCdGetError */
extern void sceCdInit(int mode);                            /* sceCdInit */
extern void sceCdMmode(int media);                           /* sceCdMmode */
extern void sceSifInitRpc(int v);
extern void func_0019DEC8(void);
extern int sceGsSyncPath(int a, int b);
extern int sceSifRebootIop(int name);                             /* sceSifRebootIop */
extern int sceSifSyncIop(void);                                 /* sceSifSyncIop */
extern void func_001A0CB8(void);
extern int sceSifLoadModule(int name, int len, char *args);        /* sceSifLoadModule */
extern void func_001087F0(void);
extern void func_00108838(void);
extern void func_00108C08(void);
extern void func_00108E58(void);
extern void func_001090A8(void);
extern void func_001090F8(void);
extern void func_00109110(void);
extern void func_00109118(void);
extern void func_00109200(void);
extern void func_00109258(void);
extern void func_00109278(void);
extern void func_001092B8(void);
extern void func_00109330(void);
extern void func_00109430(void);
extern void func_0010A280(void);
extern void func_0010B630(void);
extern void func_0010B698(void);
extern void func_0010CC48(void);
extern void func_0010CFE0(void);
extern void func_0010D068(void);
extern void func_00110B90(void);
extern void func_00112E30(void);
extern void func_00112E80(void);
extern void func_00113490(void);
extern void func_00114900(void);
extern void func_00114968(void);
extern void func_00117DC0(void);
extern void func_00117E10(void);
extern void func_001180E0(void);
extern void func_00119D58(void);
extern void func_0011E038(void);
extern void func_0011E0F0(void);
extern void func_00121C08(void);
extern void func_00122088(void);
extern void func_001222C8(void);
extern void func_001225F8(void);
extern void func_00124078(void);
extern void func_00129E10(void);
extern void func_00129EA0(void);
extern void func_0012A200(void);
extern void func_0012D7C8(void);
extern void func_0012D848(void);
extern void func_0012E098(void);
extern void func_0012E208(void);
extern void func_0012E3D8(void);
extern void func_0012E7B0(void);
extern void func_0012FC78(void);
extern void func_0012FCC8(void);
extern void func_001308D0(void);
extern void func_00130928(void);
extern void func_00130950(void);
extern void func_00132B30(void);
extern void func_00132B38(void);
extern void func_00133B80(void);
extern void func_00133C08(void);
extern void func_00133CD0(void);
extern void func_00133D08(void);
extern void func_00134838(void);
extern void func_00134888(void);
extern void func_00135A90(void);
extern void func_00135AE0(void);
extern void func_00137250(void);
extern void func_001375A0(void);
extern void func_00137628(void);
extern void func_001385D0(void);
extern void func_00138698(void);
extern void func_00138E28(void);
extern void func_001390B8(void);
extern void func_0013BA30(void);
extern void func_0013BA58(void);
extern void func_0013C7B8(void);
extern void func_0013D260(void);
extern void func_0013D298(void);
extern void func_00140178(void);
extern void func_00140188(void);
extern void func_001401F0(void);
extern void func_00140278(void);
extern void func_001409C8(void);
extern void func_00140A40(void);
extern void func_00140B70(void);
extern void func_00141860(void);
extern void func_001426F8(void);
extern void func_00142A18(void);
extern void func_00142BC8(void);
extern void func_00142C08(void);
extern void func_00143060(void);
extern void func_00143138(void);
extern void func_00145610(void);
extern void func_00145698(void);
extern void func_001456E8(void);
extern void func_00145700(void);
extern void func_00147B08(void);
extern void func_00148D68(void);
extern void func_001995B0(void);
extern void func_00142C70(void);
extern void func_001135F0(void);
extern int func_001A0FB8(void);
extern int func_001A1028(void);
extern int func_001A1098(void);
extern int CreateSema(SemaParam *p);                         /* CreateSema */
extern int DeleteSema(int sema);                             /* DeleteSema */
extern int iSignalSema(int sema);                             /* iSignalSema */
extern int WaitSema(int sema);                             /* WaitSema */
extern int SetAlarm(unsigned short time, void (*f)(int, unsigned short, void *), void *arg); /* SetAlarm */
extern unsigned short D_0021580A;                               /* port 1 buttons */
extern int D_001D838C;                                          /* reads run asynchronously */

#define SCECdComplete 2
#define IOP_IMAGE_FILE "ioprp271.img"
#define CD_QUEUE_END (&D_00219810[2])

int func_00106C10(void);
int func_00106DA8(void);
void func_00106E28(void);
void func_00106EA0(void);
void func_00106EB8(void);
void func_00106F68(void);
void func_00106FD0(void);
int func_00106FE0(void);
int func_00107070(const char *name);
void func_001071B0(char *buf, int err);
void func_001072B0(void);
void func_00107300(IopModule *m);
void func_001073F8(void);
void func_001074F0(void);
void func_00107570(void);
int func_00107578(const char *name);
void func_00107760(const char *name, char *buf, unsigned int seek, unsigned int size);
int func_00107920(const char *name, void *buff, unsigned int seek, unsigned int size);
int func_00107A18(void);
void func_00107A30(void);
void func_00107CA0(void);
void func_00107D08(int id, unsigned short time, void *arg);
void func_00107D30(void);

void func_00106618(int argc, char **argv)
{
    func_00145610();
    hhMemInit();
    D_00216004 = func_00119080(func_0014A420(argv), argv);
    func_00119688(D_00216004);
    func_00119D58();
    func_001A24E0(&D_00217000);
    func_00137220(argc);
    func_00106E28();
    func_001073F8();
    func_00143060();
    func_00107D30();
    func_00108E58();
    func_00109200();
    func_00129E10();
    func_0010CFE0();
    func_00141860();
    func_001074F0();
    func_001087F0();
    func_00114900();
    func_00140B70();
    func_001995B0();
    func_00122088();
    func_00124078();
    func_001308D0();
    D_00216000 = func_00116780("sys/mincho.hft");
    func_00131BC8(D_00216000);
    func_00147B08();
    func_0012D7C8();
    func_0013D260();
    func_00133CD0();
    func_00113490();
    func_0010CC48();
    func_0012E168(0);
    func_00133B80();
    func_00148D68();
    func_001456E8();
}

void func_00106780(void)
{
    func_00145700();
    func_00133C08();
    func_00133D08();
    func_0013D298();
    func_0012D848();
    func_001135F0();
    func_00116708(D_00216000);
    func_00130928();
    func_001222C8();
    func_00114968();
    func_00108838();
    func_00107570();
    func_0010D068();
    func_00129EA0();
    func_00109258();
    func_001090A8();
    func_00145698();
}

void func_00106818(void)
{
    func_001090F8();
    func_0012FC78();
    func_00132B38();
    func_00112E30();
    func_00117DC0();
    func_0011E038();
    func_00134838();
    func_00135A90();
    func_0013BA30();
    func_0013C7B8();
    func_001375A0();
    func_001401F0();
    func_0012E208();
    func_00138E28();
    func_001385D0();
    func_00106EA0();
    func_00142A18();
    func_001409C8();
    func_0013BE90(1000);
}

void func_001068C0(void)
{
    func_00140A40();
    func_00106EB8();
    func_00138698();
    func_001390B8();
    func_0012E3D8();
    func_00140278();
    func_00137628();
    func_0013BA58();
    func_00135AE0();
    func_00134888();
    func_0011E0F0();
    func_00117E10();
    func_00112E80();
    func_00132B30();
    func_0012FCC8();
    func_00109110();
}

void func_00106950(void)
{
    int late = 0;
    int last;
    int n;

    D_00219000 = NULL;
    D_00219004 = 0;
    func_0010A280();
    func_001090D0(0);
    last = D_001D3A3C;
    while (D_00219004 == 0) {
        D_001D3A38++;
        func_001BDCE0();
        if ((unsigned int)(D_001D3A3C - last - 2) < 2) {
            late++;
            if (late >= 2) {
                D_001D3A44++;
            }
        } else {
            late = 0;
        }
        last = D_001D3A3C;
        func_0012E098();
        func_0012E410("Main Loop");
        func_0012A200();
        n = func_00106C10();
        func_00109278();
        func_00109118();
        func_001426F8();
        func_0010B630();
        func_0010B698();
        func_0012E410("Game");
        while (n > 0) {
            func_0012E410("GameTask");
            func_00137250();
            func_0012E5E0("GameTask");
            func_0012E410("UpdateAll");
            func_00121C08();
            func_0012E5E0("UpdateAll");
            if (D_00219000 != NULL) {
                D_00219000();
            }
            n--;
            if (D_001D3A4C != 0) {
                n++;
            }
            D_001D3A4C = 0;
        }
        func_0012E5E0("Game");
        func_001180E0();
        func_00107A30();
        func_00108C08();
        func_001225F8();
        func_00110B90();
        func_001092B8();
        func_0012E5E0("Main Loop");
        if (D_001D3A6C == 0) {
            func_00109430();
        }
        func_00130950();
        func_00140188();
        func_0012E7B0();
        func_00106FD0();
        do {
            func_00143138();
            D_001D3A40 = func_00140A78() == 0;
            if (D_001D3A6C == 0) {
                func_00106F68();
            }
        } while (func_00106FE0() != 0);
    }
}

void func_00106BD0(void)
{
    D_00219004 = 1;
}

void func_00106BE0(void)
{
    D_001D3A48 = 1;
}

void func_00106BF0(void)
{
    D_001D3A48 = 0;
}

void func_00106C00(void)
{
    D_001D3A4C = 1;
}

int func_00106C10(void)
{
    int n;

    if (D_001D3A60[D_001D3914] != 0) {
        return 1;
    }
    if (D_001D3A48 == 0 && (func_0012A358(D_001D3A50) & 2) && (func_0012A390(D_001D3A50) & 1)) {
        func_0012F470(func_0012F480() == 0);
    }
    if (func_0012A358(D_001D3A50) & D_001D3A54) {
        D_001D3A48 ^= 1;
    }
    n = D_001D3A48 ^ 1;
    if (n != 0) {
        if (func_0012A390(1) & 2) {
            n += 20;
        }
        if (func_0012A390(1) & 1) {
            n += 20;
        }
        return n;
    }
    n = 0;
    if (func_0012A358(D_001D3A50) & D_001D3A58) {
        n = 1;
    }
    if (func_0012A390(D_001D3A50) & D_001D3A5C) {
        n = 1;
    }
    if (D_001D3914 == 1 && n == 0 && (func_0012A390(D_001D3A50) & 0x800)) {
        func_00140178();
    }
    return n;
}

void func_00106D80(int port, int toggle, int step, int repeat)
{
    D_001D3A50 = port;
    D_001D3A54 = toggle;
    D_001D3A58 = step;
    D_001D3A5C = repeat;
}

int func_00106DA8(void)
{
    int flags = D_001D3910;
    int cd = flags & 0x100;
    int dvd = flags & 0x200;
    int type;

    if (cd) {
        return 1;
    }
    if (dvd) {
        return 2;
    }
    if (flags & 0x2000) {
        switch (sceCdGetDiskType()) {
        case 0x12:
            return 1;
        case 0x14:
            return 2;
        }
        D_001D3910 |= 0x400;
    }
    return 2;
}

void func_00106E28(void)
{
    sceSifInitRpc(0);
    if (!(D_001D3910 & 0x400)) {
        func_001433A8("sceCdInit.\n");
        sceCdInit(0);
        sceCdMmode(func_00106DA8());
        func_0019DEC8();
    }
}

void func_00106E90(void (*f)(void))
{
    D_00219000 = f;
}

void func_00106EA0(void)
{
    D_00219008 = 0;
    D_001D3A6C = 1;
}

void func_00106EB8(void)
{
}

func_00106EC0(void)
{
    int field;

    D_001D3A3C++;
    if (D_001D3A6C != 0 && sceGsSyncPath(1, 0) == 0) {
        func_00142C70();
        field = ((int)(*(volatile long *)0x12001000 >> 13) ^ 1) & 1;
        func_00142158(field);
        func_001090D0(field);
        func_00142C08();
        if (D_00219008 != 0) {
            D_00219008 = 0;
            func_00109330();
        }
    }
}

void func_00106F68(void)
{
    int field;

    func_00142C70();
    field = ((int)(*(volatile long *)0x12001000 >> 13) ^ 1) & 1;
    func_001421F8(field);
    func_001090D0(field);
    func_00142BC8();
    func_00109330();
    D_00219008 = 0;
}

void func_00106FD0(void)
{
    D_00219008 = 1;
}

int func_00106FE0(void)
{
    return D_00219008;
}

void func_00106FF0(int n)
{
    int i;

    if (--n >= 0) {
        for (i = 0; i < 1000; i++) {
            func_00106FF0(n);
        }
    }
}

void func_00107038(void)
{
    if (D_0021580A & 0x20) {
        func_00106FF0(3);
    }
}

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC8B8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC8C8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC8D8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC8E8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC8F8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC908);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC918);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC928);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC938);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC948);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC958);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC968);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC978);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC988);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC998);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC9A8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC9B8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC9C8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC9D8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC9E8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FC9F8);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FCA08);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FCA18);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FCA28);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FCA38);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FCA48);

INCLUDE_RODATA("asm/nonmatchings/cdfile", D_001FCA58);

int func_00107070(const char *name)
{
    char path[32];

    func_001BE248(path, "iop/%s", name);
    if (D_001D3910 & 2) {
        return func_00146E20(path);
    }
    return func_00146E78(path);
}

int func_001070C8(char *buf)
{
    func_001BCF94(buf, D_001D3B58, sizeof(D_001D3B58));
    return sizeof(D_001D3B58);
}

int func_001070F0(char *buf)
{
    int n;

    if (D_001D3910 & 2) {
        n = func_001BE248(buf, "icon=host0:%s/dev/sys_net.ico", D_001D3918);
        n += func_001BE248(buf + n + 1, "iconsys=host0:%s/dev/icon.sys", D_001D3918);
        return n + 1;
    }
    func_001BCF94(buf, D_001D3B90, sizeof(D_001D3B90));
    return sizeof(D_001D3B90);
}

int func_00107188(char *buf)
{
    func_001BCF94(buf, D_001D3BD0, sizeof(D_001D3BD0));
    return sizeof(D_001D3BD0);
}

void func_001071B0(char *buf, int err)
{
    switch (-err) {
    case 0x10000:
        strcpy(buf, "EBINDMISS");
        break;
    case 0x10004:
        strcpy(buf, "EVERSIONMISS");
        break;
    case 0x10001:
        strcpy(buf, "ECALLMISS");
        break;
    default:
        func_001BE248(buf, "%d", err);
        break;
    }
}

void func_001072B0(void)
{
    int img = func_00107070(IOP_IMAGE_FILE);

    while (sceSifRebootIop(img) == 0) {
    }
    while (sceSifSyncIop() == 0) {
    }
}


void func_00107300(IopModule *m)
{
    char buf[0x100];
    int name;
    int len;
    int failed;
    char *args;
    int id;
    int i;

    for (i = 0; m[i].name != NULL; i++) {
        failed = 0;
        len = 0;
        args = NULL;
        name = func_00107070(m[i].name);
        if (m[i].args != NULL) {
            args = buf;
            len = m[i].args(buf);
        }
        while (1) {
            id = sceSifLoadModule(name, len, args);
            if (id >= 0) {
                func_001433A8("[%2d] Load Module: (%s) len:(%d)\n", id, name, len);
                break;
            }
            if (!failed) {
                failed = 1;
                func_001071B0(buf, id);
                func_001433A8("Can not load module: %s (%s)\n", name, buf);
            }
        }
    }
}

void func_001073F8(void)
{
    func_001433A8("IOP_IMAGE_file:%s\n", IOP_IMAGE_FILE);
    if (!(D_001D3910 & 1)) {
        func_001072B0();
        func_00106E28();
    }
    func_001A0CB8();
    func_00107300(D_001D3A70);
    if (D_001D3910 & 0x80) {
        func_00107300(D_001D3B10);
    }
}

void func_00107488(void)
{
    func_001433A8("===IOP Heap Memory===\n");
    func_001433A8("MemSize         :%08x\n", func_001A0FB8());
    func_001433A8("MaxFreeMemSize  :%08x\n", func_001A1028());
    func_001433A8("TotalFreeMemSize:%08x\n", func_001A1098());
}


/* An empty string in the original between the heap report and the assert file name. */
__asm__(".section .rodata\n\t.align 3\n\t.asciz \"\"\n\t.previous");

void func_001074F0(void)
{
    int ret;

    if (!(D_001D3910 & 0x400)) {
        ret = func_001962F0(0);
#line 90
        ASSERT(ret==SCECdComplete);
    }
    func_001BD148(D_00219810, 0, sizeof(D_00219810));
    D_00219838 = D_00219810;
    D_0021983C = D_00219810;
}

void func_00107570(void)
{
}

int func_00107578(const char *name)
{
    CdFile f;

    if (func_00108448(&f, func_00146E78(name)) == 0) {
        return -1;
    }
    return f.size;
}

void func_001075B8(const char *name, void *buf)
{
    CdFile f;

    if (D_001D838C != 0) {
        while (func_00107920(name, buf, 0, func_00107578(name)) == 0) {
            hhTaskTrans();
        }
        while (func_00107A18() == 0) {
            hhTaskTrans();
        }
        return;
    }
    func_00108448(&f, func_00146E78(name));
    func_00107760(name, buf, 0, f.size);
}

void func_00107680(const char *name, void *buf, unsigned int seek, unsigned int size)
{
    func_001433A8("cdfileRead. name:(%s) size:(%d)\n", name, size);
    if (D_001D838C != 0) {
        while (func_00107920(name, buf, seek, size) == 0) {
            hhTaskTrans();
        }
        while (func_00107A18() == 0) {
            hhTaskTrans();
        }
        return;
    }
    func_00107760(name, buf, seek, size);
}

void func_00107760(const char *name, char *buf, unsigned int seek, unsigned int size)
{
    CdFile f;
    unsigned int n;

    func_00108448(&f, func_00146E78(name));
    f.lsn += seek >> 11;
    seek &= 0x7FF;
    if (seek != 0) {
        do {
            while (sceCdRead(f.lsn, 1, D_00219010, &D_001D3BE8) == 0) {
                func_00107CA0();
            }
            sceCdSync(0);
        } while (sceCdGetError() != 0);
        n = 0x800;
        n -= seek;
        if (size < n) {
            n = size;
        }
        func_001BCF94(buf, D_00219010 + seek, n);
        buf += n;
        size -= n;
        f.lsn++;
    }
    n = size >> 11;
    if (n != 0) {
        do {
            while (sceCdRead(f.lsn, n, buf, &D_001D3BE8) == 0) {
                func_00107CA0();
            }
            sceCdSync(0);
        } while (sceCdGetError() != 0);
        buf += n << 11;
        size -= n << 11;
        f.lsn += n;
    }
    if (size != 0) {
        do {
            while (sceCdRead(f.lsn, 1, D_00219010, &D_001D3BE8) == 0) {
                func_00107CA0();
            }
            sceCdSync(0);
        } while (sceCdGetError() != 0);
        func_001BCF94(buf, D_00219010, size);
    }
}

int func_00107920(const char *name, void *buff, unsigned int seek, unsigned int size)
{
    CdFile f;
    CdReq *next;

#line 264
    ASSERT(buff!=NULL);
    func_001433A8("cdfileReadStart( %s,buff:%p,seek:%x,size:%x)\n", name, buff, seek, size);
    if (D_0021983C->state != 0) {
        return 0;
    }
    {
        func_00108448(&f, func_00146E78(name));
        D_0021983C->state = 1;
        next = D_0021983C + 1;
        D_0021983C->lsn = f.lsn + (seek >> 11);
        D_0021983C->buf = buff;
        D_0021983C->size = size;
        D_0021983C->off = seek & 0x7FF;
        D_0021983C = next < CD_QUEUE_END ? next : D_00219810;
    }
    return 1;
}

int func_00107A18(void)
{
    return D_00219838->state == 0;
}

#ifdef NON_MATCHING /* four instructions short; request registers and delay slots differ */
void func_00107A30(void)
{
    CdReq *r;
    CdReq *head;
    CdReq *next, *request;
    CdReq **active;
    int lsn, lsn_after, state_after;
    void *buf;
    char *buffer_after;
    unsigned int n, sectors, remaining;

    switch (D_00219838->state) {
    case 0:
        break;
    case 1:
        active = &D_00219838;
        r = *active;
        if (r->off != 0)
            goto scratch;
        r->state = 3;
        goto body;
    case 2:
        if (sceCdSync(1) != 0) {
            break;
        }
        if (sceCdGetError() != 0) {
            goto retry;
        }
        r = D_00219838;
        n = 0x800;
        n -= r->off;
        if (r->size < n) {
            n = r->size;
        }
        func_001BCF94(r->buf, D_00219010 + r->off, n);
        head = D_00219838;
        lsn_after = head->lsn + 1;
        remaining = head->size - n;
        buffer_after = head->buf + n;
        state_after = head->state + 1;
        head->lsn = lsn_after;
        head->size = remaining;
        head->buf = buffer_after;
        head->off = 0;
        head->state = state_after;
    case 3:
        active = &D_00219838;
    body:
        request = D_00219838;
        sectors = request->size >> 11;
        if (sectors == 0) {
            request->state = 5;
            goto tail;
        }
        lsn = request->lsn;
        buf = request->buf;
        goto issue;
    case 4:
        if (sceCdSync(1) != 0) {
            break;
        }
        if (sceCdGetError() != 0) {
            goto retry;
        }
        r = D_00219838;
        sectors = r->size >> 11;
        r->lsn += sectors;
        r->size -= sectors << 11;
        r->buf += sectors << 11;
        if (r->size == 0) {
            goto done;
        }
        r->state++;
    case 5:
    tail:
        active = &D_00219838;
        r = *active;
        if (r->size == 0) {
            goto done;
        }
    scratch:
        lsn = r->lsn;
        buf = D_00219010;
        sectors = 1;
    issue:
        if (sceCdRead(lsn, sectors, buf, &D_001D3BE8) != 0)
            (*active)->state++;
        break;
    case 6:
        if (sceCdSync(1) != 0) {
            break;
        }
        if (sceCdGetError() != 0) {
        retry:
            D_00219838->state--;
            break;
        }
        func_001BCF94(D_00219838->buf, D_00219010, D_00219838->size);
    done:
        r = D_00219838;
        next = r + 1;
        r->state = 0;
        D_00219838 = next < CD_QUEUE_END ? next : D_00219810;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cdfile", func_00107A30);
#endif

void func_00107CA0(void)
{
    SemaParam p;
    int sema;

    func_001433A8(">>>>>>>>>>>>>>>>>>> _sce_cd_read_wait is called.\n");
    p.maxCount = 1;
    p.initCount = 0;
    p.option = 0;
    sema = CreateSema(&p);
    SetAlarm(480, func_00107D08, (void *)sema);
    WaitSema(sema);
    DeleteSema(sema);
}

void func_00107D08(int id, unsigned short time, void *arg)
{
    iSignalSema((int)arg);
    __asm__ volatile("sync.l\n\tei");
}

void func_00107D30(void)
{
    D_00219AC0 = 0;
    D_00231AC8 = 0;
    D_00231B10 = 0;
    D_00231AD0 = 0;
    if (!(D_001D3910 & 0x400)) {
        func_00107D88();
    }
}
