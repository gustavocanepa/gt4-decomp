#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_006D6708[];
extern "C" void func_00100910(void *);
extern "C" void func_00100950(void *, s32) throw();

extern "C" void unitStatics_00100C78__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00100910(D_006D6708);
    if (priority == 0xFFFF && initialize == 0) func_00100950(D_006D6708, 0x2);
}
