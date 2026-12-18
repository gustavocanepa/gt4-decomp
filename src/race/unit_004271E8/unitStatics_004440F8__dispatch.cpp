#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_006235A8[];
extern "C" void func_00443308(void *);
extern "C" void func_00443378(void *, s32) throw();

extern "C" void unitStatics_004440F8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00443308(D_006235A8);
    if (priority == 0xFFFF && initialize == 0) func_00443378(D_006235A8, 0x2);
}
