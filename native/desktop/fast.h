#ifndef EVA2_DESKTOP_FAST_H
#define EVA2_DESKTOP_FAST_H

/* Shows that the game is fast-forwarded, in the form of its own clock. times: how fast, 0 for not at all. Between ui_begin and
 * ui_end, also when it is not: it fades. */
void fast_draw(float view, int times);

#endif
