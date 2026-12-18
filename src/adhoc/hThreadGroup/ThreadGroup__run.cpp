#include "types.h"

extern "C" void hThreadGroupHandle__destroy(void *arg0, s32 arg1);
extern "C" void hThreadGroup__initHandleFromCast(void *arg0);
extern "C" void func_00323110(s32 *arg0, s32 arg1);
extern "C" void RefHandle__destroy_00309378(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void ThreadGroup__run(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    hThreadGroup__initHandleFromCast(sp);
    p1 = sp10;
    func_00323110(p1, sp[0]);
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
    RefHandle__destroy_00309378(p1, 2);
    hThreadGroupHandle__destroy(sp, 2);
}
