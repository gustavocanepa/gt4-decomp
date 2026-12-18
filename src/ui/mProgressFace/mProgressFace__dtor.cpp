#include "gt4/mProgressFace.h"
typedef int s32;

extern "C" void mProgressHandle__destroy(void *arg0, s32 arg1);
extern "C" void mImageFace__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mProgressFace__vtable;

extern "C" void mProgressFace__dtor(void *self, s32 deleteFlags) {
    ((struct mProgressFace *)self)->unk4 = &mProgressFace__vtable;
    mProgressHandle__destroy((char *)self + 0xF0, 2);
    mImageFace__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x100, 4, "RefCounter");
    }
}
