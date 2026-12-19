#include "common.h"
#include "hahig/hhobject.h"
#include "prog.h"

/* Minigame mode (PROG/MINIGAME.BIN): the chase after Jet Alone. Shinji plays it; for the other
 * characters the outcome depends on how well Shinji is. */

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001509E0(const char *name);                     /* open an archive */
extern void func_00150A50(int har);
extern int func_00152BC8(int id);                               /* a character's value */
extern int func_00159D20(void);                                 /* player character */
extern int func_0017AE78(void);                                 /* day */
extern int func_00182938(int day);

/* The mode's arguments, in gmmain.c. */
typedef struct GmModeWork {
    int prev;
    int v4;
    int stage;                      /* +0x08 */
    char unkC;
    char on;                        /* +0x0D */
    char unkE[0x36];
} GmModeWork;

extern GmModeWork *func_0015C5C0(void);

enum { JA_STOPPED = 6, JA_ESCAPED = 18 };

int func_mini_01F000A0(void);
int func_mini_01F000D0(void);
extern int func_mini_01F00118(void);                            /* the chase */
extern void func_mini_01F005E8(int result);

int func_mini_01F00000(void)
{
    int har = func_001509E0("game/option.har");
    int next = func_mini_01F000A0();

    func_00150A50(har);
    return next;
}

/* Back to the day's free roaming. */
void func_mini_01F00048(void)
{
    GmModeWork *m = func_0015C5C0();

    func_001BD148(&m->v4, 0, 0x40);
    m->stage = func_00182938(func_0017AE78() + 1);
    m->on = 1;
}

int func_mini_01F000A0(void)
{
    if (func_00159D20() == 1)
        return func_mini_01F00118();
    return func_mini_01F000D0();
}

/* Someone else's game: only the result. */
int func_mini_01F000D0(void)
{
    int result = JA_ESCAPED;

    if (func_00152BC8(1) >= 50)
        result = JA_STOPPED;
    func_00169BC8(4);
    func_mini_01F005E8(result);
    return 2;
}
