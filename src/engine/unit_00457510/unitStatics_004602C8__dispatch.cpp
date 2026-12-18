#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00846640[];
extern char D_00846680[];
extern "C" void func_004858E0(void *, void *, s32);
extern "C" void func_00485938(void *, s32);

extern "C" void unitStatics_004602C8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_004858E0(D_00846640, D_00846680, 0x20);
    if (priority == 0xFFFF && initialize == 0) func_00485938(D_00846640, 0x2);
}
