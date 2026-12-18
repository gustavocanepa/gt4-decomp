#include "gt4/mScrollWindow.h"
typedef int s32;

extern void *mScrollWindow__vtable;
extern "C" void mComposite__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mScrollWindow__dtor(struct mScrollWindow *self, s32 deleteFlags) {
    self->unk4 = &mScrollWindow__vtable;
    mComposite__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x134, 0x4, "RefCounter");
    }
}
