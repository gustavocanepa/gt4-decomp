#include "gt4/mKeyEvent.h"
typedef int s32;

extern "C" void mWindowEvent__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mKeyEvent__vtable;

extern "C" void mKeyEvent__dtor(struct mKeyEvent *self, s32 deleteFlags) {
    self->unk4 = &mKeyEvent__vtable;
    mWindowEvent__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x30, 4, "RefCounter");
    }
}
