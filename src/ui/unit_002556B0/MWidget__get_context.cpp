#include "types.h"

extern "C" void func_00255110(s32 *arg0);
extern "C" void func_0025A7E0(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void func_0026A118(s32 *arg0, s32 arg1);
extern "C" void func_002550B8(s32 *arg0, s32 arg1);

extern "C" void MWidget__get_context(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    func_00255110(p1);
    func_0025A7E0(buf0, *p1);
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    func_0026A118(buf0, 2);
    func_002550B8(p1, 2);
}
