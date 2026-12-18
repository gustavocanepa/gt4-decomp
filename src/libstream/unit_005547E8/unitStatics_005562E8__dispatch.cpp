#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0064CD00[];
extern "C" void func_00555088(void *);
extern "C" void libstream__destroyAndDeleteIfOwned_00555100(void *, s32) throw();

extern "C" void unitStatics_005562E8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00555088(D_0064CD00);
    if (priority == 0xFFFF && initialize == 0) libstream__destroyAndDeleteIfOwned_00555100(D_0064CD00, 0x2);
}
