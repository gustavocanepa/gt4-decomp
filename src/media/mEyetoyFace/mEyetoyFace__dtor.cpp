#include "gt4/mEyetoyFace.h"
typedef int s32;

extern void *mEyetoyFace__vtable;
extern "C" void func_001B8248(void *, s32);
extern "C" void func_001B9BE8(void *, s32);
extern "C" void mWidget__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mEyetoyFace__dtor(void *self, s32 deleteFlags) {
    ((struct mEyetoyFace *)self)->unk4_pvoid = &mEyetoyFace__vtable;
    func_001B8248((char *)self + 0xa4, 0x2);
    func_001B9BE8((char *)self + 0xa0, 0x2);
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0xac, 0x4, "RefCounter");
    }
}
