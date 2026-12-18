#include "gt4/mSliderBar.h"
typedef int s32;

extern "C" void hFunctionObjectHandle__destroy(void *arg0, s32 arg1);
extern "C" void mFBox__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mSliderBar__vtable;

extern "C" void mSliderBar__dtor(void *self, s32 deleteFlags) {
    ((struct mSliderBar *)self)->unk4 = &mSliderBar__vtable;
    hFunctionObjectHandle__destroy((char *)self + 0xC8, 2);
    mFBox__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x110, 4, "RefCounter");
    }
}
