#include "gt4/mFinalizeEvent.h"
typedef int s32;

extern "C" void mEvent__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mFinalizeEvent__vtable;

extern "C" void mFinalizeEvent__dtor(struct mFinalizeEvent *self, s32 deleteFlags) {
    self->unk4 = &mFinalizeEvent__vtable;
    mEvent__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x20, 4, "RefCounter");
    }
}
