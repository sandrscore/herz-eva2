extern char D_001F15B0[];
extern int  FUN_00187db8(char *tbl, int n, int state);
extern void FUN_00189190(int arg, int a, int b, int c);
extern void FUN_00187c40(int arg);
extern void FUN_00187a90(int arg);

void chara_001879b8(int arg)
{
    int state = 0;
    for (;;) {
        state = FUN_00187db8(D_001F15B0, 3, state);
        switch (state) {
        case 0: FUN_00189190(arg, 0, 0, 0); break;
        case 1: FUN_00187c40(arg); break;
        case 2: FUN_00187a90(arg); break;
        default: return;
        }
    }
}

extern int  FUN_0017c548(int n);
extern void FUN_00182f30(int n);
extern void FUN_0016dda8(int b, int *x, int *y, int *z);
extern int  FUN_00163900(void);
extern int  FUN_0016e720(int a, unsigned char b, int y, int z, int x, int t);
extern void FUN_0016e090(int h, int b, int on);
extern void FUN_00182fa8(void);
extern void FUN_0016e870(int t);

void evseq_001715d8(int a, int b, int wait)
{
    int v[3];
    int h;
    if (FUN_0017c548(3))
        return;
    if (wait > 0)
        FUN_00182f30(wait);
    FUN_0016dda8(b, &v[0], &v[1], &v[2]);
    h = FUN_0016e720(a, b, v[1], v[2], v[0], FUN_00163900());
    if (wait > 0) {
        FUN_0016e090(h, b, 1);
        FUN_00182fa8();
        FUN_0016e090(h, b, 0);
    }
    FUN_0016e870(FUN_00163900());
}

typedef float Mat[4][4];
typedef struct { char pad0[7]; unsigned char local; char pad1[8]; float pos[3]; } HHModelSub; /* pos +16 */
typedef struct { char pad0[192]; Mat local; char pad1[256 - 256]; HHModelSub *sub; char pad2[320 - 260]; struct { void *obj; } *parent; } HHModelWork;
typedef struct { char pad0[228]; HHModelWork *work; char pad1[244 - 232]; unsigned short objtype; } HHModel;
typedef struct { int cam; } HHScene;
extern HHScene *FUN_00139138(void);
extern float  (*FUN_00111b20(int cam))[4];
extern float  (*FUN_00121c00(void *obj))[4];
extern void    FUN_001988f8(Mat out, float (*a)[4], float (*b)[4]);
extern void    FUN_00198b78(float *dst, float *src);
extern void    FUN_001988c8(float *out, Mat m, float *v);

float hhmodel_0011a390(HHModel *self)
{
    HHModelWork *w = self->work;
    HHModelSub *s = w->sub;
    float (*cam)[4];
    Mat m, tmp;
    float out[4], v[4];

    if (s == 0)
        return 0.0f;
    cam = FUN_00111b20(FUN_00139138()->cam);
    if (self->objtype != 0x4f4d || !s->local) {
        FUN_001988f8(m, cam, FUN_00121c00(self));
    } else {
        FUN_001988f8(tmp, FUN_00121c00(w->parent->obj), w->local);
        FUN_001988f8(m, cam, tmp);
    }
    FUN_00198b78(v, s->pos);
    v[3] = 1.0f;
    FUN_001988c8(out, m, v);
    return out[2] / (1.0f / out[3]);
}
