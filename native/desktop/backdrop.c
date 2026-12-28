/* The clouds of the title screen and the credits are a flat grid just large enough for 4:3. For a wider picture this
 * adds cells to its sides and its far edge, before the game reads the mesh. The new cells go on
 * with the same texture and repeat the grid's slight warp mirrored, so nothing is stretched. */
#include "common.h"

#define NULL 0
enum { SIDE = 60, FAR = 8, SHRINK = 4 };        /* cells, enough for 32:9; positions have 16 bits */

/* One triangle strip. The four tables follow the header, each at a multiple of 16 bytes. */
typedef struct Mesh {
    char magic[4];
    int i4, count;                  /* +0x08 */
    char padC[0x10];
    float scale;                    /* +0x1C */
    char pad20[8];
    int size;                       /* +0x28 */
    char pad2C[0x10];
    int count2;                     /* +0x3C */
    char pad40[0x10];
} Mesh;
typedef struct Pos { int x, y; } Pos;           /* the low 16 bits */
typedef struct Uv { short u, v, pad[2]; } Uv;
typedef struct Entry { int name[3], id, size; } Entry;
typedef struct Archive { int i0; unsigned short flags, count; int ofs[1]; } Archive;
typedef struct Grid {
    int cols, rows, x[64], y[64];
    Uv uv[64][64];                  /* [row][column] */
    float u[3], v[3];               /* the plane u = u[0] x + u[1] y + u[2] through them */
} Grid;

extern Archive *D_0032F958[64];
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern void hhFileLoadByID(int id, void *dst);
extern int hhFileArchiveLoad(const char *name);
extern void func_00114F88(int arc);                             /* archive free */
extern void func_001BCF94(void *dst, void *src, int size);      /* memcpy */

static int arc = -1, was, *slot;
static void *made;

static int find(int *list, int *count, int value)
{
    int i, k;

    for (i = 0; i < *count && list[i] < value; i++)
        ;
    if (i == *count || list[i] != value) {
        for (k = (*count)++; k > i; k--)
            list[k] = list[k - 1];
        list[i] = value;
    }
    return i;
}

/* Least squares over the grid, whose columns and rows are independent */
static void fit(Grid *g, float *plane, int second)
{
    float mx = 0, my = 0, m = 0, xx = 0, yy = 0, xm = 0, ym = 0;
    int c, r, n = g->cols * g->rows;

    for (r = 0; r < g->rows; r++)
        for (c = 0; c < g->cols; c++) {
            mx += (float)g->x[c] / n, my += (float)g->y[r] / n;
            m += (float)(second ? g->uv[r][c].v : g->uv[r][c].u) / n;
        }
    for (r = 0; r < g->rows; r++)
        for (c = 0; c < g->cols; c++) {
            float x = g->x[c] - mx, y = g->y[r] - my, t = (second ? g->uv[r][c].v : g->uv[r][c].u) - m;

            xx += x * x, yy += y * y, xm += x * t, ym += y * t;
        }
    plane[0] = xm / xx, plane[1] = ym / yy, plane[2] = m - plane[0] * mx - plane[1] * my;
}

static int mirror(int i, int n)
{
    int period = 2 * (n - 1);

    i = (i % period + period) % period;
    return i < n ? i : period - i;
}

static int near(float f)
{
    return f < 0 ? (int)(f - 0.5f) : (int)(f + 0.5f);
}

static float at(float *plane, float x, float y)
{
    return plane[0] * x + plane[1] * y + plane[2];
}

typedef struct Out { Pos *pos; Uv *uv; int count; } Out;

static void put(Out *o, Pos p, Uv t)
{
    if (o->pos != NULL)
        o->pos[o->count] = p, o->uv[o->count] = t;
    o->count++;
}

static void again(Out *o)
{
    if (o->pos != NULL)
        put(o, o->pos[o->count - 1], o->uv[o->count - 1]);
    else
        o->count++;
}

static void vertex(Out *o, Grid *g, int c, int r)
{
    int from_c = mirror(c, g->cols), from_r = mirror(r, g->rows);
    float x = g->x[0] + c * (float)(g->x[g->cols - 1] - g->x[0]) / (g->cols - 1);
    float y = g->y[0] + r * (float)(g->y[g->rows - 1] - g->y[0]) / (g->rows - 1);
    float old_x = g->x[from_c], old_y = g->y[from_r];
    Uv t = g->uv[from_r][from_c];
    Pos p;

    if (c == from_c)
        x = old_x;
    if (r == from_r)
        y = old_y;
    t.u = near(t.u + at(g->u, x, y) - at(g->u, old_x, old_y));
    t.v = near(t.v + at(g->v, x, y) - at(g->v, old_x, old_y));
    p.x = near(x / SHRINK) & 0xFFFF;
    p.y = near(y / SHRINK) & 0xFFFF;
    put(o, p, t);
}

/* Rows r and r + 1 from column `to` down to `from`, joined to the strip like the game's rows */
static void strip(Out *o, Grid *g, int r, int from, int to)
{
    int c;

    again(o);
    if (o->count & 1)
        again(o);
    vertex(o, g, to, r + 1);
    for (c = to; c >= from; c--) {
        vertex(o, g, c, r + 1);
        vertex(o, g, c, r);
    }
}

static void build(Out *o, Grid *g, Pos *pos, Uv *uv, int count)
{
    int i, r;

    o->count = 0;
    for (i = 0; i < count; i++) {
        Pos p;

        p.x = near((float)(short)pos[i].x / SHRINK) & 0xFFFF;
        p.y = near((float)(short)pos[i].y / SHRINK) & 0xFFFF;
        put(o, p, uv[i]);
    }
    for (r = -FAR; r < 0; r++)
        strip(o, g, r, -SIDE, g->cols - 1 + SIDE);
    for (r = 0; r < g->rows - 1; r++) {
        strip(o, g, r, -SIDE, 0);
        strip(o, g, r, g->cols - 1, g->cols - 1 + SIDE);
    }
    while (o->count & 7)
        again(o);
}

/* The archive entry, packed there, unpacked and widened */
static Entry *widened(Entry *old)
{
    Mesh *mesh = func_0014A420(*(int *)(old + 1)), *to;
    Pos *pos = (Pos *)(mesh + 1);
    int n, i;
    int *word;
    Uv *uv;
    unsigned short *half;
    Grid *g = func_0014A420(sizeof(Grid));
    Entry *e;
    Out o;

    hhFileLoadByID(old->id, mesh);
    n = mesh->count;
    word = (int *)(pos + n);
    uv = (Uv *)(word + n);
    half = (unsigned short *)(uv + n);
    g->cols = g->rows = 0;
    for (i = 0; i < n && g->cols < 63 && g->rows < 63; i++) {
        find(g->x, &g->cols, (short)pos[i].x);
        find(g->y, &g->rows, (short)pos[i].y);
    }
    for (i = 0; i < n; i++)
        g->uv[find(g->y, &g->rows, (short)pos[i].y)][find(g->x, &g->cols, (short)pos[i].x)] = uv[i];
    fit(g, g->u, 0);
    fit(g, g->v, 1);
    o.pos = NULL;
    build(&o, g, pos, uv, n);
    made = func_0014A420(sizeof(Entry) + sizeof(Mesh) + 22 * o.count + 32);
    to = (Mesh *)(((unsigned int)made + sizeof(Entry) + 15) & ~15);
    e = (Entry *)to - 1;
    *e = *old;
    e->id &= 0x7FFFFFFF;            /* not packed */
    *to = *mesh;
    e->size = to->size = sizeof(Mesh) + 22 * o.count;
    to->count = to->count2 = o.count;
    to->scale = mesh->scale * SHRINK;
    o.pos = (Pos *)(to + 1);
    o.uv = (Uv *)((int *)(o.pos + o.count) + o.count);
    for (i = 0; i < o.count; i++) {
        ((int *)(o.pos + o.count))[i] = word[0];
        ((unsigned short *)(o.uv + o.count))[i] = half[0];
    }
    build(&o, g, pos, uv, n);
    func_0014A530(g);
    func_0014A530(mesh);
    return e;
}

void desktop_backdrop_open(const char *name)
{
    Archive *har;
    Entry *e;
    int i;

    arc = hhFileArchiveLoad(name);
    har = D_0032F958[arc];
    for (i = 0; i < har->count; i++) {
        e = (Entry *)((char *)har + har->ofs[i]);
        if ((unsigned int)e->id >> 24 == 0x95) {        /* the mesh: title01_.hms, staff01_.hms */
            e = widened(e);
            slot = &har->ofs[i];
            was = *slot;
            *slot = (char *)e - (char *)har;
            break;
        }
    }
}

void desktop_backdrop_close(void)
{
    if (made != NULL)
        func_0014A530(made), *slot = was;
    made = NULL;
    func_00114F88(arc);
}
