#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void hArray__initHandleFromCast(void *, void *);
extern "C" void mHttp__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32);
extern "C" s32 func_001D97B0(s32, s32, s32, s32, s32, void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mHttpHandle__destroy(void *, s32);
extern "C" void hArrayHandle__destroy(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);

extern "C" void MHttp__SVOLOGIN(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 buf4[4];
    s32 buf5[4];
    s32 buf6[4];
    s32 *p_fp;
    s32 *p_s7;
    s32 *p_s6;
    s32 *p_s5;
    s32 v_s3;
    s32 *p_s1;
    s32 t1, t2, t3, t4, t5;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 0x2) {
        hString__initHandleFromCast(buf0, arg3);
        hString__initHandleFromCast(buf1, (char *)arg3 + 4);
        p_fp = buf2;
        hString__initHandleFromCast(p_fp, (char *)arg3 + 8);
        p_s7 = buf3;
        hString__initHandleFromCast(p_s7, (char *)arg3 + 0xC);
        p_s6 = buf4;
        hArray__initHandleFromCast(p_s6, (char *)arg3 + 0x10);
        p_s5 = buf6;
        mHttp__initHandleFromCast(p_s5, arg1);
        v_s3 = *p_s5;
        t1 = adhoc__add0x10ToInput_00314920(buf0[0]);
        t2 = adhoc__add0x10ToInput_00314920(buf1[0]);
        t3 = adhoc__add0x10ToInput_00314920(p_fp[0]);
        t4 = adhoc__add0x10ToInput_00314920(p_s7[0]);
        t5 = func_001D97B0(v_s3, t1, t2, t3, t4, p_s6);
        p_s1 = buf5;
        adhoc__boxInt(p_s1, t5 != 0);
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s1, 0x2);
        mHttpHandle__destroy(p_s5, 0x2);
        hArrayHandle__destroy(p_s6, 0x2);
        hStringHandle__destroy(p_s7, 0x2);
        hStringHandle__destroy(p_fp, 0x2);
        hStringHandle__destroy(buf1, 0x2);
        hStringHandle__destroy(buf0, 0x2);
    }
}
