#include "types.h"

/* A function-local static object written out: guard D_00619CA4, object D_0083F5C0, its
   constructor RefHandle__initEmpty_0030BB18 and the atexit-registered destructor stub func_0030C260. */
extern "C" s32 D_00619CA4;
extern "C" char D_0083F5C0[];
extern "C" void *RefHandle__initEmpty_0030BB18(void *obj);
extern "C" void func_0030C260(void);
extern "C" s32 func_005A2ED0(void (*fn)(void));

extern "C" void *mLoggerControl__virtual_13(void) {
    if (D_00619CA4 == 0) {
        RefHandle__initEmpty_0030BB18(D_0083F5C0);
        D_00619CA4 = 1;
        func_005A2ED0(func_0030C260);
    }
    return D_0083F5C0;
}
