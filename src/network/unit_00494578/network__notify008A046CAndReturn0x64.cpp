#include "types.h"

extern "C" s32 (*D_008A046C)(s32, s32);
extern "C" s32 D_008A0244;

extern "C" s32 network__notify008A046CAndReturn0x64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A046C;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A0244);
    }
    return 0x64;
}
