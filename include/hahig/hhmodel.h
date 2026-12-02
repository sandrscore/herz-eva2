#ifndef HAHIG_HHMODEL_H
#define HAHIG_HHMODEL_H
#include "hh_assert.h"
#include "hahig/hhobject.h"

#define HHMO_OBJTYPE 0x4f4d /* MO */

static inline int hhObjectTypeGet(HHObject *self)
{
    return self->objtype;
}

/* Set the model's texture-wait flag (work +0x1A0). Units that never call it still get its
 * string literals: gcc 2.96 emits them at the definition. */
static inline void hhModelUseTexWaitSet(HHObject *self, int wait)
{
#line 278 "../hahig/hhmodel.h"
    HH_ASSERTMSG(hhObjectTypeGet( self ) == HHMO_OBJTYPE, ("モデルオブジェクト以外が渡されました"));
    *(int *)((char *)self->work + 0x1A0) = wait;
}
#endif
