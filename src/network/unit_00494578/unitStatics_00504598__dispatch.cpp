#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_006497B0[];
extern "C" void func_00503928(void *);
extern "C" void func_005039A8(void *, s32) throw();

extern "C" void unitStatics_00504598__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00503928(D_006497B0);
    if (priority == 0xFFFF && initialize == 0) func_005039A8(D_006497B0, 0x2);
}
