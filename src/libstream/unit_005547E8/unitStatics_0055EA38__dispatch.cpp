#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char D_008735C0[];
extern char D_008739C0[];
extern "C" void func_0055E398(void *);
extern "C" void libstream__destroyAndDeleteIfOwned_0055E3E0(void *, s32) throw();

extern "C" void unitStatics_0055EA38__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_0055E398(D_008735C0);
    if (priority == 0xFFFF && initialize == 1) func_0055E398(D_008739C0);
    if (priority == 0xFFFF && initialize == 0) libstream__destroyAndDeleteIfOwned_0055E3E0(D_008739C0, 0x2);
    if (priority == 0xFFFF && initialize == 0) libstream__destroyAndDeleteIfOwned_0055E3E0(D_008735C0, 0x2);
}
