#include "gt4/mVirtualFace.h"
typedef int s32;

extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_00309378(void *, s32);
extern "C" void func_002F9B38(void *, s32);
extern "C" void mWidget__dtor(void *, s32);

extern void *mVirtualFace__vtable;

extern "C" void mVirtualFace__dtor(void *self, s32 deleteFlags) {
    ((struct mVirtualFace *)self)->unk4_pvoid = &mVirtualFace__vtable;
    func_00309378((char *)self + 0xA4, 2);
    func_002F9B38((char *)self + 0xA0, 2);
    mWidget__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0xA8, 4, "RefCounter");
    }
}
