#include "gt4/mFlash.h"
typedef int s32;

extern "C" void mData__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mFlash__vtable;

extern "C" void mFlash__dtor(struct mFlash *self, s32 deleteFlags) {
    self->unk4 = &mFlash__vtable;
    mData__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC, 4, "RefCounter");
    }
}
