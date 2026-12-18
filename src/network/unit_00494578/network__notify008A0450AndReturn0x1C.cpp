typedef int s32;

extern "C" s32 (*D_008A0450)(s32, s32);
extern "C" s32 D_008A0228;

extern "C" s32 network__notify008A0450AndReturn0x1C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A0450;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A0228);
    }
    return 0x1C;
}
