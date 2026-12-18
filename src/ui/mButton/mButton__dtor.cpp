#include "gt4/mButton.h"
typedef int s32;

extern "C" void func_002F9B38(void *arg0, s32 arg1);
extern "C" void mComposite__dtor(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mButton__vtable;

extern "C" void mButton__dtor(void *self, s32 deleteFlags) {
    ((struct mButton *)self)->unk4_pvoid = &mButton__vtable;
    func_002F9B38((char *)self + 0xB0, 2);
    mComposite__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0xB4, 4, "RefCounter");
    }
}
