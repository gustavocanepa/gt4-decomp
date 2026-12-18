#include "gt4/mMovieFace.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void RefHandle__destroy_0021D828(void *, s32);
extern "C" void func_002207B0(void *, s32);
extern "C" void mImageFace__dtor(void *, s32);

extern void *mMovieFace__vtable;

extern "C" void mMovieFace__dtor(void *self, s32 deleteFlags) {
    ((struct mMovieFace *)self)->unk4 = &mMovieFace__vtable;
    RefHandle__destroy_0021D828((char *)self + 0x114, 2);
    func_002207B0((char *)self + 0xF0, 2);
    mImageFace__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x160, 4, "RefCounter");
    }
}
