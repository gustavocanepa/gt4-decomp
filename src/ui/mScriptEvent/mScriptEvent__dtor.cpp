/* Deleting destructor of mScriptEvent (object size 0x28, freed with the allocator name "RefCounter" when bit 0 of flags is set).
 * It resets the vtable at +4, destroys the member at +0x24 (hArrayHandle__destroy, 2), releases the std::string at +0x20, then runs the mEvent base destructor with flag 0. */
#include "gt4/mScriptEvent.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mScriptEvent__vtable;
extern "C" void hArrayHandle__destroy(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mEvent__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}


extern "C" void mScriptEvent__dtor(void *self, s32 flags) {
    ((struct mScriptEvent *)self)->unk4 = &mScriptEvent__vtable;
    hArrayHandle__destroy((char *)self + 0x24, 0x2);
    str_release((Str *)((char *)self + 0x20));
    mEvent__dtor(self, 0x0);
    if ((flags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x28, 0x4, "RefCounter");
    }
}
