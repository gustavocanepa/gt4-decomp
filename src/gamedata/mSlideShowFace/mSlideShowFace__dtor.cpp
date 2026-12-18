#include "gt4/mSlideShowFace.h"
typedef int s32;

extern "C" void media__resetVptrAndDeleteIfOwned_001C7228(void *arg0, s32 arg1);
extern "C" void func_001C6B10(void *arg0, s32 arg1);
extern "C" void mWidget__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mSlideShowFace__vtable;

extern "C" void mSlideShowFace__dtor(void *self, s32 deleteFlags) {
    ((struct mSlideShowFace *)self)->unk4_pvoid = &mSlideShowFace__vtable;
    media__resetVptrAndDeleteIfOwned_001C7228((char *)self + 0x1E9C, 2);
    func_001C6B10((char *)self + 0xBC, 2);
    mWidget__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x1F54, 4, "RefCounter");
    }
}
