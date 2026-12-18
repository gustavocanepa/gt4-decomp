#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0064FBF8[];
extern "C" void func_00559680(void *) throw();

extern "C" void unitStatics_005598A8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00559680(D_0064FBF8);
}
