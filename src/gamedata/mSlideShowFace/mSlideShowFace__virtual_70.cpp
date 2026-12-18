#include "types.h"

extern "C" void mWidget__noOp(void *, s32, s32);
extern "C" void func_001AB4C0(void *, s32);

extern "C" void mSlideShowFace__virtual_70(void *arg0, s32 arg1) {
    mWidget__noOp(arg0, arg1, 0);
    func_001AB4C0(arg0, arg1);
}
