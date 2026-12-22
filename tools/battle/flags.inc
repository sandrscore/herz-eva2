#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }

static inline int btFlagGet(char *flag, int n) { return flag[n >> 3] & (1 << (n & 7)); }
static inline int btFlagMask(char *flag, int m) { return *flag & m; }
static inline void btFlagOn(char *flag, int n) { flag[n >> 3] |= 1 << (n & 7); }
static inline void btFlagOff(char *flag, int n) { flag[n >> 3] &= ~(1 << (n & 7)); }
static inline void btFlagSet(char *flag, int n, int on)
{
    if (on) {
        flag[n >> 3] |= 1 << (n & 7);
    } else {
        flag[n >> 3] &= ~(1 << (n & 7));
    }
}
static inline int btBit(int v, int m) { return v & m; }
/* Appends to a fixed list, ignoring what does not fit. */
static inline void btUlistAdd(BtUlist *list, int id)
{
    if (list->x0 < 16) {
        list->x4[list->x0++] = id;
    }
}
/* Signed difference of two angles (0x10000 is a full turn). */
static inline int btAngleDiff(int a, int b)
{
    int d = (a - b) & 0xFFFF;

    if (d > 0x7FFF) {
        d -= 0x10000;
    }
    return d;
}
static inline void btObjPosSet(HHObject *o, float x, float y)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->flags |= 0x440000;
}
static inline void btObjPosXyz(HHObject *o, float x, float y, float z)
{
    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
    o->flags |= 0x440000;
}
static inline void btObjPosVec(HHObject *o, BtPos *p)
{
    *(BtPos *) o->pos = *p;
    o->flags |= 0x440000;
}
/* Bit 21 is set when any axis has a scale other than one. */
static inline void btObjScaleSet(HHObject *o, float x, float y, float z)
{
    o->scale[2] = z;
    o->scale[1] = y;
    o->scale[0] = x;
    o->flags |= 0x440000;
    o->flags = (o->flags & ~0x200000) | ((x != 1.0f || y != 1.0f || z != 1.0f) << 21);
}
