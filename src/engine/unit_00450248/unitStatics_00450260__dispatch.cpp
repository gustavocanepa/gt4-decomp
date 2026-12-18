#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char SettingSerialize__runtime_class[];
extern char D_006AA870[];
extern char D_00623878[];
extern "C" void func_0044CF10(void *, void *, void *);
extern "C" void race__destroyAndDeleteIfOwned_0044CF30(void *, s32);

extern "C" void unitStatics_00450260__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_0044CF10(SettingSerialize__runtime_class, D_006AA870, D_00623878);
    if (priority == 0xFFFF && initialize == 0) race__destroyAndDeleteIfOwned_0044CF30(SettingSerialize__runtime_class, 0x2);
}
