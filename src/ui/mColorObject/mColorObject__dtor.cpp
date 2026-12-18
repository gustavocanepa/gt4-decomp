#include "gt4/mColorObject.h"
typedef int s32;

extern "C" void func_00203118(void *arg0, s32 arg1);
extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mColorObject__vtable;

extern "C" void mColorObject__dtor(void *self, s32 deleteFlags) {
    ((struct mColorObject *)self)->unk4 = &mColorObject__vtable;
    func_00203118((char *)self + 0x10, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x20, 4, "RefCounter");
    }
}
