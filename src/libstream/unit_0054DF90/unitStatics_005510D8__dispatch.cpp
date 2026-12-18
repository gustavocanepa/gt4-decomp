#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0086F800[];
extern "C" void func_00550AE0(void *);
extern "C" void libstream__destroyAndDeleteIfOwned_00550B20(void *, s32) throw();

extern "C" void unitStatics_005510D8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00550AE0(D_0086F800);
    if (priority == 0xFFFF && initialize == 0) libstream__destroyAndDeleteIfOwned_00550B20(D_0086F800, 0x2);
}
