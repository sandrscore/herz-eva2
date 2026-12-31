/* Game side: what the achievements want to know of the game (desktop_notice.h). It only looks, apart from remembering in the save
 * which papers the player has forged, in switches the game never uses. */
#include "desktop_notice.h"
#include "cheats.h"

/* Angels up to LAST_FOUGHT are fought. The story tells of the others in scenes, some of them in the first minutes of a scenario. */
enum { MISATO = 4, GENDO = 5, KAWORU = 15, PEN_PEN = 16, LAST_FOUGHT = 13, FINAL_BATTLE = 15, DEAD = 4, FREE_ROAM = 2,
       FIRST_PLAN = 56, LAST_PLAN = 60, FORGED = 0x1FFA,        /* the last of these is CHEATED in cheats.c */
       KISSED = 91, RUN_AWAY = 598, GAME_OVER = 13 };

extern int D_00317BE8;                                          /* mode */
extern int func_00159D20(void);                                 /* the player */
extern void func_00164C18(int flag, int on);
extern int func_00164CA0(int flag);
extern int func_0017F700(void);                                 /* the scenarios that can be chosen, a bit for each */
extern int func_001655D8(int number);                           /* this scene has been */
extern int func_00166B80(int cid);                              /* state */
extern int func_00166BC8(int cid);
extern int func_00166868(int cid, int item);                    /* has it */
extern int func_001680F8(int cid);                              /* is a pilot */
extern int func_00152BC8(int cid);                              /* A.T. */
extern int func_0015C928(void);                                 /* scenario */
extern int func_00158B68(int cid, int *ids, int kind, int n);   /* whom somebody likes least or most */
extern int func_battle_01F44B80(void), func_battle_01F44BA8(void);      /* battles in which the Evas' health does not count */

extern int func_battle_01F449A0(void);                          /* the Angel */

typedef struct { unsigned char x0[2], flag[2]; short units; short x6; int unit[3], pilot[3]; char pad[0x90]; int damage[3]; } Work;     /* the start of BtWork */

static int dead;                                                /* before the scene */
static int in_scene;
static const Work *battle;

void notice_deed(int who, int deed)
{
    if (who == func_00159D20())
        desktop_notice(NOTICE_DEED, deed);
}

static int count_dead(void)
{
    int i, n = 0;

    for (i = 1; i <= CHEAT_PEOPLE; i++)
        n += func_00166B80(i) == DEAD;
    return n;
}

/* Two deaths belong to the story: Kaworu's, and the one of whoever is shot on the way to the last battle. */
static int nobody_lost(void)
{
    static const char staff[] = {MISATO, 7, 8, 9, 10};
    int i, j, shot = 0;

    for (i = 1; i <= CHEAT_PEOPLE; i++) {
        if (func_00166B80(i) != DEAD || i == KAWORU)
            continue;
        for (j = 0; j < 5 && staff[j] != i; j++) {}
        if (j == 5 || func_00166BC8(i) != 1 || shot++)
            return 0;
    }
    return 1;
}

void notice_enemy(int uid)
{
    const int scenario = func_0015C928();

    desktop_notice(NOTICE_ENEMY, uid);
    /* Scenarios 5 to 7 begin shortly before the end. */
    if (uid == FINAL_BATTLE && !(scenario >= 5 && scenario <= 7) && nobody_lost())
        desktop_notice(NOTICE_DEED, DEED_EVERYONE);
}

void notice_victory(int uid, void *work)
{
    const Work *w = work;
    const int player = func_00159D20();
    int i;

    /* Unit-01 ate the Angel (bteva2.c). The scene and the words after it are over by now, and the report begins. This card comes before the others. */
    if (w->flag[0] & 0x40)
        desktop_notice(NOTICE_DEED, DEED_FEAST);
    for (i = 0; i < w->units && i < 3; i++) {
        if (w->pilot[i] != player || !func_001680F8(player))
            continue;
        if (uid <= LAST_FOUGHT)
            desktop_notice(NOTICE_DEED, DEED_PILOT);
        if (func_00152BC8(player) < 20)
            desktop_notice(NOTICE_DEED, DEED_LOW_AT);
        if (!w->damage[i] && !func_battle_01F44B80() && !func_battle_01F44BA8())
            desktop_notice(NOTICE_DEED, DEED_UNHURT);
    }
    notice_enemy(uid);
}

/* Types 0, 1 and 6 to 8 are scenes of the story. The others are small ones within free roam or a battle. */
void notice_scene_begins(int type)
{
    dead = count_dead();
    in_scene = type <= 1 || (type >= 6 && type <= 8);
}
void notice_scenes_end(void) { in_scene = 0; }
int notice_in_scene(void) { return in_scene; }

void notice_battle(void *work) { battle = work; }
int notice_opponent(void) { return battle ? func_battle_01F449A0() : 0; }
int notice_eva(void)
{
    int i;

    for (i = 0; battle && i < battle->units && i < 3; i++)
        if (battle->pilot[i] == func_00159D20() && func_001680F8(battle->pilot[i]))
            return battle->unit[i];
    return 0;
}

void notice_scene_over(int type, int number, int result, int days)
{
    int ids[20];

    if (type != 0 || result == GAME_OVER)
        return;
    desktop_notice(NOTICE_SCENE, number);
    /* An assassin comes. In the first ones, only a rescue takes a day. In the others somebody else is always the target. */
    if (number >= 24 && number <= 28 && days)
        desktop_notice(NOTICE_DEED, DEED_RESCUED);
    if (((number >= 63 && number <= 66) || (number >= 82 && number <= 85)) && count_dead() == dead) {
        const int n = func_00158B68(GENDO, ids, 3, 3), who = n < 1 ? 0 : ids[0] != PEN_PEN ? ids[0] : n > 1 ? ids[1] : 0;

        if (who && who != func_00159D20())
            desktop_notice(NOTICE_DEED, DEED_RESCUED);
    }
}

void notice_action(int number, int act)
{
    if (number == RUN_AWAY)
        notice_deed(act, DEED_RAN_AWAY);
}

void notice_forged(int who, int item)
{
    if (who == func_00159D20() && item >= FIRST_PLAN && item <= LAST_PLAN)
        func_00164C18(FORGED + item - FIRST_PLAN, 1);
}

void notice_trip(int item)
{
    if (item < FIRST_PLAN || item > LAST_PLAN || !func_00164CA0(FORGED + item - FIRST_PLAN))
        return;
    func_00164C18(FORGED + item - FIRST_PLAN, 0);
    desktop_notice(NOTICE_DEED, DEED_FORGED_TRIP);
}

void notice_ending(int kind, int finished)
{
    desktop_notice(NOTICE_ENDING, kind);
    if (finished)
        desktop_notice(NOTICE_SCENARIO, func_0015C928());
}

/* Once a second: whether there are more scenarios, and in free roam what the player has. This also counts for games from before there were achievements. */
void notice_frame(void)
{
    static int frames;
    const int player = func_00159D20();
    int i, known = 0;

    if (++frames < 60)
        return;
    frames = 0;
    if (func_0017F700() >> 2)
        desktop_notice(NOTICE_KNOWN, KNOWN_SCENARIOS);
    if (func_0017F700() >> SHIBAMURATIC & 1)
        desktop_notice(NOTICE_KNOWN, KNOWN_HARDEST);
    if (D_00317BE8 != FREE_ROAM || !cheat_roams())
        return;
    for (i = 1; i <= CHEAT_SECRETS; i++)
        known += cheat_get(CHEAT_SECRET, player, i) == 3;
    desktop_notice(NOTICE_SECRETS, known);
    for (i = 1; i <= CHEAT_ITEMS; i++)
        if (func_00166868(player, i))
            desktop_notice(NOTICE_ITEM, i);
    if (func_001655D8(KNOWN_KAJI))
        desktop_notice(NOTICE_KNOWN, KNOWN_KAJI);
    if (func_001655D8(KNOWN_KAWORU))
        desktop_notice(NOTICE_KNOWN, KNOWN_KAWORU);
    if (cheat_get(CHEAT_MONEY, player, 0) >= 999999)
        desktop_notice(NOTICE_DEED, DEED_RICH);
}
