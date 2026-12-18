/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef long s64;
extern "C" void mGameHandle__destroy(void *, int) throw();
extern "C" void *mGame__initHandleFromCast(void *, void *) throw();
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MGame__get_max_entry(s32 *arg0, void *arg1, int arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 newVal, oldVal;
    if (arg2 > 0) {
        mGame__initHandleFromCast(buf0, arg1);
        arg0 = buf1;
        hInt__initHandleFromCast(arg0, arg3);
        arg3 = (void *)*(s32 *)(buf0[0] + 0x10);
        arg3 = (char *)arg3 + 4;
        s32 v = adhoc__readWordAt0x10_002FE250(arg0[0]);
        *(s32 *)((char *)arg3 + 0xC0) = v;
        HInt__dtor(arg0, 2);
        mGameHandle__destroy(buf0, 2);
        return;
    }
    mGame__initHandleFromCast(buf0, arg1);
    s32 *p2 = buf2;
    adhoc__boxInt(p2, *(s32 *)(*(s32 *)(buf0[0] + 0x10) + 0xC4));
    if (arg0 != p2) {
        newVal = p2[0];
        if (newVal != 0)
            RefCounter__retain(newVal);
        oldVal = *arg0;
        if (oldVal != 0)
            RefCounter__release(oldVal);
        *arg0 = newVal;
    }
    HInt__dtor(p2, 2);
    mGameHandle__destroy(buf0, 2);
}
