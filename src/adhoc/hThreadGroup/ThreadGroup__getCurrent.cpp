#include "types.h"

extern "C" void hThreadGroup__initHandleFromCast(s32 *buf);
extern "C" s32 *adhoc__add0x10ToInput_00323080(s32 h);
extern "C" void RefCounter__retain(s32 obj);
extern "C" void RefCounter__release(s32 obj);
extern "C" void hThreadGroupHandle__destroy(s32 *buf, s32 flags);

extern "C" void ThreadGroup__getCurrent(s32 *ret)
{
    s32 buf[4];

    hThreadGroup__initHandleFromCast(buf);
    s32 *src = adhoc__add0x10ToInput_00323080(buf[0]);
    if (ret != src) {
        s32 obj = *src;
        if (obj != 0)
            RefCounter__retain(obj);
        s32 old = *ret;
        if (old != 0)
            RefCounter__release(old);
        *ret = obj;
    }
    hThreadGroupHandle__destroy(buf, 2);
}
