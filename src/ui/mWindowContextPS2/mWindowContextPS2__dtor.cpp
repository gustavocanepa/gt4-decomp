#include "gt4/mWindowContextPS2.h"
typedef int s32;

extern "C" void mWindowContext__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mWindowContextPS2__vtable;

extern "C" void mWindowContextPS2__dtor(struct mWindowContextPS2 *self, s32 deleteFlags) {
    self->unk4 = &mWindowContextPS2__vtable;
    mWindowContext__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x34, 4, "RefCounter");
    }
}
