#ifndef EVA2_DESKTOP_CARD_H
#define EVA2_DESKTOP_CARD_H

/* The folder of all saves. Creates it if needed, and sorts older saves by scenario. Returns what
 * went wrong, or NULL. */
const char *card_open(const char *path);

#endif
