#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0086CA40[];
extern "C" void func_00547CE0(void *);
extern "C" void network__destroyAndDeleteIfOwned_00547D20(void *, s32) throw();

extern "C" void unitStatics_005482D0__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00547CE0(D_0086CA40);
    if (priority == 0xFFFF && initialize == 0) network__destroyAndDeleteIfOwned_00547D20(D_0086CA40, 0x2);
}
