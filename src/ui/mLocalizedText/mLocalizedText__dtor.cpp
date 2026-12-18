/* Deleting destructor of mLocalizedText (a tiny object of 0x10 bytes: base, vtable at +4 and two std::strings at +8 and +0xC; inferred from the offsets released).
 * The strings are released in reverse order (+0xC, then +8), the RefCounter base destructor runs with flag 0, and bit 0 of flags frees the object (size 0x10, alignment 4). */
#include "gt4/mLocalizedText.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mLocalizedText__vtable;
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}


extern "C" void mLocalizedText__dtor(void *self, s32 flags) {
    ((struct mLocalizedText *)self)->unk4 = &mLocalizedText__vtable;
    str_release((Str *)((char *)self + 0xc));
    str_release((Str *)((char *)self + 0x8));
    RefCounter__dtor(self, 0x0);
    if ((flags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x10, 0x4, "RefCounter");
    }
}
