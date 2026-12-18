#include "types.h"

struct RefCounter;

extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(struct RefCounter *p);
extern "C" void RefCounter__release(struct RefCounter *p);

extern "C" void adhoc__nilp(s32 *arg0, void *arg1, s32 *arg2) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    if (*arg2 == 0) {
        adhoc__boxInt(buf0, (void *)1);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain((struct RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((struct RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 2);
    } else {
        adhoc__boxInt(buf0, (void *)0);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain((struct RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((struct RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 2);
    }
}
