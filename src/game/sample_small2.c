extern int FUN_00166c10(int id);
extern int FUN_001680f8(int id);

int cpconst_00158928(int unused, int *out)
{
    int id, n = 0;
    for (id = 1; id < 17; id++) {
        if (FUN_00166c10(id) && FUN_001680f8(id)) {
            *out++ = id;
            n++;
        }
    }
    return n;
}

typedef struct { char pad0[24]; int win; } ChooseEnt;
extern ChooseEnt *D_003141E0[];
extern void FUN_0014c268(int win, int a, int b);

void choose_0014e870(int idx)
{
    if (idx != -1)
        FUN_0014c268(D_003141E0[idx]->win, 2, 1);
}

typedef struct { int pad0; void *tex; } HHFont;
extern void  FUN_00130728(void *tex);
extern void  FUN_00115d78(HHFont *self, int a, int b, int c, int d);
extern void *FUN_00130bf8(int a, int b);

void hhfont_00116e98(HHFont *self, int name, int a, int b, int c)
{
    if (self->tex)
        FUN_00130728(self->tex);
    FUN_00115d78(self, a, b, c, 0);
    self->tex = FUN_00130bf8(name, 1);
}

typedef struct { char pad0[16]; unsigned int flags; char pad1[16]; } Chr; /* 36 bytes */
extern Chr *D_00323DC8;
extern unsigned int D_00323DCC;
extern void FUN_0018da08(Chr *c);

void chara_0018b488(void)
{
    unsigned int i;
    for (i = 0; i < D_00323DCC; i++)
        if (D_00323DC8[i].flags & 4)
            FUN_0018da08(&D_00323DC8[i]);
}
