#include "types.h"

extern "C" void func_0023DE48(s32 *arg0);
extern "C" s32 func_0023FB68(s32 arg0);
extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void HInt__dtor(s32 *arg0, s32 arg1);
extern "C" void func_0023DDF0(s32 *arg0, s32 arg1);

extern "C" void MSound__isPlayingStream(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    func_0023DE48(p1);
    adhoc__boxInt(buf0, func_0023FB68(*p1) != 0);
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
    HInt__dtor(buf0, 2);
    func_0023DDF0(p1, 2);
}
