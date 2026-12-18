#include "types.h"

extern "C" void *adhoc__allocateAligned(unsigned int size, int align, const char *name);
extern "C" s32 mMotionEvent__structor_0(void *arg0, void *arg1, void *arg2, f32 fparg0, f32 fparg1);
extern "C" void mWindowEventHandle__initRetained(void *arg0, void *arg1);

extern "C" void func_002BFA70(void *arg0, void *arg1, void *arg2, f32 fparg0, f32 fparg1) {
    void *s3 = arg0;
    void *s2 = arg1;
    void *s1 = arg2;
    void *s0 = adhoc__allocateAligned(0x28, 4, "RefCounter");
    mMotionEvent__structor_0(s0, s2, s1, fparg0, fparg1);
    void *local = s0;
    mWindowEventHandle__initRetained(s3, &local);
}
