#include "types.h"

struct RefCounter;

extern "C" void hClassHandle__destroy(void *arg0, int arg1);
extern "C" void hClass__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_002F3A70(s32 *arg0, s32 *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void func_002F2BE8(s32 *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    s32 r;

    hClass__initHandleFromCast(buf0, arg1);
    hClass__initHandleFromCast(buf1, (void *)arg3);
    r = func_002F3A70(buf0, buf1);
    p_s2 = buf2;
    adhoc__boxInt(p_s2, (void *)r);
    if (arg0 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(p_s2, 2);
    hClassHandle__destroy(buf1, 2);
    hClassHandle__destroy(buf0, 2);
}
