typedef int s32;

extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void *mGame__initHandleFromCast(void *, void *);
extern "C" s32 func_00314AD8(s32);
extern "C" void race__adjustArg0By0x8_0043AF08(s32, s32);
extern "C" void mGameHandle__destroy(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);

extern "C" void MGame__set_username(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    hString__initHandleFromCast(buf0, arg3);
    p_s1 = buf1;
    mGame__initHandleFromCast(p_s1, arg1);
    v_s0 = *(s32 *)((char *)*p_s1 + 0x10) + 0x348;
    race__adjustArg0By0x8_0043AF08(v_s0, func_00314AD8(buf0[0]));
    mGameHandle__destroy(p_s1, 0x2);
    hStringHandle__destroy(buf0, 0x2);
}
