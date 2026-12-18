#include "types.h"

extern "C" void hFloat__initHandleFromCast(void *buf);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void HFloat__dtor(void *buf, s32 arg1);

extern "C" void float__get_value(s32 *arg0) {
    s32 buf[4];

    hFloat__initHandleFromCast(buf);
    if (arg0 != buf) {
        s32 s0 = buf[0];
        if (s0 != 0) {
            RefCounter__retain(s0);
        }
        s32 temp_v0 = *arg0;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        *arg0 = s0;
    }
    HFloat__dtor(buf, 2);
}
