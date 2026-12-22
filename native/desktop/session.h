#ifndef EVA2_DESKTOP_SESSION_H
#define EVA2_DESKTOP_SESSION_H
#include "platform.h"
#include "state.h"

enum { CARD_SLOTS = 11 };
typedef enum { TRANSITION, PICK_SLOT, VIEW_STATE } Screen;
typedef enum { ABSENT, INVALID, AVAILABLE } SlotStatus;
typedef struct {
    SlotStatus status;
    SaveInfo info;
} DesktopSlot;

typedef struct {
    Screen screen;
    DesktopSlot slots[CARD_SLOTS];
    int slot;
    int error;
    int frame;
    int day, time, money;
    int clock_available, running;
} DesktopSession;

/* One simulation on the calling thread. The host pumps SDL events before
 * each tick and returns zero to stop. Draw is optional for headless tests. */
void desktop_run(const char *card, int (*pump)(const DesktopSession *),
                 void (*draw)(const DesktopSession *));
CROSS int func_0015C590(void); /* current mode */
CROSS int func_0015C5A0(void); /* previous mode */
#endif
