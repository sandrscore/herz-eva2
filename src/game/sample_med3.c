extern int FUN_0014b898(int name, int a, int b, int c);
extern int FUN_0016ed58(int flags, int id);
static int restore_0016ec40(int flags, int id);

int restore_0016ebd0(int flags, int name)
{
    int id = -1;
    if (name)
        id = FUN_0014b898(name, 0, 0, 100);
    if (flags & 0x8000)
        return FUN_0016ed58(flags, id);
    return restore_0016ec40(flags, id);
}

typedef struct { char pad0[32]; int busy; char pad1[4]; int cur; } EvState;
extern EvState *D_001DE41C;
extern int  FUN_0016eb70(void);
extern int  FUN_0016db08(void);
extern void FUN_0017a9b0(int h);
extern void FUN_0016e7a0(int t);
extern int  FUN_00163900(void);
extern void FUN_0016e8e0(void);
extern void FUN_00138838(int n);
extern void FUN_0016f2a0(int id);
extern void FUN_0017a968(int h);
extern int  FUN_0016dc70(void);
extern void FUN_0017a9f8(int n);

static int restore_0016ec40(int flags, int id)
{
    int h = FUN_0016eb70();
    if (flags & 2)
        FUN_0016e7a0(0);
    else if (FUN_0016db08()) {
        FUN_0017a9b0(h);
        FUN_0016e7a0(0);
    } else
        FUN_0016e7a0(FUN_00163900());
    FUN_0016e8e0();
    FUN_00138838(31);
    D_001DE41C->cur = id;
    if (id < 0)
        return 0;
    FUN_0016f2a0(id);
    if (!(flags & 2))
        FUN_0017a968(h);
    if (flags & 4)
        return 1;
    D_001DE41C->busy++;
    if (!FUN_0016dc70())
        FUN_0017a9f8(1);
    D_001DE41C->busy--;
    return 1;
}

extern char *FUN_0016da78(void);
extern void  FUN_0016b7f0(int win, char *text);
extern void  FUN_0016bf40(int win);
extern void  FUN_0016b770(int win, char *text);
extern int   FUN_0016da90(char *buf);

int window_0016c0a8(int win, const char *s)
{
    char *buf = FUN_0016da78();
    char *d = buf;
    char *start = buf;
    while (*s) {
        if (*s == '$') {
            if (s[1] == 'k') {
                *d = 0;
                FUN_0016b7f0(win, start);
                s += 2;
                FUN_0016bf40(win);
                start = d;
                continue;
            }
            if (s[1] == 'l') {
                s += 2;
                FUN_0016b770(win, start);
                d = buf;
                start = buf;
                if (*s == '\n')
                    s++;
                continue;
            }
        }
        *d++ = *s++;
    }
    *d = 0;
    FUN_0016b7f0(win, start);
    FUN_0016bf40(win);
    return FUN_0016da90(buf);
}
