#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_00846918[];
extern char D_00846948[];
extern char D_00846950[];
extern "C" void func_00574D78(void *);
extern "C" void libstream__forwardToClearWordPairAt0x4And0x0(void *);
extern "C" void func_005792D8(void *);
extern "C" void func_005760A8(void *, s32);
extern "C" void func_00574DA8(void *, s32);

extern "C" void unitStatics_00462370__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00574D78(D_00846918);
    if (priority == 0xFFFF && initialize == 1) libstream__forwardToClearWordPairAt0x4And0x0(D_00846948);
    if (priority == 0xFFFF && initialize == 1) func_005792D8(D_00846950);
    if (priority == 0xFFFF && initialize == 0) func_005760A8(D_00846948, 0x2);
    if (priority == 0xFFFF && initialize == 0) func_00574DA8(D_00846918, 0x2);
}
