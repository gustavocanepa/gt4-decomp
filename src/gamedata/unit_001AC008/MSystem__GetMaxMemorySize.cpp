#include "types.h"

extern "C" s32 libstream__passAddress0x8744D0AsArg0_00575D00(s32 *arg0);
extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void HInt__dtor(s32 *arg0, s32 arg1);

extern "C" void MSystem__GetMaxMemorySize(s32 *arg0) {
    s32 buf[4];
    s32 temp_v0;

    adhoc__boxInt(buf, libstream__passAddress0x8744D0AsArg0_00575D00(arg0));
    if (arg0 != buf) {
        s32 s0 = buf[0];
        if (s0 != 0) {
            RefCounter__retain(s0);
        }
        temp_v0 = *arg0;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        *arg0 = s0;
    }
    HInt__dtor(buf, 2);
}
