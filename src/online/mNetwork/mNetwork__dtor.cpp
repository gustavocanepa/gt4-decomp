#include "gt4/mNetwork.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void mPipeHandle__destroy(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mNetwork__vtable;

extern "C" void mNetwork__dtor(void *self, s32 deleteFlags) {
    ((struct mNetwork *)self)->unk4 = &mNetwork__vtable;
    mPipeHandle__destroy((char *)self + 0x1C4, 2);
    mPipeHandle__destroy((char *)self + 0x1C0, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x1FC, 4, "RefCounter");
    }
}
