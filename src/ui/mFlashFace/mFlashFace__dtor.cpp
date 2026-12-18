#include "gt4/mFlashFace.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mFlashFace__vtable;
extern "C" void RefHandle__destroy_00291048(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mWidget__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}


extern "C" void mFlashFace__dtor(void *self, s32 deleteFlags) {
    ((struct mFlashFace *)self)->unk4 = &mFlashFace__vtable;
    if ((char *)self + 0xa8 != 0) {
        char *p0 = (char *)self + 0xb0;
        while ((char *)self + 0xa8 != p0) {
            p0 -= 0x4;
            RefHandle__destroy_00291048(p0, 0x2);
        }
    }
    str_release((Str *)((char *)self + 0xa0));
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xb8, 0x4, "RefCounter");
    }
}
