#include "types.h"

extern "C" void mNetworkHandle__destroy(void *arg0, s32 arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0);
extern "C" void func_001F13C0(s32 *arg0, s32 arg1);
extern "C" void hStringHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MNetwork__getLastErrorCode(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    mNetwork__initHandleFromCast(sp);
    p1 = sp10;
    func_001F13C0(p1, sp[0]);
    if (arg0 != p1) {
        temp_s0 = *p1;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        temp_a0 = *arg0;
        if (temp_a0 != 0) {
            RefCounter__release(temp_a0);
        }
        *arg0 = temp_s0;
    }
    hStringHandle__destroy(p1, 2);
    mNetworkHandle__destroy(sp, 2);
}
