#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern char PDISTD__LOCALE[];
extern "C" void func_0048EE48(void *);
extern "C" void engine__destroyAndDeleteIfOwned_0048EE68(void *, s32) throw();

extern "C" void unitStatics_0048EEF8__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) func_0048EE48(PDISTD__LOCALE);
    if (priority == 0xFFFF && initialize == 0) engine__destroyAndDeleteIfOwned_0048EE68(PDISTD__LOCALE, 0x2);
}
