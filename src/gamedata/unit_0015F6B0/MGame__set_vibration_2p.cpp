typedef int s32;

extern "C" void *mGame__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void func_004308A8(s32, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mGameHandle__destroy(void *, s32);

extern "C" void MGame__set_vibration_2p(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    if (arg2 > 0) {
        mGame__initHandleFromCast(buf0);
        p_s1 = buf1;
        hInt__initHandleFromCast(p_s1, arg3);
        v_s0 = *(s32 *)((char *)buf0[0] + 0x10) + 0x140;
        func_004308A8(v_s0, adhoc__readWordAt0x10_002FE250(*p_s1) != 0);
        HInt__dtor(p_s1, 0x2);
        mGameHandle__destroy(buf0, 0x2);
    }
}
