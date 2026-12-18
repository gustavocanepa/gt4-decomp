typedef int s32;

extern "C" s32 (*D_008A03D0)(s32, s32);
extern "C" s32 D_008A01A8;

extern "C" s32 network__notify008A03D0AndReturn0x20(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A03D0;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A01A8);
    }
    return 0x20;
}
