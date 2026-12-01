#ifndef HAHIG_HHMODEL_H
#define HAHIG_HHMODEL_H
#include "hh_assert.h"

#define HHMO_OBJTYPE 0x4f4d /* MO */
extern int hhObjectTypeGet(void *self);

/* Defined static inline in the original header; only its string literals survive in
 * files that do not call it (gcc 2.96 emits them at the definition). */
static inline void hhModelUseTexWaitSet(void *self, int wait)
{
#line 1 "../hahig/hhmodel.h"
    HH_ASSERTMSG(hhObjectTypeGet( self ) == HHMO_OBJTYPE, ("モデルオブジェクト以外が渡されました"));
}
#endif
