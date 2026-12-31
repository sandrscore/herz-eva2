/* Frame interpolation (motion.h).
 *
 * The game takes 60 steps a second and draws one picture for each. A faster screen gets pictures in between, for
 * which every corner goes in a straight line from where it was in the last step to where it is now. The game knows
 * nothing of it.
 *
 * A corner in the 3D world is kept as the vertex program had it before the division by its distance. There it is the
 * model's corner times the matrices of its bones and the camera, so going evenly from one to the other is the same as
 * going evenly between the matrices.
 *
 * Which corner is which: the game numbers its objects, and a model has the same corners in the same order in every
 * step, also those that are not drawn. What was not there one step before is taken to stand still in the world, so
 * only the camera moves it. */
#include "motion.h"
#include "platform.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { OBJECTS = 4096, CAMERAS = 8, SLOTS = 8192 };
typedef struct { float x, y, z, w, s, t, fog, color[4], facing[4]; int object; } Corner;    /* x, y, z, s, t: times the distance w */
/* Flat, with its corners in gpu.c's list and in `flat`. moved, changed: since the step before, in pixels and in color */
typedef struct { int object; unsigned first, count, kept; float moved; int changed; } Shape;
typedef struct { unsigned number; int camera, corners, shapes, first_corner, first_shape, before; float moved; bool jumped; } Object;
typedef struct { unsigned number; double to[4][4], back[4][4]; bool known; } Camera;    /* [column][row]. back: to the step before */
typedef struct {
    Corner *corners;
    Shape *shapes;
    GpuVertex *flat;
    int *corner_order, *shape_order;    /* by object */
    unsigned corner_count, corner_room, shape_count, shape_room, corner_order_room, shape_order_room, flat_room;
    Object objects[OBJECTS];            /* the first is for no object */
    Camera cameras[CAMERAS];
    int object_count, camera_count;
    short slots[SLOTS];                 /* by number, 0 if free */
} Step;

static Step steps[2], *now = &steps[0], *past = &steps[1];
static int object, camera, matrix_at;
static bool steady;
bool motion_on;

static void *grow(void *list, unsigned count, unsigned *room, size_t size)
{
    if (count <= *room)
        return list;
    *room = SDL_max(count, *room * 2);
    list = realloc(list, *room * size);
    if (!list)
        platform_fail(__FILE__, __LINE__, "out of memory");
    return list;
}

/* The place of a number in the table, or the free one where it would go */
static short *slot(Step *s, unsigned number)
{
    unsigned i = number * 2654435761u % SLOTS;
    while (s->slots[i] && s->objects[s->slots[i]].number != number)
        i = (i + 1) % SLOTS;
    return &s->slots[i];
}

static void clear(Step *s)
{
    s->corner_count = s->shape_count = 0;
    s->object_count = 1, s->camera_count = 0;
    memset(&s->objects[0], 0, sizeof(s->objects[0]));
    s->objects[0].camera = -1;
    memset(s->slots, 0, sizeof(s->slots));
}

static void start(void)
{
    if (!motion_on)
        clear(now), object = 0, camera = -1, motion_on = true;
}

void motion_camera(unsigned number)
{
    start();
    matrix_at = 0;
    for (camera = 0; camera < now->camera_count; camera++)
        if (now->cameras[camera].number == number)
            return;
    if (camera == CAMERAS) {
        camera = -1;
        return;
    }
    now->cameras[now->camera_count++] = (Camera){.number = number};
}

void motion_matrix(const float two[2])
{
    if (camera < 0 || matrix_at == 8)
        return;
    double *to = now->cameras[camera].to[matrix_at / 2] + matrix_at % 2 * 2;
    to[0] = two[0], to[1] = two[1];
    if (++matrix_at == 8)               /* the picture's place on the PS2's screen */
        for (int c = 0; c < 4; c++)
            now->cameras[camera].to[c][0] -= 1792 * now->cameras[camera].to[c][3], now->cameras[camera].to[c][1] -= 1824 * now->cameras[camera].to[c][3];
}

void motion_object(unsigned number)
{
    start();
    object = 0;
    if (!number)
        return;
    short *s = slot(now, number);
    if (!*s) {
        if (now->object_count == OBJECTS)
            return;
        *s = now->object_count;
        now->objects[now->object_count++] = (Object){.number = number, .camera = camera};
    }
    object = *s;
}

unsigned motion_corner(float x16, float y16, float z, float q, float s, float t, float fog, const float color[4], const float facing[4])
{
    now->corners = grow(now->corners, now->corner_count + 1, &now->corner_room, sizeof(Corner));
    Corner *c = &now->corners[now->corner_count++];
    float w = 1 / q;
    /* Too near or far for the vertex program's numbers */
    if (!(fabsf(w) < 1e7f) || !(fabsf(w) > 1e-7f) || !(fabsf(x16) < 1e8f) || !(fabsf(y16) < 1e8f))
        w = 0;
    c->x = x16 / 16 * w, c->y = y16 / 16 * w, c->z = z * w, c->w = w, c->s = s * w, c->t = t * w, c->fog = fog, c->object = object;
    memcpy(c->color, color, sizeof(c->color)), memcpy(c->facing, facing, sizeof(c->facing));
    now->objects[object].corners++;
    return now->corner_count;
}

void motion_shape_begin(unsigned at)
{
    now->shapes = grow(now->shapes, now->shape_count + 1, &now->shape_room, sizeof(Shape));
    now->shapes[now->shape_count++] = (Shape){.object = object, .first = at};
    now->objects[object].shapes++;
}

void motion_shape_end(unsigned at)
{
    Shape *s = &now->shapes[now->shape_count - 1];
    s->count = at - s->first;
}

/* Lists every object's corners and shapes in the order they came. */
static void sort(Step *s)
{
    static int at_corner[OBJECTS], at_shape[OBJECTS];
    int corners = 0, shapes = 0;
    s->corner_order = grow(s->corner_order, s->corner_count, &s->corner_order_room, sizeof(int));
    s->shape_order = grow(s->shape_order, s->shape_count, &s->shape_order_room, sizeof(int));
    for (int i = 0; i < s->object_count; i++) {
        s->objects[i].first_corner = at_corner[i] = corners, s->objects[i].first_shape = at_shape[i] = shapes;
        corners += s->objects[i].corners, shapes += s->objects[i].shapes;
    }
    for (unsigned i = 0; i < s->corner_count; i++)
        s->corner_order[at_corner[s->corners[i].object]++] = i;
    for (unsigned i = 0; i < s->shape_count; i++)
        s->shape_order[at_shape[s->shapes[i].object]++] = i;
}

/* Gauss-Jordan. to = a * the inverse of b. False if there is none. */
static bool divide(double to[4][4], const double a[4][4], const double b[4][4])
{
    double m[4][8];                     /* the rows of b's and a's transposes */
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            m[r][c] = b[r][c], m[r][c + 4] = a[r][c];
    for (int c = 0; c < 4; c++) {
        int best = c;
        for (int r = c + 1; r < 4; r++)
            best = fabs(m[r][c]) > fabs(m[best][c]) ? r : best;
        if (!(fabs(m[best][c]) > 1e-12))
            return false;
        for (int k = 0; k < 8; k++) {
            double was = m[c][k];
            m[c][k] = m[best][k], m[best][k] = was;
        }
        for (int k = 7; k >= c; k--)
            m[c][k] /= m[c][c];
        for (int r = 0; r < 4; r++)
            for (int k = 7; r != c && k >= c; k--)
                m[r][k] -= m[r][c] * m[c][k];
    }
    for (int r = 0; r < 4; r++)
        memcpy(to[r], &m[r][4], sizeof(to[r]));
    return true;
}

/* Where a corner that stands still in the world was before the camera moved */
static Corner still(const Corner *c, const Camera *by)
{
    Corner p = *c;
    float *to[4] = {&p.x, &p.y, &p.z, &p.w};
    for (int r = 0; r < 4; r++)
        *to[r] = by->back[0][r] * c->x + by->back[1][r] * c->y + by->back[2][r] * c->z + by->back[3][r] * c->w;
    return p;
}

/* How far apart they are on the screen, up to its width */
static float apart(const Corner *a, const Corner *b)
{
    float x = a->x / a->w - b->x / b->w, y = a->y / a->w - b->y / b->w;
    return SDL_min(sqrtf(x * x + y * y), 512);
}

static const Camera *camera_of(const Object *o)
{
    return o->camera >= 0 && now->cameras[o->camera].known ? &now->cameras[o->camera] : NULL;
}

/* Somewhere else altogether, not just fast. Pixels in one step, on average, and in the step before: a cut comes
 * suddenly, while a pan or a shaking picture goes on. The first step of a shake may count as a jump. That only shows
 * it as the game does. */
static bool is_jump(float moved, float last, float most) { return moved > most || (moved > 24 && moved > 4 * last); }

/* Finds each object in the step before, and whether it or the camera is somewhere else altogether. Between the
 * two there would be a picture of neither. */
static void compare(void)
{
    static float last;
    double moved = 0;
    int looked = 0;
    for (int i = 0; i < now->camera_count; i++)
        for (int k = 0; k < past->camera_count; k++)
            if (past->cameras[k].number == now->cameras[i].number)
                now->cameras[i].known = divide(now->cameras[i].back, past->cameras[k].to, now->cameras[i].to);
    for (int i = 0; i < now->object_count; i++) {
        Object *o = &now->objects[i];
        const Camera *by = camera_of(o);
        o->before = i ? *slot(past, o->number) : 0;
        if (o->before && past->objects[o->before].corners != o->corners && o->corners)
            o->before = 0;              /* another model */
        double alone = 0;
        int count = 0, step = SDL_max(o->corners / 32, 1);
        for (int k = 0; by && k < o->corners; k += step) {
            const Corner *c = &now->corners[now->corner_order[o->first_corner + k]];
            Corner s = still(c, by);
            if (!(c->w > 0) || !(s.w > 0))
                continue;
            float x = c->x / c->w, y = c->y / c->w;
            if (x > 0 && x < 512 && y > 0 && y < 448)
                moved += apart(c, &s), looked++;
            if (!o->before)
                continue;
            const Corner *p = &past->corners[past->corner_order[past->objects[o->before].first_corner + k]];
            if (p->w > 0)
                alone += apart(p, &s), count++;
        }
        o->moved = count ? alone / count : 0;
        o->jumped = o->before && is_jump(o->moved, past->objects[o->before].moved, 160);
    }
    moved = looked ? moved / looked : 0;
    steady = now->camera_count && now->cameras[0].known && !is_jump(moved, last, 110);
    last = moved;
}

static Corner mix(const Corner *a, const Corner *b, float k)
{
    Corner c = *a;
    if (k == 0)
        return c;
    c.x += (b->x - a->x) * k, c.y += (b->y - a->y) * k, c.z += (b->z - a->z) * k, c.w += (b->w - a->w) * k, c.s += (b->s - a->s) * k, c.t += (b->t - a->t) * k, c.fog += (b->fog - a->fog) * k;
    for (int i = 0; i < 4; i++)
        c.color[i] += (b->color[i] - a->color[i]) * k, c.facing[i] += (b->facing[i] - a->facing[i]) * k;
    return c;
}

static int *before;                     /* each corner's number in the step before, or -1 */
static unsigned before_room;

static bool same_corner(const GpuVertex *a, const GpuVertex *b)
{
    return a->source == b->source && a->x == b->x && a->y == b->y && !a->part && !b->part && !memcmp(a->color, b->color, 4);
}

static bool world_from(const GpuVertex *g, GpuFrom *f)
{
    const Corner *a = &now->corners[g->source - 1], *b = &now->corners[(g->part ? g->other : g->source) - 1];
    const Object *o = &now->objects[a->object];
    const Camera *by = camera_of(o);
    int before_a = before[a - now->corners], before_b = before[b - now->corners];
    Corner c = mix(a, b, g->part), p;
    float part = g->part;
    if (!a->w || !b->w || !(c.w > 0))
        return false;
    if (before_a >= 0 && before_b >= 0 && past->corners[before_a].w && past->corners[before_b].w)
        p = past->corners[before_a];
    else if (by)
        p = still(a, by);
    else
        return false;
    if (g->part) {
        /* Cut at the camera. Before, the cut was elsewhere on this edge. The depth goes by the corner in front, as in
         * cut_near: right at the camera the vertex program has no number for it. */
        const float near = c.w, front = p.w, z = g->z * c.w + p.z - a->z;
        const Corner end = before_a >= 0 && before_b >= 0 && past->corners[before_a].w && past->corners[before_b].w ? past->corners[before_b] : still(b, by);
        if (front > near && end.w < near)
            part = (front - near) / (front - end.w);
        p = mix(&p, &end, part);
        p.z = z;
    }
    /* A line's corners are beside its ends. */
    float dx = g->part ? 0 : g->x - c.x / c.w, dy = g->part ? 0 : g->y - c.y / c.w;
    f->place[0] = p.x + dx * p.w, f->place[1] = p.y + dy * p.w, f->place[2] = p.z, f->place[3] = p.w;
    f->distance = c.w, f->fog = p.fog;
    f->at[0] = (part - g->part) * (b->s - a->s), f->at[1] = (part - g->part) * (b->t - a->t);
    for (int i = 0; i < 4; i++) {
        f->color[i] = SDL_clamp(g->color[i] + p.color[i] - c.color[i], 0, 255);
        f->facing[i] = p.facing[i];
    }
    return true;
}

/* A flat shape goes along if it shows the same as before, or its texture scrolls a little. The highlight of a menu
 * hops to the next line and the lines change their brightness, both at once, while a window that slides in or fades
 * goes on for several steps. What comes suddenly is shown as the game does. */
static bool shape_from(Shape *s, const Shape *was, GpuFrom *from)
{
    enum { FAR = 64, SCROLL = 4 * 16 };         /* pixels, and 1/16 texels */
    const GpuVertex *g = now->flat + s->kept, *p = past->flat + was->kept;
    bool moved = false, scrolled = false;
    if (s->count != was->count)
        return false;
    for (unsigned i = 0; i < s->count; i++) {
        float u = g[i].at[0] - p[i].at[0], v = g[i].at[1] - p[i].at[1];
        if (g[i].source || p[i].source || fabsf(g[i].x - p[i].x) > FAR || fabsf(g[i].y - p[i].y) > FAR || g[i].at[2] != p[i].at[2])
            return false;
        if (u || v) {
            if (fabsf(u) > SCROLL || fabsf(v) > SCROLL || u != g[0].at[0] - p[0].at[0] || v != g[0].at[1] - p[0].at[1] || g[i].within[0] > -1e8f)
                return false;
            scrolled = true;
        } else if (scrolled) {
            return false;
        }
        moved |= u || v || g[i].x != p[i].x || g[i].y != p[i].y || memcmp(g[i].color, p[i].color, 4);
    }
    for (unsigned i = 0; i < s->count; i++) {
        s->moved = SDL_max(s->moved, SDL_max(fabsf(g[i].x - p[i].x), fabsf(g[i].y - p[i].y)));
        for (int k = 0; k < 4; k++)
            s->changed = SDL_max(s->changed, abs(g[i].color[k] - p[i].color[k]));
    }
    if (s->moved > 8 && s->moved > 4 * was->moved)
        return false;
    const bool flash = s->changed > 24 && s->changed > 4 * was->changed;
    for (unsigned i = 0; moved && i < s->count; i++) {
        GpuFrom *f = &from[s->first + i];
        f->place[0] = p[i].x, f->place[1] = p[i].y, f->place[2] = p[i].z, f->place[3] = 1;
        f->distance = 0, f->fog = p[i].at[3], f->at[0] = p[i].at[0], f->at[1] = p[i].at[1];
        memcpy(f->color, flash ? g[i].color : p[i].color, 4);
    }
    return moved;
}

bool motion_finish(const GpuVertex *corners, unsigned count, GpuFrom *from)
{
    bool moved = false;
    static int without;
    if (!motion_on) {                   /* the same picture once more, or not a picture of the game */
        if (++without == 3)
            clear(past);
        steady = false;
        return false;
    }
    without = 0;
    motion_on = false;
    if (!past->object_count)
        clear(past);
    unsigned flat = 0;
    for (unsigned i = 0; i < now->shape_count; i++) {
        Shape *s = &now->shapes[i];
        now->flat = grow(now->flat, flat + s->count, &now->flat_room, sizeof(GpuVertex));
        if (s->count)
            memcpy(&now->flat[flat], &corners[s->first], s->count * sizeof(GpuVertex));
        s->kept = flat, flat += s->count;
    }
    sort(now);
    compare();
    if (steady) {
        before = grow(before, now->corner_count, &before_room, sizeof(int));
        for (int i = 0; i < now->object_count; i++) {
            const Object *o = &now->objects[i];
            for (int k = 0; k < o->corners; k++)
                before[now->corner_order[o->first_corner + k]] =
                    o->before && !o->jumped ? past->corner_order[past->objects[o->before].first_corner + k] : -1;
        }
    }
    for (unsigned i = 0; i < count; i++) {
        from[i].distance = -1;          /* stays where it is */
        if (!corners[i].source || !steady)
            continue;
        /* In a strip two of the three were in the triangle before. */
        unsigned k = i, first = i > 5 ? i - 5 : 0;
        while (k > first && !same_corner(&corners[k - 1], &corners[i]))
            k--;
        if (k > first)
            from[i] = from[k - 1];
        else
            moved |= world_from(&corners[i], &from[i]);
    }
    for (int i = 1; i < now->object_count; i++) {
        const Object *o = &now->objects[i], *was = &past->objects[o->before];
        for (int k = 0; o->before && k < o->shapes && k < was->shapes; k++)
            moved |= shape_from(&now->shapes[now->shape_order[o->first_shape + k]], &past->shapes[past->shape_order[was->first_shape + k]], from);
    }
    Step *next = past;
    past = now, now = next;
    return moved;
}

bool motion_steady(void) { return steady; }

void motion_forget(void)
{
    clear(&steps[0]), clear(&steps[1]);
    motion_on = steady = false;
}
