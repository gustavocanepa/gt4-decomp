#include "gt4/mVBox.h"
typedef int s32;

extern void *mVBox__vtable;
extern "C" void mDBox__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mVBox__dtor(struct mVBox *self, s32 deleteFlags) {
    self->unk4 = &mVBox__vtable;
    mDBox__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xd0, 0x4, "RefCounter");
    }
}
