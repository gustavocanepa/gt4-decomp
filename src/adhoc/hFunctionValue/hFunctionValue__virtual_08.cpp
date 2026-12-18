#include "types.h"

extern "C" void func_002FA0B8(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void func_002F9B38(s32 *arg0, s32 arg1);

extern "C" void hFunctionValue__virtual_08(s32 arg1, s32 *arg0) {
    s32 buf[4];
    s32 temp_v0;

    func_002FA0B8(buf, arg1);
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
    func_002F9B38(buf, 2);
}
