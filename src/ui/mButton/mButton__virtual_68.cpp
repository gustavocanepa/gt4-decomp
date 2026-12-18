#include "types.h"

extern "C" void hFunctionObjectHandle__initRetained(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mTextFace__noOp(s32 *, s32);

extern "C" void mButton__virtual_68(s32 *arg0, s32 arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    p_s1 = (s32 *)((char *)arg0 + 0xB0);
    buf1[0] = 0;
    hFunctionObjectHandle__initRetained(buf0, buf1);
    if ((char *)p_s1 != (char *)buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *p_s1;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *p_s1 = newVal;
    }
    hFunctionObjectHandle__destroy(buf0, 2);
    mTextFace__noOp(arg0, arg1);
}
