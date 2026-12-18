#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_0086CB80[];
extern char D_0086CC80[];
extern "C" void func_00548368(void *);
extern "C" void func_00548458(void *);
extern "C" void network__destroyAndDeleteIfOwned_00548498(void *, s32) throw();
extern "C" void network__destroyAndDeleteIfOwned_005483C0(void *, s32) throw();

extern "C" void unitStatics_00548950__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_00548368(D_0086CB80);
    if (priority == 0xFFFF && initialize == 1) func_00548458(D_0086CC80);
    if (priority == 0xFFFF && initialize == 0) network__destroyAndDeleteIfOwned_00548498(D_0086CC80, 0x2);
    if (priority == 0xFFFF && initialize == 0) network__destroyAndDeleteIfOwned_005483C0(D_0086CB80, 0x2);
}
