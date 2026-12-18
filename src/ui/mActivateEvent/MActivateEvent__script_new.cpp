#include "types.h"

extern "C" void mActivateEvent__allocateHandle(s32 *buf, s32 a, s32 b);
extern "C" void RefCounter__retain(s32 obj);
extern "C" void RefCounter__release(s32 obj);
extern "C" void mActivateEventHandle__destroy(s32 *buf, s32 flags);

extern "C" void MActivateEvent__script_new(s32 *ret)
{
    s32 buf[4];

    mActivateEvent__allocateHandle(buf, 0, 0);
    if (ret != buf) {
        s32 obj = buf[0];
        if (obj != 0)
            RefCounter__retain(obj);
        s32 old = *ret;
        if (old != 0)
            RefCounter__release(old);
        *ret = obj;
    }
    mActivateEventHandle__destroy(buf, 2);
}
