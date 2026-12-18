#include "types.h"

extern "C" s32 (*D_008A0498)(s32, s32);
extern "C" s32 D_008A0270;

extern "C" s32 network__notify008A0498AndReturn0x24(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A0498;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A0270);
    }
    return 0x24;
}
