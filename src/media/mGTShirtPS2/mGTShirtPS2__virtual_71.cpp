#include "types.h"

extern "C" void mWidgetHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void mWidgetHandle__destroy(void *arg0, s32 arg1);
extern "C" void mWidget__initHandleFromCast(void *arg0, s32 *arg1);
extern "C" void RefCounter__retain(s32 obj);
extern "C" void RefCounter__release(s32 obj);

extern "C" void mGTShirtPS2__virtual_71(void *arg0, s32 *arg1)
{
    s32 buf[4];
    s32 tmp;
    s32 *ret = (s32 *)((char *)arg0 + 0x2DC);

    if (*arg1 == 0) {
        tmp = 0;
        mWidgetHandle__initRetained(buf, &tmp);
    } else {
        mWidget__initHandleFromCast(buf, arg1);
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
    mWidgetHandle__destroy(buf, 2);
}
