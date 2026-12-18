#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00650500[];
extern "C" void func_0055A3D8(void *) throw();

extern "C" void unitStatics_0055A6D8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_0055A3D8(D_00650500);
}
