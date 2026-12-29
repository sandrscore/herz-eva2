#ifndef EVA2_DESKTOP_CARD_H
#define EVA2_DESKTOP_CARD_H
#include <stdbool.h>
#include "keep.h"

/* The folder of all saves. Creates it if needed, and sorts older saves by scenario. Returns what
 * went wrong, or NULL. */
const char *card_open(const char *path);
bool card_busy(void);                           /* the game is saving */
void card_keep(Keep *k);

#endif
