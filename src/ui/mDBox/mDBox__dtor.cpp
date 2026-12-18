#include "gt4/mDBox.h"
typedef int s32;

extern void *mDBox__vtable;
extern "C" void mBox__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mDBox__dtor(struct mDBox *self, s32 deleteFlags) {
    self->unk4 = &mDBox__vtable;
    mBox__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xd0, 0x4, "RefCounter");
    }
}
