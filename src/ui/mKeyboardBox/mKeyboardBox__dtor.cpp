#include "gt4/mKeyboardBox.h"
typedef int s32;

extern "C" void mInputTextFaceHandle__destroy(void *arg0, s32 arg1);
extern "C" void mComposite__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mKeyboardBox__vtable;

extern "C" void mKeyboardBox__dtor(void *self, s32 deleteFlags) {
    ((struct mKeyboardBox *)self)->unk4_pvoid = &mKeyboardBox__vtable;
    mInputTextFaceHandle__destroy((char *)self + 0xB0, 2);
    mComposite__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xB4, 4, "RefCounter");
    }
}
