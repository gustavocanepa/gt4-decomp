#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00845C40[];
extern char D_006A53D8[];
extern "C" void libstream__writeWordPairAt0x4And0x0_0057B198(void *, void *, s32);

extern "C" void unitStatics_00430210__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) libstream__writeWordPairAt0x4And0x0_0057B198(D_00845C40, D_006A53D8, 0x17);
}
