#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00621340[];
extern "C" void RaceBGMBase__storeAddress0x67D768At0x4(void *);
extern "C" void RaceBGMBase__dtor(void *, s32) throw();

extern "C" void unitStatics_0038C070__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) RaceBGMBase__storeAddress0x67D768At0x4(D_00621340);
    if (priority == 0xFFFF && initialize == 0) RaceBGMBase__dtor(D_00621340, 0x2);
}
