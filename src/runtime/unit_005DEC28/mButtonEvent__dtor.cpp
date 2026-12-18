#include "gt4/mButtonEvent.h"
typedef int s32;

extern "C" void mWindowEvent__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mButtonEvent__vtable;

extern "C" void mButtonEvent__dtor(struct mButtonEvent *self, s32 deleteFlags) {
    self->unk4 = &mButtonEvent__vtable;
    mWindowEvent__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x30, 4, "RefCounter");
    }
}
