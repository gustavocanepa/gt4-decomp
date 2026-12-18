#include "types.h"

extern "C" void hString__initHandleFromCast(void *buf);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void hStringHandle__destroy(void *buf, s32 arg1);

extern "C" void string__get_value(s32 *arg0) {
    s32 buf[4];

    hString__initHandleFromCast(buf);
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
    hStringHandle__destroy(buf, 2);
}
