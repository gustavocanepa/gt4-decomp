#include "gt4/mHBox.h"
typedef int s32;

extern void *mHBox__vtable;
extern "C" void mDBox__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mHBox__dtor(struct mHBox *self, s32 deleteFlags) {
    self->unk4 = &mHBox__vtable;
    mDBox__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xd0, 0x4, "RefCounter");
    }
}
