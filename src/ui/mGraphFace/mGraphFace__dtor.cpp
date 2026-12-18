#include "gt4/mGraphFace.h"
typedef int s32;

extern void *mGraphFace__vtable;
extern "C" void mColorFace__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mGraphFace__dtor(struct mGraphFace *self, s32 deleteFlags) {
    self->unk4 = &mGraphFace__vtable;
    mColorFace__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x8c4, 0x4, "RefCounter");
    }
}
