#include "types.h"

extern "C" void mProgressHandle__initRetained(s32 *buf, s32 *val);
extern "C" void mProgress__initHandleFromCast(s32 *buf, s32 *src);
extern "C" void mProgressHandle__destroy(s32 *buf, s32 flags);
extern "C" void RefCounter__retain(s32 obj);
extern "C" void RefCounter__release(s32 obj);

extern "C" void func_001BC038(void *arg0, s32 *arg1)
{
    s32 buf[4];
    s32 val;
    s32 *slot = (s32 *)((char *)arg0 + 0xA8);

    if (*arg1 == 0) {
        val = 0;
        mProgressHandle__initRetained(buf, &val);
    } else {
        mProgress__initHandleFromCast(buf, arg1);
    }
    if (slot != buf) {
        s32 obj = buf[0];
        if (obj != 0)
            RefCounter__retain(obj);
        s32 old = *slot;
        if (old != 0)
            RefCounter__release(old);
        *slot = obj;
    }
    mProgressHandle__destroy(buf, 2);
}
