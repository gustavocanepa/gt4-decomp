#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char particle_param_[];
extern "C" void func_003C2B20(void *) throw();

extern "C" void unitStatics_003C2D28__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_003C2B20(particle_param_);
}
