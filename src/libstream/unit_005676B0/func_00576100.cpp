#include "ack_queue.h"

extern "C" s32 func_005B72A8();

extern "C" void func_00576100(IntrSection *arg0) {
    s32 temp_a0 = func_005B72A8();
    s32 temp_v0 = arg0->depth + 1;
    arg0->depth = temp_v0;
    if (temp_v0 == 1) {
        arg0->enabled = temp_a0;
    }
}
