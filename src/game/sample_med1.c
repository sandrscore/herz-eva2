typedef struct { int a, b, c, d; char pad[84]; } OptPart;          /* 100 bytes */
typedef struct { char pad[1236]; OptPart part[1]; } OptBig;
extern OptBig D_0031E7C0;
extern void FUN_0014b5a0(int obj, int x, int y);
extern int  FUN_0016ba68(int obj, int x, int y);

int option_0017e028(int idx, int x, int y)
{
    FUN_0014b5a0(D_0031E7C0.part[idx].a, x, y);
    FUN_0014b5a0(D_0031E7C0.part[idx].b, x, y);
    FUN_0014b5a0(D_0031E7C0.part[idx].c, x + 248, y - 8);
    return FUN_0016ba68(D_0031E7C0.part[idx].d, x, y);
}
