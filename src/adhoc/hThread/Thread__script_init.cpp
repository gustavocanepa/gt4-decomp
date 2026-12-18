#include "types.h"

extern "C" void RefHandle__initEmpty_0030BB18(void *buf);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void RefHandle__destroy_00309378(void *buf, s32 arg1);

extern "C" void Thread__script_init(s32 *arg0) {
    s32 buf[4];

    RefHandle__initEmpty_0030BB18(buf);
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
    RefHandle__destroy_00309378(buf, 2);
}
