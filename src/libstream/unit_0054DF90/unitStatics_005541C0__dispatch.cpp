#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0064CCC0[];
extern "C" void func_005540E8(void *);
extern "C" void libstream__destroyAndDeleteIfOwned_00554118(void *, s32) throw();

extern "C" void unitStatics_005541C0__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_005540E8(D_0064CCC0);
    if (priority == 0xFFFF && initialize == 0) libstream__destroyAndDeleteIfOwned_00554118(D_0064CCC0, 0x2);
}
