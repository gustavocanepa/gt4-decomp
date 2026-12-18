#include "types.h"

extern "C" void mQuickWork__allocateHandle(void *buf);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void mQuickWorkHandle__destroy(void *buf, s32 arg1);

extern "C" void func_001242C8(s32 *arg0) {
    s32 buf[4];

    mQuickWork__allocateHandle(buf);
    if (arg0 != buf) {
        s32 s0 = buf[0];
        if (s0 != 0) {
            RefCounter__retain(s0);
        }
        s32 temp_v0 = *arg0;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        *arg0 = s0;
    }
    mQuickWorkHandle__destroy(buf, 2);
}
