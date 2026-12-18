#include "gt4/mShell.h"
typedef int s32;

extern "C" void mPipeHandle__destroy(void *arg0, s32 arg1);
extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mShell__vtable;

extern "C" void mShell__dtor(void *self, s32 deleteFlags) {
    ((struct mShell *)self)->unk4 = &mShell__vtable;
    mPipeHandle__destroy((char *)self + 0x10, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x14, 4, "RefCounter");
    }
}
