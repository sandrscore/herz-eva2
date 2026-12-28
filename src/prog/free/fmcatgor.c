#include "common.h"
#include "desktop_place.h"
#include "im.h"
#include "npc.h"
#include "shell.h"
#include "fmmap.h"
#include "desktop_pointer.h"

#ifdef EVA2_DESKTOP
static int menu_lit;                /* what is chosen is highlighted */
#else
#define menu_lit 1
#endif

/* Leaving an area: the player picks the next place on a map of the city (map 0x1F) or of
 * NERV (map 0x20), where others stand about for a while first. */
#define CATEGORY_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fmcatgor.c", line, #e))
#define Arraysize(a) ((int)(sizeof(a) / sizeof((a)[0])))

#define MAXFACE 5
#define XSLIDE (-0x98)              /* where the first name starts from */

typedef struct MapMenu {
    int spr[16];                    /* the places' names */
    int x[16];                      /* +0x40 */
    int y[16];                      /* +0x80 */
    int place[16];                  /* +0xC0 in the table */
    int map[16];                    /* +0x100 */
    int x140[16];
    int face[MAXFACE];              /* +0x180 who is there */
    int faces;                      /* +0x194 */
    int facealpha;                  /* +0x198 */
    int n;                          /* +0x19C */
    int sel;                        /* +0x1A0 */
    int sheet;                      /* +0x1A4 */
    int titles;                     /* +0x1A8 */
    int bg;                         /* +0x1AC */
    int keepout;                    /* +0x1B0 */
    int pic;                        /* +0x1B4 of the place, or -1 */
    int picalpha;                   /* +0x1B8 */
    int cid;                        /* +0x1BC */
    int frame;                      /* +0x1C0 */
} MapMenu;

/* A place on the map. */
struct Site {
    signed char map;                /* where one arrives */
    signed char faces;              /* whose faces: an entry of area_maps */
    signed char part;               /* the name's picture */
    signed char x3;
};

extern char D_free_01FD5548[];
extern MapMenu *D_free_01FD5588;
#define data D_free_01FD5588

/* The others: where they go from the city and from NERV when they want to be on a map. */
static struct {
    unsigned char city, nerv;
} nextmap[0x34] = {
    { 0x00, 0x00 }, { 0x02, 0x1F }, { 0x02, 0x1F }, { 0x02, 0x1F },    /* 0x00 */
    { 0x02, 0x1F }, { 0x02, 0x1F }, { 0x02, 0x1F }, { 0x02, 0x1F },    /* 0x04 */
    { 0x20, 0x08 }, { 0x20, 0x09 }, { 0x20, 0x0A }, { 0x20, 0x0B },    /* 0x08 */
    { 0x20, 0x0C }, { 0x20, 0x0D }, { 0x20, 0x0E }, { 0x20, 0x0F },    /* 0x0C */
    { 0x20, 0x10 }, { 0x20, 0x11 }, { 0x20, 0x12 }, { 0x13, 0x1F },    /* 0x10 */
    { 0x13, 0x1F }, { 0x15, 0x1F }, { 0x15, 0x1F }, { 0x17, 0x1F },    /* 0x14 */
    { 0x18, 0x1F }, { 0x00, 0x00 }, { 0x20, 0x1A }, { 0x00, 0x00 },    /* 0x18 */
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x1F },    /* 0x1C */
    { 0x20, 0x00 }, { 0x21, 0x1F }, { 0x20, 0x22 }, { 0x00, 0x00 },    /* 0x20 */
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },    /* 0x24 */
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },    /* 0x28 */
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },    /* 0x2C */
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },    /* 0x30 */
};

static struct NpcGateway {
    int map;
    int (*next)(int cid, int map);
    int minutes;                    /* how long they stand about */
} gateway_npc_interface_list[] = {
    { 0x1F, func_free_01F446F8, 1 },
    { 0x20, func_free_01F446A0, 1 },
};

static struct {
    int map;
    int (*run)(int cid);
} gateway_interface_list[] = {
    { 0x1F, func_free_01F45918 },
    { 0x20, func_free_01F45C00 },
};

static TimeForward alone = { 1 };

static signed char maps1[] = { 0x15, 0x16 };
static signed char maps2[] = { 2, 1, 3, 4, 5, 6, 7 };
static signed char maps3[] = { 0x13, 0x14 };
static signed char maps4[] = { 0x17 };
static signed char maps5[] = { 9 };
static signed char maps6[] = { 8 };
static signed char maps7[] = { 0x0A };
static signed char maps8[] = { 0x1A };
static signed char maps9[] = { 0x0C };
static signed char maps10[] = { 0x0B };
static signed char maps11[] = { 0x0E };
static signed char maps12[] = { 0x0F };
static signed char maps13[] = { 0x11 };
static signed char maps14[] = { 0x12 };
static signed char maps15[] = { 0x20, 8, 9, 0x0A, 0x0B, 0x0C, 0x0E, 0x11, 0x12, 0x1A, 0x22 };
static signed char maps16[] = { 0x1F, 1, 2, 3, 4, 5, 6, 7, 0x13, 0x14, 0x15, 0x16, 0x17, 0x21 };

/* The maps that belong to a place. */
static struct AreaMaps {
    int n;
    signed char *maps;
} area_maps[] = {
    { 0, NULL },
    { 2, maps1 },
    { 7, maps2 },
    { 2, maps3 },
    { 1, maps4 },
    { 1, maps5 },
    { 1, maps6 },
    { 1, maps7 },
    { 1, maps8 },
    { 1, maps9 },
    { 1, maps10 },
    { 1, maps11 },
    { 1, maps12 },
    { 1, maps13 },
    { 1, maps14 },
    { 11, maps15 },
    { 14, maps16 },
};

/* The city. */
static Site city[] = {
    { 0x20, 0, 2 },
    { 0x02, 2, 4 },
    { 0x17, 4, 3 },
    { 0x15, 1, 1 },
    { 0x13, 3, 5 },
    { 0x21, 0, 6 },
};

/* NERV. */
static Site nerv[] = {
    { 0x1F, 0, 11 },
    { 0x09, 5, 1 },
    { 0x1A, 8, 13 },
    { 0x08, 6, 2 },
    { 0x0A, 7, 3 },
    { 0x0C, 9, 5 },
    { 0x0B, 10, 4 },
    { 0x0E, 11, 7 },
    { 0x11, 13, 9 },
    { 0x12, 0, 10 },
    { 0x22, 0, 12 },
};

/* The player leaves an area: pick the next map. */
int func_free_01F44470(int cid)
{
    int map = func_free_01F4D128(cid);
    int index, next;

    for (index = 0; index < 2; index++) {
        if (gateway_interface_list[index].map == map)
            break;
    }
    CATEGORY_ASSERT(103, index < Arraysize(gateway_interface_list));
    func_free_01F4AF28();
    func_001063F8(9);
    next = gateway_interface_list[index].run(cid);
    func_001063F8(0);
    func_free_01F4AF58();
    return next;
}

/* Another leaves an area. */
int fmCategoryAutomoveAuto(int cid, Im *im)
{
    struct NpcGateway *gate = func_free_01F44750(cid);
    GeomEnv *env;

    if (!gate)
        return -1;
    fmAutoMoveInit(cid);
    env = func_free_01F30240(cid, __FUNCTION__);
    env->since = func_0015ABD0();
    return gate->next(cid, *(int *)((char *)im + 0xC));
}

void fmCategoryAutomoveUpdate(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int map = func_free_01F4D128(cid);
    struct NpcGateway *gate;

    if (env->move.plan.map == 0)
        return fmAutoMoveDone(cid, 0);
    gate = func_free_01F44750(cid);
    if (gate) {
        if (func_0015ABD0() - env->since > gate->minutes)
            fmAutoMoveDone(cid, 0);
    }
}

int func_free_01F446A0(int cid, int map)
{
    if (!func_free_01F42CC0(map, cid))
        return -1;
    if (map < 0 || map >= Arraysize(nextmap))
        return -1;
    return nextmap[map].nerv;
}

int func_free_01F446F8(int cid, int map)
{
    if (!func_free_01F42CC0(map, cid))
        return -1;
    if (map < 0 || map >= Arraysize(nextmap))
        return -1;
    return nextmap[map].city;
}

struct NpcGateway *func_free_01F44750(int cid)
{
    int map = func_free_01F4D128(cid);
    int index;

    for (index = 0; index < 2; index++) {
        if (gateway_npc_interface_list[index].map == map)
            return &gateway_npc_interface_list[index];
    }
    CATEGORY_ASSERT(283, index < Arraysize(gateway_npc_interface_list));
    return NULL;
}

int func_free_01F447C8(void)
{
    return 0;
}

/* Going there takes time. */
void fmCategoryTimeForward(int cid, int minutes)
{
    int end;

    fcTimeForwardEx(_fcAIStateIMArgGet(cid, __FUNCTION__), minutes, &alone);
    GM_NO_SIBCALL(end);
}

/* Who is at a place. */
int func_free_01F44810(int area, int *list)
{
    struct AreaMaps *p;
    int who[20];
    int i, j, count;
    int n = 0;

    if (!area)
        return 0;
    p = &area_maps[area];
    for (i = 0; i < p->n; i++) {
        count = func_free_01F4D168(p->maps[i], who);
        for (j = 0; j < count; j++) {
            int cid = who[j];

            if (func_00167FF0(cid))
                list[n++] = cid;
        }
    }
    return n;
}

/* The menu comes in. */
void func_free_01F44908(int title0, int title1)
{
    int i;
    int step = 8;
    int frames;

    for (i = 0; i < data->n; i++) {
        func_0014B410(data->spr[i]);
        data->x[i] = XSLIDE - BESIDE_WIDTH - i * step * 4;
        func_0014B4A0(data->spr[i], data->x[i]);
    }
    frames = abs(step * ((i - 1) * 4) + 0xA0) / step + 1;
    if (data->pic != -1) {
        func_0014B410(data->pic);
        func_0014B4A0(data->pic, 0x200 + BESIDE_WIDTH);
    }
    func_00169BC8(4);
    if (data->bg != -1) {
        func_0014B410(data->bg);
        for (i = 1; i <= 0x24; i++) {
            func_0014B838(data->bg, func_0014FAA0(0, 0x80, i, 0x24));
            hhTaskTrans();
        }
    }
    func_free_01F74428();
    func_0016A3D8(data->titles, title0, title1, -1, 0x6E);
    for (i = 1; i <= 0x24; i++) {
        func_0016A928(1, i);
        func_free_01F74570(0x24 - i, 0x24);
        func_free_01F44BD8(i, frames, 8);
        hhTaskTrans();
    }
    for (; i <= frames; i++) {
        func_free_01F44BD8(i, frames, 8);
        hhTaskTrans();
    }
}

void func_free_01F44B40(const char *sheet, const char *titles)
{
    data->sheet = func_0014BF30(sheet);
    data->titles = func_0014BF30(titles);
}

void func_free_01F44B90(const char *name)
{
    PLACE(STRETCH);
    data->bg = func_0014B898(name, 0, 0, 0x40);
    PLACE(MIDDLE);
}

int func_free_01F44BC0(int i)
{
    return data->place[i];
}

/* The names and the picture slide in. */
void func_free_01F44BD8(int t, int n, int step)
{
    int i;

    for (i = 0; i < data->n; i++) {
        if (data->x[i] < 0x10) {
            data->x[i] = func_0014FAF8(XSLIDE - BESIDE_WIDTH - i * step * 4, 0x10, t, n);
            func_0014B4A0(data->spr[i], data->x[i]);
        }
    }
    if (data->pic != -1)
    {
        int x = func_0014FAF8(0x200 + BESIDE_WIDTH, 0xD0, t, n);

        func_0014B4A0(data->pic, x);
    }
}

/* Each frame: the selected name stands out, the picture and the faces fade in. */
void func_free_01F44D30(void)
{
    int i;
    int x = -0xC8;
    int y = -0xC8;

    for (i = 0; i < data->n; i++) {
        if (i == data->sel && menu_lit) {
            if (data->x[i] < 0x20)
                data->x[i] += 2;
            func_0014B4A0(data->spr[i], data->x[i]);
            x = data->x[i];
            y = data->y[i];
        } else {
            if (data->x[i] > 0x10)
                data->x[i] -= 2;
            func_0014B4A0(data->spr[i], data->x[i]);
        }
    }
    func_0014B5A0(data->frame, x - 6, y - 6);
#ifdef EVA2_DESKTOP
    if (!menu_lit)
        func_0014B458(data->frame);
#endif
    if (data->pic != -1) {
        if (data->picalpha < 0x80)
            data->picalpha += 8;
        func_0014B6C8(data->pic, data->picalpha);
        if (data->keepout != -1) {
            func_0014B838(data->keepout, data->picalpha);
            func_0014B6C8(data->keepout, data->picalpha);
        }
    }
    if (data->faces > 0) {
        if (data->facealpha < 0x80)
            data->facealpha += 8;
        for (i = 0; i < data->faces; i++) {
            func_0014B6C8(data->face[i], data->facealpha);
            func_0014B4A0(data->face[i], func_0014FAA0(0xC1, 0xD1 + i * 0x3A, data->facealpha, 0x80));
        }
    }
}

void func_free_01F44F70(void)
{
    int i;

    for (i = 0; i < data->faces; i++) {
        func_0014B988(data->face[i]);
        data->face[i] = -1;
    }
}

char *func_free_01F45000(int cid)
{
    func_001BE248(D_free_01FD5548, "face_%02d", cid);
    return D_free_01FD5548;
}

/* The faces of those at a place. */
void func_free_01F45040(int area)
{
    int who[20];
    int n = func_free_01F44810(area, who);
    int i;

    if (n > MAXFACE)
        n = MAXFACE;
    for (i = 0; i < n; i++) {
        data->face[i] = func_0014B898(func_free_01F45000(who[i]), 0xC1, 0x148, i + 0x34);
        func_0014B6C8(data->face[i], 0);
        func_0014B410(data->face[i]);
    }
    data->faces = n;
    data->facealpha = 0;
}

void func_free_01F45120(void)
{
    data->picalpha = 0;
    func_0014B6C8(data->pic, 0);
    func_0014B410(data->pic);
    if (!func_free_01F45F68(data->cid, data->map[data->sel]))
        func_0014B410(data->keepout);
}

/* Pick a place. */
int func_free_01F451A0(int sel, int (*show)(int i))
{
    func_free_01F31218();
    if (data->sel == -1)
        data->sel = 0;
    func_0014B410(data->frame);
    while (1) {
        MapMenu *d;
        hhTaskTrans();
        d = data;
#ifdef EVA2_DESKTOP
        {
            int i, over = d->sel, on = 0;

            for (i = 0; i < d->n; i++) {
                if (desktop_hot(HOT_ITEM, 0x20, d->x[i], d->y[i], func_0014B9D8(d->spr[i]), func_0014BA18(d->spr[i])))
                    over = i, on = 1;
            }
            on = desktop_lit(on);
            if (on && !menu_lit)
                func_0014B410(d->frame);
            menu_lit = on;
            i = d->sel;
            d->sel = over;
            if (over != i && !(D_00215804 & 0x2C))
                goto moved;
        }
#endif
        if (D_00215814 & 0x1000) {
            if (--d->sel < 0)
                d->sel = d->n - 1;
        } else if (D_00215814 & 0x4000) {
            if (++d->sel >= d->n)
                d->sel = 0;
        } else if (D_00215804 & 0x2C) {
            do {
            func_0010FBB0(0x3D);
            } while (0);
            fcAIStateNPCPauseStart();
            return data->map[data->sel];
        } else {
            continue;
        }
#ifdef EVA2_DESKTOP
moved:
#endif
        func_0010FBB0(0x3F);
        func_free_01F457E8();
        func_free_01F44F70();
        func_0014B458(data->keepout);
        if (show) {
            data->pic = show(data->sel);
            if (data->pic != -1)
                func_free_01F45120();
        } else {
            data->pic = -1;
        }
    }
}

void func_free_01F45318(int place, int map, int part, int y)
{
    data->map[data->n] = map;
    data->place[data->n] = place;
    data->y[data->n] = y;
    data->spr[data->n] = func_0014BB88(data->sheet, part, -0xC8, y, 0x30);
    func_0014B838(data->spr[data->n], map == -1 || func_free_01F45F68(data->cid, map) ? 0x80 : 0x40);
    data->n++;
}

/* The places one may enter come first. */
int func_free_01F453F8(int from, Site *places, int n, int dy, int y)
{
    Site *p;
    int i;
    int cid = data->cid;
    int count = 0;
    int sel = -1;

    for (i = 0, p = places; i < n; i++, p++) {
        int map = p->map;

        if (func_free_01F460F8(cid, map) && func_free_01F45F68(cid, map)) {
            func_free_01F45318(i, map, p->part, y + count * dy);
            if (func_free_01F46208(map, from))
                sel = count;
            count++;
        }
    }
    data->sel = sel;
    for (i = 0, p = places; i < n; i++, p++) {
        int map = p->map;

        if (func_free_01F460F8(cid, map) && !func_free_01F45F68(cid, map)) {
            func_free_01F45318(i, map, p->part, y + count * dy);
            count++;
        }
    }
    return sel;
}

void func_free_01F45570(int cid)
{
    unsigned char color[4] = { 0x20, 0xFF, 0x80, 0x80 };
    int i;

    data = func_0014A420(sizeof(MapMenu));
    CATEGORY_ASSERT(861, data!=NULL);
    data->bg = -1;
    data->keepout = -1;
    data->pic = -1;
    data->cid = cid;
    data->n = 0;
    data->picalpha = 0x80;
    data->keepout = func_0014B898("keepout", 0xD0, 0x58, 0x32);
#ifdef EVA2_DESKTOP
    menu_lit = desktop_menu_opens();
#endif
    data->frame = func_0014B898("frame", 0, 0, 0x31);
    func_0014BDF0(data->frame, color);
    for (i = 0; i < MAXFACE; i++)
        data->face[i] = -1;
    data->faces = 0;
    data->facealpha = 0;
}

void func_free_01F45690(int task)
{
    int i;

    func_00169C48(4, 0x30);
    func_00145530(task);
    func_free_01F40DA0(0x20);
    func_free_01F74488();
    func_free_01F74570(1, 1);
    func_0016A4C8();
    for (i = 0; i < data->n; i++)
        func_0014BCF8(data->spr[i]);
    func_0014B988(data->keepout);
    func_0014B988(data->frame);
    func_free_01F457E8();
    func_free_01F457A8();
    func_0014BF50(data->titles);
    func_0014BF50(data->sheet);
    func_free_01F44F70();
    func_0014A530(data);
    hhTaskTrans();
    func_00169BC8(4);
}

void func_free_01F457A8(void)
{
    if (data->bg != -1)
        func_0014B988(data->bg);
}

void func_free_01F457E8(void)
{
    if (data->pic != -1)
        func_0014B988(data->pic);
}

/* A place in the city: its picture and who is there. */
int func_free_01F45828(int i)
{
    char name[80];
    int no;
    int spr = -1;

    if (i != data->n - 1) {
        int place = func_free_01F44BC0(i);

        switch (city[place].map) {
        case 0x20:
            no = 0xB02;
            break;
        case 2:
            no = 0xB04;
            break;
        case 0x17:
            no = 0xB03;
            break;
        case 0x15:
            no = 0xB01;
            break;
        case 0x13:
            no = 0xB05;
            break;
        case 0x21:
            no = 0xB07;
            break;
        default:
            no = 0xB06;
            break;
        }
        func_001BE248(name, "wmap_%03x", no);
        spr = func_0014B898(name, 0xD0, 0x58, 0x33);
        func_free_01F45040(city[place].faces);
    }
    return spr;
}

/* The map of the city. The last entry is the option to save. */
int func_free_01F45918(int cid)
{
    int map = fmCharaPrevMap(cid);
    int archive = func_001509E0("game/worldmap.har");
    int sel, task;

again:
    func_free_01F45570(cid);
    func_free_01F44B40("wmap_et1", "wmap_et0");
    sel = func_free_01F453F8(map, city, 6, 0x28, 0x40);
    func_free_01F44B90("wmap_a99");
    func_free_01F45318(-1, -1, 8, 0x168);
    if (sel == -1)
        sel = 0;
    data->pic = func_free_01F45828(sel);
    func_free_01F40D00(func_free_01F58C98(0x1F));
    func_free_01F44908(1, 2);
    task = func_00145498((void (*)(void *))func_free_01F44D30, NULL);
select:
    map = func_free_01F451A0(sel, func_free_01F45828);
    if (map != -1) {
        if (!func_free_01F45F68(cid, map) || !func_free_01F45F30(map)) {
            func_free_01F45E58(cid, map);
            goto select;
        }
        if (!func_free_01F45E78(map))
            goto select;
        goto leave;
    }
    func_free_01F45690(task);
    map = 0;
    func_0017F610();
    goto again;
leave:
    func_free_01F45690(task);
    func_00150A50(archive);
    fmCategoryTimeForward(cid, 22);
    return map;
}/* A place in NERV. */
int func_free_01F45AE8(int i)
{
    char name[80];
    int no;
    int spr;
    int place = func_free_01F44BC0(i);

    switch (nerv[place].map) {
    case 0x1F:
        no = 0xB11;
        break;
    case 9:
        no = 0xB01;
        break;
    case 0x1A:
        if (!func_0015CFC8(2) && func_0015CFF0(2))
            no = 0xB08;
        else
            no = 0xB13;
        break;
    case 8:
        no = 0xB02;
        break;
    case 10:
        no = 0xB03;
        break;
    case 12:
        no = 0xB05;
        break;
    case 11:
        no = 0xB04;
        break;
    case 14:
    case 15:
        no = 0xB07;
        break;
    case 17:
        no = 0xB09;
        break;
    case 18:
        no = 0xB10;
        break;
    case 34:
    default:
        no = 0xB12;
        break;
    }
    func_001BE248(name, "nmap_%03x", no);
    spr = func_0014B898(name, 0xD0, 0x58, 0x33);
    func_free_01F45040(nerv[place].faces);
    return spr;
}

/* The map of NERV. */
int func_free_01F45C00(int cid)
{
    int map = fmCharaPrevMap(cid);
    int archive = func_001509E0("game/nervmap.har");
    int sel, task;

    func_free_01F45570(cid);
    func_free_01F44B40("nmap_et1", "nmap_et0");
    sel = func_free_01F453F8(map, nerv, 11, 0x22, 0x38);
    func_free_01F44B90("nmap_a99");
    if (sel == -1)
        sel = 0;
    data->pic = func_free_01F45AE8(sel);
    func_free_01F40D00(func_free_01F58C98(0x20));
    func_free_01F44908(1, 2);
    func_free_01F45DF8();
    task = func_00145498((void (*)(void *))func_free_01F44D30, NULL);
    while (1) {
        map = func_free_01F451A0(sel, func_free_01F45AE8);
        if (!func_free_01F45F68(cid, map) || !func_free_01F45F30(map)) {
            func_free_01F45E58(cid, map);
            continue;
        }
        if (func_free_01F45E78(map))
            break;
    }
    func_free_01F45690(task);
    func_00150A50(archive);
    fmCategoryTimeForward(cid, map == 0x1F ? 22 : 5);
    return map;
}

/* Tell about a result of the laboratory, once. */
void func_free_01F45D88(int flag, const char *text)
{
    if (func_00164CA0(flag)) {
        func_free_01F19A98(flag);
        func_00161CF8(0, text);
        func_00164C18(flag, 0);
    }
}

void func_free_01F45DF8(void)
{
    static const char *result0 = "赤木博士の研究成果により、\nダミープラグの開発に成功しました。";
    static const char *result1 = "赤木博士の研究成果により、\nエヴァ稼動時間の延長に\n成功しました。";
    static const char *result2 = "赤木博士の研究成果により、\nΑΤフィールド変形試験に\n成功しました。";
    static const char *result3 = "赤木博士の研究成果により、\nΑΤフィールド増幅試験に\n成功しました。";

    func_001063F8(0);
    func_free_01F45D88(0xA2A, result0);
    func_free_01F45D88(0xA2B, result1);
    func_free_01F45D88(0xA2D, result2);
    func_free_01F45D88(0xA2C, result3);
    func_001063F8(9);
}

void func_free_01F45E58(int cid, int map)
{
    func_00161CF8(0, "ここには、入れません");
}

/* Really go there? */
int func_free_01F45E78(int map)
{
    int no;

    func_00161830(0);
    func_00161CE0();
    switch (map) {
    case 0x21:
        func_00161B00("６時間、自宅ですごします。\nよろしいですか？");
        break;
    case 0x22:
        func_00161B00("６時間、自室ですごします。\nよろしいですか？");
        break;
    default:
        func_00161B00("%sに向かいます。", func_free_01F45FA0(map));
        break;
    }
    no = func_00162458(0, 1);
    func_00161928();
    return no == 0;
}

/* Who may stay at home for six hours: not the pilots and Misato. */
int func_free_01F45F10(int cid)
{
    switch (cid) {
    case CP_SHINJI:
    case CP_ASUKA:
    case CP_REI:
    case CP_MISATO:
        return 0;
    }
    return 1;
}

/* The places that can be entered from a map. */
int func_free_01F45F30(int map)
{
    switch (map) {
    case 2:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 17:
    case 18:
    case 19:
    case 21:
    case 23:
    case 26:
    case 31:
    case 32:
    case 33:
    case 34:
        return map;
    }
    return 0;
}

int func_free_01F45F68(int cid, int map)
{
    if (map <= 0)
        return 0;
    return func_free_01F42CC0(map, cid) == 1;
}

const char *func_free_01F45FA0(int map)
{
    switch (map) {
    case 21:
        return "第壱中学校";
    case 32:
        return "ネルフ施設";
    case 23:
        return "コンビニ";
    case 2:
        return "ミサトのマンション";
    case 19:
        return "レイのマンション";
    case 24:
        return "地上の廃墟";
    case 9:
        return "第１発令所";
    case 8:
        return "総司令公務室";
    case 11:
        return "食堂";
    case 12:
        return "リツコの研究室";
    case 13:
        return "加持の個室";
    case 10:
    case 27:
        return "ミサトの執務室";
    case 14:
    case 15:
        return "自販機コーナー";
    case 16:
        return "カヲルの宿舎";
    case 17:
        return "ネルフ大浴場";
    case 18:
        return "セントラルドグマ";
    case 26:
        return "第７ケイジ";
    case 31:
        return "第３新東京市";
    }
    return "どこか";
}

/* Is the place on the map at all? */
int func_free_01F460F8(int cid, int map)
{
    switch (map) {
    case 21:
        if (func_0015C830() < 4 && func_00164CA0(0xA0D))
            return 1;
        break;
    case 19:
        if (func_0015C830() < 4 && func_00164CA0(0xA0F))
            return 1;
        break;
    case 33:
        if (!func_free_01F45F10(cid))
            break;
    case 2:
    case 23:
        if (func_0015C830() < 4)
            return 1;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 17:
    case 26:
    case 31:
        return 1;
    case 34:
        if (func_0015C830() >= 4)
            return 1;
        break;
    case 18:
        if (func_001674F8(cid))
            return 1;
        break;
    case 32:
        if (func_00164CA0(0xA0E))
            return 1;
        break;
    case 14:
    case 15:
        if (func_free_01F45F68(cid, map))
            return 1;
        break;
    }
    return 0;
}

/* Do two maps belong to the same place? */
int func_free_01F46208(int place, int map)
{
    if (place == 14 && map == 15)
        return 1;
    if (place == 32 && map == 18)
        return 1;
    if (place == 10 && map == 27)
        return 1;
    return place == map;
}

const char *func_free_01F46260(int map)
{
    return func_free_01F45FA0(map);
}

/* Maps and masks of persons; not used. */
int D_free_01F86F00[][2] = {
    { 0x15, 0x0F00E },
    { 0x20, 0x08FFE },
    { 0x17, 0x067D6 },
    { 0x02, 0x1789E },
    { 0x13, 0x0F4AA },
    { 0x18, 0x00000 },
    { 0x09, 0x007F0 },
    { 0x08, 0x00060 },
    { 0x0A, 0x00010 },
    { 0x0B, 0x00FF6 },
    { 0x0C, 0x00FBE },
    { 0x0D, 0x00000 },
    { 0x0E, 0x089E2 },
    { 0x0F, 0x0261C },
    { 0x10, 0x00000 },
    { 0x11, 0x0AFFE },
    { 0x1A, 0x0A1FE },
};
