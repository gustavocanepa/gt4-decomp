#include "gt4/mMotionEvent.h"
typedef int s32;

extern void *mMotionEvent__vtable;
extern "C" void mWindowEvent__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mMotionEvent__dtor(struct mMotionEvent *self, s32 deleteFlags) {
    self->unk4_pvoid = &mMotionEvent__vtable;
    mWindowEvent__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x28, 0x4, "RefCounter");
    }
}
