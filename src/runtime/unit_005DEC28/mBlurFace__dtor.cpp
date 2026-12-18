#include "gt4/mBlurFace.h"
typedef int s32;

extern void *mBlurFace__vtable;
extern "C" void mWidget__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mBlurFace__dtor(struct mBlurFace *self, s32 deleteFlags) {
    self->unk4_pvoid = &mBlurFace__vtable;
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xac, 0x4, "RefCounter");
    }
}
