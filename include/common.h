#ifndef EVA2_COMMON_H
#define EVA2_COMMON_H
/* Common header included by most game/engine translation units.
 *
 * The original header defines static inline helpers that most files never call. gcc 2.96
 * still emits their string literals at the point of definition, so every TU's .rodata
 * starts with this block (152 copies in the ELF). The bodies below are placeholders that
 * reproduce those literals in order; the real helpers are not reconstructed yet. */
#include "include_asm.h"
#include "hh_assert.h"

extern int printf(const char *fmt, ...);

/* Files whose .rodata is still assembly define EVA2_NO_HEADER_STRINGS before including this. */
#ifndef EVA2_NO_HEADER_STRINGS

/* Unknown helper that replaces an event-processing callback and warns when one is set. */
static inline void eva2_event_callback_warn(void *old_cb)
{
    if (old_cb)
        printf("[警告] イベント処理コールバックを上書きします。\n");
}

/* Most game files also include hhmodel.h; engine files such as hhfont.c do not
 * (their header block is the warning string alone). */
#ifndef EVA2_NO_HHMODEL
#include "hahig/hhmodel.h"
#endif
#endif /* EVA2_NO_HEADER_STRINGS */
#endif
