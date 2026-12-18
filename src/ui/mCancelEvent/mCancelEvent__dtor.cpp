#include "gt4/mCancelEvent.h"
typedef int s32;

extern "C" void mEvent__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mCancelEvent__vtable;

extern "C" void mCancelEvent__dtor(struct mCancelEvent *self, s32 deleteFlags) {
    self->unk4 = &mCancelEvent__vtable;
    mEvent__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x20, 4, "RefCounter");
    }
}
