/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
extern "C" void mColorWindow__initHandleFromCast(void *, void *) throw();
extern "C" void mColorWindowHandle__destroy(void *, s32) throw();
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" s32 func_00288DB0(s32, s32);
extern "C" void mColorObject__allocateHandle_00204558(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mColorObjectHandle__destroy(void *, s32);
extern "C" void MColorWindow__getColor(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s3;
    s32 index;
    s32 newVal;
    s32 oldVal;
    mColorWindow__initHandleFromCast(buf0, arg1);
    index = -1;
    if (arg2 > 0) {
        p_s3 = buf1;
        hInt__initHandleFromCast(p_s3, arg3);
        index = adhoc__readWordAt0x10_002FE250(p_s3[0]);
        HInt__dtor(p_s3, 2);
    } else {
        p_s3 = buf1;
    }
    mColorObject__allocateHandle_00204558(p_s3, func_00288DB0(buf0[0], index));
    if (arg0 != p_s3) {
        newVal = *p_s3;
        if (newVal != 0) RefCounter__retain(newVal);
        oldVal = *arg0;
        if (oldVal != 0) RefCounter__release(oldVal);
        *arg0 = newVal;
    }
    mColorObjectHandle__destroy(p_s3, 2);
    mColorWindowHandle__destroy(buf0, 2);
}
