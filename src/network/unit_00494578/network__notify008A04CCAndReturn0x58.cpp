#include "types.h"

extern "C" s32 (*D_008A04CC)(s32, s32);
extern "C" s32 D_008A02A4;

extern "C" s32 network__notify008A04CCAndReturn0x58(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A04CC;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A02A4);
    }
    return 0x58;
}
