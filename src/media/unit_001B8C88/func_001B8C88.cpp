#include "types.h"

extern "C" int mEyetoyImageProcessorHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void mEyetoyImageProcessorHandle__destroy(void *arg0, s32 arg1);
extern "C" void mEyetoyImageProcessor__initHandleFromCast(void *arg0, s32 *arg1);
extern "C" void RefCounter__retain(s32 obj);
extern "C" void RefCounter__release(s32 obj);

extern "C" void func_001B8C88(void *arg0, s32 *arg1)
{
    s32 buf[4];
    s32 tmp;
    s32 *ret = (s32 *)((char *)arg0 + 0xA0);

    if (*arg1 == 0) {
        tmp = 0;
        mEyetoyImageProcessorHandle__initRetained(buf, &tmp);
    } else {
        mEyetoyImageProcessor__initHandleFromCast(buf, arg1);
    }
    if (ret != buf) {
        s32 obj = buf[0];
        if (obj != 0)
            RefCounter__retain(obj);
        s32 old = *ret;
        if (old != 0)
            RefCounter__release(old);
        *ret = obj;
    }
    mEyetoyImageProcessorHandle__destroy(buf, 2);
}
