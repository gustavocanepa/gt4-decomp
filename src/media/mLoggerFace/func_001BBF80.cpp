#include "types.h"

extern "C" void mLoggerControlHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void mLoggerControl__initHandleFromCast(void *arg0, s32 *arg1);
extern "C" void mLoggerControlHandle__destroy(void *arg0, int arg1);
extern "C" void func_0011FF38(char *arg0, s32 arg1, void *arg2);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void func_001BBF80(char *arg0, s32 *arg1) {
    s32 buf[4];
    s32 zero;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    s32 temp;

    dst = (s32 *)(arg0 + 0xA4);
    if (*arg1 == 0) {
        zero = 0;
        mLoggerControlHandle__initRetained(buf, &zero);
    } else {
        mLoggerControl__initHandleFromCast(buf, arg1);
    }
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *dst = newVal;
    }
    mLoggerControlHandle__destroy(buf, 2);
    temp = *dst;
    if (temp != 0) {
        func_0011FF38((char *)temp, *(s32 *)(arg0 + 0xA0), arg0);
    }
}
