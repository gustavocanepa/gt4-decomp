#include "gt4/mScrollable.h"
typedef int s32;

extern void *mScrollable__vtable;
extern "C" void mComposite__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mScrollable__dtor(struct mScrollable *self, s32 deleteFlags) {
    self->unk4_pvoid = &mScrollable__vtable;
    mComposite__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xbc, 0x4, "RefCounter");
    }
}
