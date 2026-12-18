#include "gt4/mScaleBar.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mFBox__dtor(void *, s32);

extern void *mScaleBar__vtable;

extern "C" void mScaleBar__dtor(void *self, s32 deleteFlags) {
    ((struct mScaleBar *)self)->unk4 = &mScaleBar__vtable;
    hFunctionObjectHandle__destroy((char *)self + 0xFC, 2);
    hFunctionObjectHandle__destroy((char *)self + 0xF8, 2);
    mFBox__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x108, 4, "RefCounter");
    }
}
