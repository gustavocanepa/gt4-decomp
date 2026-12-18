typedef int s32;

extern "C" s32 (*D_008A043C)(s32, s32);
extern "C" s32 D_008A0214;

extern "C" s32 network__notify008A043CAndReturn0x48(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A043C;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A0214);
    }
    return 0x48;
}
