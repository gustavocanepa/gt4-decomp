typedef int s32;

extern "C" s32 (*D_008A0574)(s32, s32);
extern "C" s32 D_008A034C;

extern "C" s32 network__notify008A0574AndReturn0xC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 (*temp_v1)(s32, s32) = D_008A0574;

    if (temp_v1 != 0) {
        temp_v1(arg3, D_008A034C);
    }
    return 0xC8;
}
