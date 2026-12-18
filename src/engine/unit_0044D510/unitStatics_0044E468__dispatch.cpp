#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00623838[];
extern "C" void func_0044D818(void *);
extern "C" void engine__destroyAndDeleteIfOwned_0044D868(void *, s32) throw();

extern "C" void unitStatics_0044E468__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_0044D818(D_00623838);
    if (priority == 0xFFFF && initialize == 0) engine__destroyAndDeleteIfOwned_0044D868(D_00623838, 0x2);
}
