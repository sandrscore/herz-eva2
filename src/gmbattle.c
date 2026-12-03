#include "common.h"
#include "game_assert.h"

#define NULL 0
#define Arraysize(a) (sizeof(a) / sizeof((a)[0]))
/* An assert whose condition is the constant 0 (reported as "0"). */
#define ASSERT_NOTREACHED() func_001051D0(__FILE__, __LINE__, "0")

/* gmbattle.c: battle-side unit data (stamina and stats per unit id), the five EVA work
 * slots, the synchro percentage and the battle event callbacks. */

typedef struct UnitData {
    int stamina;                /* +0x00 */
    float hayflick;             /* +0x04 */
    float synchro;              /* +0x08 */
    int atf;                    /* +0x0C */
    int arf_range;              /* +0x10 */
    int speed;                  /* +0x14 */
    int rotate;                 /* +0x18 */
    short str;                  /* +0x1C */
    short dmg;                  /* +0x1E */
} UnitData;

typedef struct EvaSlots {
    int head;
    signed char slot[16];
} EvaSlots;

typedef struct EvaWork {
    int state;                  /* +0x00 0 none, 1 active, 2 down */
    int stamina;                /* +0x04 */
    EvaSlots slots;             /* +0x08 */
} EvaWork;

enum { eEVAWORK0, eEVAWORK1, eEVAWORK2, eEVAWORK3, eEVAWORK4 };

typedef struct GmBattleEvent {
    int (*fn0)(int);
    void (*fn1)(void);
    int (*fn2)(void);
} GmBattleEvent;

extern void func_001433A8(const char *fmt, ...);                /* debug print */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern const char *func_001697A8(int cid);
extern int func_00167FA0(void);
extern int func_001680F8(int cid);
extern int func_00164CA0(int id);
extern void func_00164C18(int id, int on);

extern UnitData D_0038473C[31];         /* saved unit data (ids 1..31) */
extern UnitData D_001DC370[];           /* fixed unit data (ids 32..42 are read from here) */
extern EvaWork D_00384B1C[5];
extern int D_001DC960[5];               /* unit id of each EVA work slot */
extern short D_0038C084;                /* synchro percentage */
extern const char *D_001DC8AC[];        /* unit names */
extern GmBattleEvent D_0031BB38;

int func_0015CD38(int cid);
UnitData *func_0015CDC8(int uid);
EvaWork *func_0015CE38(int uid);
int func_0015CF00(int uid);
int func_0015CFC8(int uid);
int func_0015CFF0(int uid);
int func_0015D0F0(int uid, int per);
int func_0015D150(int uid);
int func_0015D170(int uid);
void func_0015D190(int uid, int stamina);
void func_0015D218(int uid);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002084B8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002084C8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002084D8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002084F0);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208508);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208518);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208528);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208538);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208548);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208550);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208560);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208570);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208580);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208588);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208598);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002085A8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002085B8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002085C8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002085D8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002085E8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002085F8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208608);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208618);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208628);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208638);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208640);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208648);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208650);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208658);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208668);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208678);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208688);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208698);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002086A8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002086B8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002086C8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002086D8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002086E8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002086F0);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_002086F8);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208700);

INCLUDE_RODATA("asm/nonmatchings/gmbattle", D_00208708);

/* Pilot (character id) of an EVA unit. */
int func_0015CCC0(int uid)
{
    switch (uid) {
    case 1:
        return 3;
    default:
#line 121 "gmbattle.c"
        ASSERT_NOTREACHED();
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 13;
    case 5:
        return 15;
    }
}

/* EVA unit of a pilot (gmBattleEvaOfPilot). */
int func_0015CD38(int cid)
{
    switch (cid) {
    default:
        func_001433A8("gmBattleEvaOfPilot(cid:%s)\n", func_001697A8(cid));
#line 140 "gmbattle.c"
        ASSERT_NOTREACHED();
    case 3:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 13:
        return 4;
    case 15:
        return 5;
    }
}

UnitData *func_0015CDC8(int uid)
{
#line 163 "gmbattle.c"
    if (!(uid >= 1 && uid < 1 + 42)) func_001051D0(__FILE__, __LINE__, "uid>=uid_零号機 && uid<uid_零号機+Arraysize(unitdata)");
    if (uid >= 31)
        return &D_001DC370[uid - 1];
    return &D_0038473C[uid - 1];
}

EvaWork *func_0015CE38(int uid)
{
    return &D_00384B1C[func_0015CF00(uid)];
}

void func_0015CE70(int uid, int damage)
{
    EvaWork *w = func_0015CE38(uid);

    if (damage < w->stamina)
        w->stamina -= damage;
    else
        w->stamina = 0;
}

int func_0015CEB0(int idx)
{
#line 225 "gmbattle.c"
    ASSERT(idx>=eEVAWORK0 && idx<=eEVAWORK4);
    return D_001DC960[idx];
}

int func_0015CF00(int uid)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (uid == D_001DC960[i])
            return i;
    }
#line 234 "gmbattle.c"
    ASSERT_NOTREACHED();
}

void func_0015CF70(void) {
}

void func_0015CF78(int uid)
{
    func_0015CE38(uid)->state = 2;
}

void func_0015CFA0(int uid)
{
    func_0015CE38(uid)->state = 1;
}

int func_0015CFC8(int uid)
{
    return func_0015CE38(uid)->state == 2;
}

int func_0015CFF0(int uid)
{
    return func_0015CE38(uid)->state == 1;
}

void func_0015D018(void) {
}

void func_0015D020(EvaSlots *s)
{
    int none = -1;
    int i;

    for (i = 15; i >= 0; i--)
        *(&s->slot[0] + i) = none;
    s->head = -1;
}

int func_0015D058(int uid)
{
    UnitData *ud = func_0015CDC8(uid);
    EvaWork *w = func_0015CE38(uid);

#line 401 "gmbattle.c"
    ASSERT(ud->stamina!=0);
    return func_0015D0F0(uid, w->stamina * 100 / ud->stamina);
}

/* Damage level from the remaining stamina percentage: 0 fine .. 3 critical, 4 down. */
int func_0015D0F0(int uid, int per)
{
    if (func_0015CFC8(uid))
        return 4;
    if (per >= 90)
        return 0;
    if (per >= 65)
        return 1;
    if (per >= 51)
        return 2;
    return 3;
}

int func_0015D150(int uid)
{
    return func_0015CDC8(uid)->stamina;
}

int func_0015D170(int uid)
{
    return func_0015CE38(uid)->stamina;
}

void func_0015D190(int uid, int stamina)
{
    int max = func_0015D150(uid);

    if (stamina < 0)
        stamina = 0;
    if (max < stamina)
        stamina = max;
    func_0015CE38(uid)->stamina = stamina;
}

void func_0015D1E0(int uid, int n)
{
    func_0015D190(uid, func_0015D170(uid) + n);
}

/* Bring a unit back into the battle; 35..37 restore an EVA from its renewed unit's data. */
void func_0015D218(int uid)
{
    EvaWork *w;
    int eva;

    switch (uid) {
    default:
#line 499 "gmbattle.c"
        ASSERT_NOTREACHED();
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        w = func_0015CE38(uid);
        if (w->state == 0)
            w->state = 1;
        return;
    case 36:
        eva = 2;
        break;
    case 35:
        eva = 1;
        break;
    case 37:
        eva = 3;
        break;
    }
    {
        UnitData *ud = func_0015CDC8(eva);

        *ud = *func_0015CDC8(uid);
        w = func_0015CE38(eva);
        w->stamina = ud->stamina;
        if (w->state == 0)
            w->state = 1;
    }
}

void func_0015D338(int uid)
{
    if (uid >= 6)
        goto bad;
    if (uid <= 0) {
    bad:
#line 544 "gmbattle.c"
        ASSERT_NOTREACHED();
    }
    func_0015CE38(uid)->state = 0;
}

int func_0015D390(int cid)
{
    int r;

    if ((r = func_00167FA0()) && (r = func_001680F8(cid)) && (r = func_0015CFF0(func_0015CD38(cid)))) {
        if (cid == 1 && func_00164CA0(0xA07))
            return 0;
        return 1;
    }
    return r;
}

#ifdef NON_MATCHING /* the loop test uses v0 instead of v1, so reorg fills the branch delay slot differently (bnel) */
void func_0015D400(void)
{
    UnitData *ud = D_0038473C;
    int i = 0;

    do {
        func_001433A8("--------unitdata[%d]\n", i++);
        func_001433A8("stamina  :%d\n", ud->stamina);
        func_001433A8("hayflick :%g\n", ud->hayflick);
        func_001433A8("synchro  :%g\n", ud->synchro);
        func_001433A8("atf      :%d\n", ud->atf);
        func_001433A8("arf_range:%d\n", ud->arf_range);
        func_001433A8("speed    :%d\n", ud->speed);
        func_001433A8("rotate   :%d\n", ud->rotate);
        func_001433A8("str      :%d\n", ud->str);
        func_001433A8("dmg      :%d\n", ud->dmg);
        ud++;
    } while (i < 5);
}
#else
INCLUDE_ASM("asm/nonmatchings/gmbattle", func_0015D400);
#endif

/* Synchro level 1..4 from the percentage. */
int func_0015D530(void)
{
    if (D_0038C084 < 15)
        return 1;
    if (D_0038C084 < 35)
        return 2;
    if (D_0038C084 < 60)
        return 3;
    return 4;
}

void func_0015D568(int per)
{
#line 636 "gmbattle.c"
    ASSERT(per>=0);
    ASSERT(per<=100);
    D_0038C084 = per;
}

void func_0015D5D0(void)
{
    func_00164C18(0xA0C, 1);
    func_00164C18(0xA27, 0);
}

void func_0015D5F8(void)
{
    func_00164C18(0xA25, 1);
    if (func_0015CFF0(2))
        func_0015D218(36);
    if (func_0015CFF0(1))
        func_0015D218(35);
    if (func_0015CFF0(3))
        func_0015D218(37);
}

void func_0015D668(void)
{
    func_00164C18(0xA05, 1);
}

void func_0015D688(void)
{
    func_00164C18(0xA02, 1);
}

void func_0015D6A8(void)
{
    func_00164C18(0xA24, 1);
}

void func_0015D6C8(void)
{
    func_00164C18(0xA20, 1);
}

void func_0015D6E8(void)
{
    func_00164C18(0xA1F, 1);
}

void func_0015D708(void)
{
    func_00164C18(0xA21, 1);
}

void func_0015D728(void)
{
    func_00164C18(0xA03, 1);
}

void func_0015D748(void)
{
    func_00164C18(0xA04, 1);
}

void func_0015D768(int on)
{
    func_00164C18(0xA07, on);
}

/* Set the stamina to (100 - damage)% of the unit's maximum. */
void func_0015D788(int uid, int damage)
{
    int per = 100 - damage;

    if (per < 0)
        per = 0;
    if (per > 100)
        per = 100;
    func_0015D190(uid, func_0015D150(uid) * per / 100);
}

const char *func_0015D7F8(int uid)
{
    if (!(uid >= 1 && uid < 1 + 42))
        return "？？？";
    return D_001DC8AC[uid];
}

void func_0015D830(void)
{
    func_001BD148(&D_0031BB38, 0, sizeof(D_0031BB38));
}

void func_0015D858(void)
{
    func_001BD148(&D_0031BB38, 0, sizeof(D_0031BB38));
}

#ifdef NON_MATCHING /* the copy's last sw moves into the jr delay slot; the original assembler kept it out */
void func_0015D880(GmBattleEvent *ev)
{
    D_0031BB38 = *ev;
}
#else
INCLUDE_ASM("asm/nonmatchings/gmbattle", func_0015D880);
#endif

void func_0015D8A8(void)
{
    func_001BD148(&D_0031BB38, 0, sizeof(D_0031BB38));
}

int func_0015D8D0(int v)
{
    if (D_0031BB38.fn0 == NULL)
        return v;
    return D_0031BB38.fn0(v);
}

void func_0015D900(void)
{
    if (D_0031BB38.fn1 != NULL)
        D_0031BB38.fn1();
}

int func_0015D928(void)
{
    int r = 1;

    if (D_0031BB38.fn2 != NULL)
        r = D_0031BB38.fn2();
    return r;
}
