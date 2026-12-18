#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00622B60[];
extern "C" void RaceInput__structor_1(void *, s32);
extern "C" void RaceInput__dtor(void *, s32) throw();

extern "C" void unitStatics_004270B0__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) RaceInput__structor_1(D_00622B60, 0x0);
    if (priority == 0xFFFF && initialize == 0) RaceInput__dtor(D_00622B60, 0x2);
}
