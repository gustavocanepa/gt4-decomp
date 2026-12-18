#include "gt4/mSceneViewFace.h"
typedef int s32;

extern "C" void mWidget__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mSceneViewFace__vtable;

extern "C" void mSceneViewFace__dtor(struct mSceneViewFace *self, s32 deleteFlags) {
    self->unk4 = &mSceneViewFace__vtable;
    mWidget__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC0, 4, "RefCounter");
    }
}
