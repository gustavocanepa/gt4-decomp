#include "gt4/mFlashPS2.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_00272920(void *);
extern "C" void mFlash__dtor(void *, s32);

extern void *mFlashPS2__vtable;

extern "C" void mFlashPS2__dtor(struct mFlashPS2 *self, s32 deleteFlags) {
    self->unk4 = &mFlashPS2__vtable;
    func_00272920(self);
    mFlash__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x20, 4, "RefCounter");
    }
}
