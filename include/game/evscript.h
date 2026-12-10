#ifndef GAME_EVSCRIPT_H
#define GAME_EVSCRIPT_H
/* Event-script interpreter state (restore.c helpers, unk_20e0a0 command handlers). */

typedef struct EvClass {
    char pad0[0x20];
    int (*f20)();                   /* +0x20 */
    char pad24[8];
    int (*f2C)();                   /* +0x2C */
    void (*f30)();                  /* +0x30 */
    void (*f34)();                  /* +0x34 */
} EvClass;

typedef struct EvObj {
    int type;                       /* +0x00 9: skippable */
    char pad4[8];
    EvClass *cls;                   /* +0x0C */
    char pad10[0x1C];
    int face;                       /* +0x2C */
    char pad30[0x24];
    int autoskip;                   /* +0x54 */
} EvObj;

typedef struct EvCmd {
    unsigned short op;
    short pad2;
    int arg;                        /* +0x04 */
} EvCmd;

typedef struct EvResult {
    int kind;                       /* +0x00 */
    int f4;
    int f8;                         /* +0x08 */
    int fC;                         /* +0x0C */
    int f10;
    int f14;
    int f18;                        /* +0x18 */
} EvResult;

typedef struct EvCtx {
    EvObj *obj;                     /* +0x00 */
    int pad4[2];
    char *code;                     /* +0x0C */
    int pad10;
    unsigned int n;                 /* +0x14 */
    int *ofs;                       /* +0x18 */
    int pad1C;
    unsigned int pc;                /* +0x20 */
    struct HHObject *prim;          /* +0x24 fade primitive */
    int pic;                        /* +0x28 */
    int bg;                         /* +0x2C */
    int voice[2];                   /* +0x30 */
    int cutin;                      /* +0x38 */
    int skip;                       /* +0x3C */
    EvResult *res;                 /* +0x40 */
    int f44;                        /* +0x44 */
    int f48;                        /* +0x48 */
    int f4C;                        /* +0x4C */
    int f50;                        /* +0x50 */
    int f54;                        /* +0x54 */
    int f58;                        /* +0x58 */
    int f5C;                        /* +0x5C */
    int nowait;                     /* +0x60 */
    unsigned char debug;            /* +0x64 */
} EvCtx;

extern EvCtx *D_001DE41C;           /* the running script */

#endif
