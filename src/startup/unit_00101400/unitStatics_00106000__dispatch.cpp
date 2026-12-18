#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_006184C0[];
extern "C" void func_00105FD8(void *) throw();

extern "C" void unitStatics_00106000__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00105FD8(D_006184C0);
}
