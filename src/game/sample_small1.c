typedef struct { int pad0; int v; char pad1[8]; } TextEnt;          /* 16 bytes */
typedef struct {
    char pad0[20]; int color;                                        /* +20 */
    short pad1; short count;                                         /* +26 */
    char pad2[64 - 28];
    TextEnt ent[1];                                                  /* +64 */
} TextWork;
typedef struct { char pad0[228]; TextWork *work; } TextObj;
extern int FUN_00131818(TextObj *self, int color);

int hhtext_00132c20(TextObj *self, int color)
{
    TextWork *w = self->work;
    int i;
    for (i = 0; i < w->count; i++)
        w->ent[i].v = color;
    w->color = color;
    return FUN_00131818(self, color);
}

typedef struct { int pad0; short h; short pad1; int pad2; } OptTbl;    /* 12 bytes */
typedef struct { int pad0; int arg; int pad1; int enable; OptTbl *tbl; } OptItem; /* 20 bytes */
typedef struct { OptItem *items; char pad0[100]; int sel[23]; int count; } Option; /* sel +104, count +196 */
extern void FUN_0017c5a8(int arg, int h);

void option_0017c110(Option *o)
{
    int i;
    OptItem *it = o->items;
    for (i = 0; i < o->count; i++, it++) {
        if (it->enable > 0)
            FUN_0017c5a8(it->arg, it->tbl[o->sel[i]].h);
    }
}

typedef struct { char pad0[44]; signed char vol; signed char pan; signed char state; char pad1; void *buf; } SeSlot;
extern int  FUN_001be248(char *dst, const char *fmt, ...);  /* sprintf */
extern void FUN_0010d2f0(SeSlot *se, const char *path);
extern void FUN_001bd148(void *p, int c, int n);           /* memset */

void soundse_0010fb30(SeSlot *se, const char *name)
{
    char path[32];
    FUN_001be248(path, "%s.bin", name);
    FUN_0010d2f0(se, path);
    se->vol = 127;
    se->pan = 64;
    FUN_001bd148(se->buf, 0, 381);
    se->state = -1;
}

typedef struct { int head; int v[16]; } CpRel;                       /* 68 bytes */
extern CpRel D_00317200[];

void cprel_00155af0(int idx, CpRel *out)
{
    int i;
    for (i = 0; i < 16; i++)
        out->v[i] = D_00317200[idx].v[i];
}
