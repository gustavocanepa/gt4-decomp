#include "gt4/mButton.h"
typedef int s32;

extern "C" void hFunctionObjectHandle__destroy(void *arg0, s32 arg1);
extern "C" void mComposite__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mButton__vtable;

extern "C" void mButton__dtor(void *self, s32 deleteFlags) {
    ((struct mButton *)self)->unk4_pvoid = &mButton__vtable;
    hFunctionObjectHandle__destroy((char *)self + 0xB0, 2);
    mComposite__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xB4, 4, "RefCounter");
    }
}
