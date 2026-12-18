typedef int s32;

extern "C" s32 (*D_008A0594)(s32, s32);
extern "C" s32 D_008A036C;

extern "C" s32 network__notify008A0594AndReturn0x20(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A0594;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A036C);
    }
    return 0x20;
}
