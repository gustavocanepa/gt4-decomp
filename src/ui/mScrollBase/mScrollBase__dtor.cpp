#include "gt4/mScrollBase.h"
typedef int s32;

extern void *mScrollBase__vtable;
extern "C" void mComposite__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mScrollBase__dtor(struct mScrollBase *self, s32 deleteFlags) {
    self->unk4 = &mScrollBase__vtable;
    mComposite__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0xb8, 0x4, "RefCounter");
    }
}
