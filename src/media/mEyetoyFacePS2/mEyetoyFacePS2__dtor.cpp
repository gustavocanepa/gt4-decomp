#include "gt4/mEyetoyFacePS2.h"
typedef int s32;

extern void *mEyetoyFacePS2__vtable;
extern "C" void mEyetoyFace__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mEyetoyFacePS2__dtor(struct mEyetoyFacePS2 *self, s32 deleteFlags) {
    self->unk4 = &mEyetoyFacePS2__vtable;
    mEyetoyFace__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xac, 0x4, "RefCounter");
    }
}
