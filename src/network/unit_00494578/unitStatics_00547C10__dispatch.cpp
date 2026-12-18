#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0086C8D8[];
extern char D_0086C8E0[];
extern "C" void libstream__forwardToClearWordPairAt0x4And0x0(void *);
extern "C" void func_005474C8(void *);
extern "C" void func_005474F8(void *, s32);
extern "C" void func_005760A8(void *, s32);

extern "C" void unitStatics_00547C10__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) libstream__forwardToClearWordPairAt0x4And0x0(D_0086C8D8);
    if (priority == 0xFFFF && initialize == 1) func_005474C8(D_0086C8E0);
    if (priority == 0xFFFF && initialize == 0) func_005474F8(D_0086C8E0, 0x2);
    if (priority == 0xFFFF && initialize == 0) func_005760A8(D_0086C8D8, 0x2);
}
