#include "gt4/mRenderContextPS2.h"
typedef int s32;

extern "C" void func_00105280(void *arg0, s32 arg1);
extern "C" void mRenderContext__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mRenderContextPS2__vtable;

extern "C" void mRenderContextPS2__dtor(void *self, s32 deleteFlags) {
    ((struct mRenderContextPS2 *)self)->unk4 = &mRenderContextPS2__vtable;
    func_00105280((char *)self + 0x1D5C, 2);
    mRenderContext__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x1DAC, 4, "RefCounter");
    }
}
