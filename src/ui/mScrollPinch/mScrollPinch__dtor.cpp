#include "gt4/mScrollPinch.h"
typedef int s32;

extern void *mScrollPinch__vtable;
extern "C" void mComposite__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mScrollPinch__dtor(struct mScrollPinch *self, s32 deleteFlags) {
    self->unk4 = &mScrollPinch__vtable;
    mComposite__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xbc, 0x4, "RefCounter");
    }
}
