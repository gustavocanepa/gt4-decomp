#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char PDISTD__UNIT_MANAGER[];
extern "C" void func_004723A0(void *);
extern "C" void engine__destroyAndDeleteIfOwned_004723D0(void *, s32) throw();

extern "C" void unitStatics_00472D50__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_004723A0(PDISTD__UNIT_MANAGER);
    if (priority == 0xFFFF && initialize == 0) engine__destroyAndDeleteIfOwned_004723D0(PDISTD__UNIT_MANAGER, 0x2);
}
