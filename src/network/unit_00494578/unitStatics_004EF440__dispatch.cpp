#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00645440[];
extern "C" void func_004EEA00(void *);
extern "C" void func_004EEA40(void *, s32) throw();

extern "C" void unitStatics_004EF440__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_004EEA00(D_00645440);
    if (priority == 0xFFFF && initialize == 0) func_004EEA40(D_00645440, 0x2);
}
