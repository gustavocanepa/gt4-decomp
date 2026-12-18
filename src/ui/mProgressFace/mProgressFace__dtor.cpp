#include "gt4/mProgressFace.h"
typedef int s32;

extern "C" void func_00228480(void *arg0, s32 arg1);
extern "C" void mImageFace__dtor(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mProgressFace__vtable;

extern "C" void mProgressFace__dtor(void *self, s32 deleteFlags) {
    ((struct mProgressFace *)self)->unk4 = &mProgressFace__vtable;
    func_00228480((char *)self + 0xF0, 2);
    mImageFace__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x100, 4, "RefCounter");
    }
}
