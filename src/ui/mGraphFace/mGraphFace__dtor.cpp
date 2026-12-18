#include "gt4/mGraphFace.h"
typedef int s32;

extern void *mGraphFace__vtable;
extern "C" void mColorFace__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mGraphFace__dtor(struct mGraphFace *self, s32 deleteFlags) {
    self->unk4 = &mGraphFace__vtable;
    mColorFace__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x8c4, 0x4, "RefCounter");
    }
}
