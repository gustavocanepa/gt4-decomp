#include "gt4/mPhotoViewFace.h"
typedef int s32;

extern void *mPhotoViewFace__vtable;
extern "C" void mWidget__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mPhotoViewFace__dtor(struct mPhotoViewFace *self, s32 deleteFlags) {
    self->unk4 = &mPhotoViewFace__vtable;
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xa0, 0x4, "RefCounter");
    }
}
