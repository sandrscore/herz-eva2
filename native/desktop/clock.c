/* Game side. Clock and callbacks are not part of the save. Only the minute counter and
 * tick interval are part of the on-disc game state. */
#include "../../src/gmsave.c"

signed char D_001DBED0[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
int D_003846C4, D_003176D8, D_003176DC, D_003176E0;
GmTimer D_003176E8[64];
