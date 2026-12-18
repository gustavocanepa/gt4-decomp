#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00624898[];
extern char D_00848678[];
extern "C" void func_004858E0(void *, void *, s32);
extern "C" void func_00485938(void *, s32);

extern "C" void unitStatics_00485800__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_004858E0(D_00624898, D_00848678, 0x100);
    if (priority == 0xFFFF && initialize == 0) func_00485938(D_00624898, 0x2);
}
