#include "types.h"

struct RefCounter;

extern "C" void hClassHandle__destroy(void *arg0, int arg1);
extern "C" void hClass__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_002F3A88(s32 *arg0, s32 *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void func_002F2CB0(s32 *arg0, void *arg1, int arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p2;
    s32 v;
    s32 newVal;
    s32 oldVal;

    hClass__initHandleFromCast(buf0, arg1);
    hClass__initHandleFromCast(buf1, arg3);
    v = func_002F3A88(buf0, buf1);
    p2 = buf2;
    adhoc__boxInt(p2, (void *)v);
    if (arg0 != p2) {
        newVal = *p2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(p2, 2);
    hClassHandle__destroy(buf1, 2);
    hClassHandle__destroy(buf0, 2);
}
