#ifndef GAME_EVSCRIPT_H
#define GAME_EVSCRIPT_H
/* Event-script interpreter state (restore.c helpers, unk_20e0a0 command handlers). */

typedef struct MsgArg {
    int win;                        /* +0x00 window type */
    char *text;                     /* +0x04 */
    int speed;                      /* +0x08 */
    int facewin;                    /* +0x0C */
    int kao;                        /* +0x10 */
} MsgArg;

typedef struct EvClass {
    void (*msg)(MsgArg *m);         /* +0x00 */
    int (*f4)();                    /* +0x04 */
    int (*f8)();                    /* +0x08 */
    void (*fC)();                   /* +0x0C */
    int (*f10)();                   /* +0x10 */
    void (*f14)();                  /* +0x14 */
    int f18;
    int (*f1C)();                   /* +0x1C */
    int (*f20)();                   /* +0x20 */
    void (*f24)();                  /* +0x24 */
    char pad28[4];
    int (*f2C)();                   /* +0x2C */
    void (*f30)();                  /* +0x30 */
    void (*f34)();                  /* +0x34 */
} EvClass;

typedef struct EvObj {
    int type;                       /* +0x00 9: skippable */
    int f4;
    int sel;                        /* +0x08 fixed message, -1 none */
    EvClass *cls;                   /* +0x0C */
    int f10;
    int chara;                      /* +0x14 */
    int f18;                        /* +0x18 */
    int f1C;                        /* +0x1C */
    int f20;                        /* +0x20 */
    int who1;                       /* +0x24 */
    int who0;                       /* +0x28 */
    int face;                       /* +0x2C */
    int f30;                        /* +0x30 */
    char pad34[0x14];
    int (*test)(int who);           /* +0x48 */
    void (*f4C)(int a);             /* +0x4C */
    int a50;                        /* +0x50 */
    int autoskip;                   /* +0x54 */
    int f58;
    int side;                       /* +0x5C */
    int pick;                       /* +0x60 1-based, 0 random */
    int f64;
    int pilot[3];                   /* +0x68 */
} EvObj;

typedef struct EvCmd {
    unsigned short op;
    short pad2;
    int arg;                        /* +0x04 */
} EvCmd;

typedef struct EvResult {
    enum EvResKind { EV_RES_NONE } kind;  /* +0x00 an enum: stores reorder past int stores */
    short a4;                       /* +0x04 */
    short a6;                       /* +0x06 */
    enum EvResSel { EV_SEL_NONE } f8;     /* +0x08 (enum, as kind) */
    int fC;                         /* +0x0C */
    int f10;                        /* +0x10 */
    int f14;                        /* +0x14 */
    int f18;                        /* +0x18 */
} EvResult;

typedef struct EvAlert {
    int mode;                       /* +0x00 0 idle, 1 blink, 2 flash */
    int timer;                      /* +0x04 */
    int spr[2];                     /* +0x08 */
    struct HHObject *prim;          /* +0x10 */
} EvAlert;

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
    int alerttask;                  /* +0x44 alert overlay task */
    EvAlert alert;                  /* +0x48 */
    int f5C;                        /* +0x5C */
    int nowait;                     /* +0x60 */
    unsigned char debug;            /* +0x64 */
    unsigned char f65;
    unsigned char f66;              /* +0x66 */
} EvCtx;

extern EvCtx *D_001DE41C;           /* the running script */

#endif
