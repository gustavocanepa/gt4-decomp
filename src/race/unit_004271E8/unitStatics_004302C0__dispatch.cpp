#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00845C48[];
extern char D_006A54B0[];
extern "C" void libstream__writeWordPairAt0x4And0x0_0057B198(void *, void *, s32);

extern "C" void unitStatics_004302C0__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) libstream__writeWordPairAt0x4And0x0_0057B198(D_00845C48, D_006A54B0, 0x4);
}
