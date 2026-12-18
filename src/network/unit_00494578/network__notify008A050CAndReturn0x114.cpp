#include "types.h"

extern "C" s32 (*D_008A050C)(s32, s32);
extern "C" s32 D_008A02E4;

extern "C" s32 network__notify008A050CAndReturn0x114(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A050C;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A02E4);
    }
    return 0x114;
}
