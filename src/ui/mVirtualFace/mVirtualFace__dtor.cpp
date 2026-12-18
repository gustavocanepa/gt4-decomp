#include "gt4/mVirtualFace.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mWidget__dtor(void *, s32);

extern void *mVirtualFace__vtable;

extern "C" void mVirtualFace__dtor(void *self, s32 deleteFlags) {
    ((struct mVirtualFace *)self)->unk4_pvoid = &mVirtualFace__vtable;
    RefHandle__destroy_00309378((char *)self + 0xA4, 2);
    hFunctionObjectHandle__destroy((char *)self + 0xA0, 2);
    mWidget__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xA8, 4, "RefCounter");
    }
}
