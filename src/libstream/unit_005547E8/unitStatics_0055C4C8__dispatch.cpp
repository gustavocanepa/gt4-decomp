#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00650EC8[];
extern "C" void func_0055C0B8(void *) throw();

extern "C" void unitStatics_0055C4C8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_0055C0B8(D_00650EC8);
}
