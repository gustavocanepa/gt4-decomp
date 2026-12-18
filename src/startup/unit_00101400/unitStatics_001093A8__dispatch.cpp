#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0081ED48[];
extern char D_00618700[];
extern "C" void func_00108F78(void *, void *);
extern "C" void startup__destroyAndDeleteIfOwned_00108FE0(void *, s32);

extern "C" void unitStatics_001093A8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00108F78(D_0081ED48, D_00618700);
    if (priority == 0xFFFF && initialize == 0) startup__destroyAndDeleteIfOwned_00108FE0(D_0081ED48, 0x2);
}
