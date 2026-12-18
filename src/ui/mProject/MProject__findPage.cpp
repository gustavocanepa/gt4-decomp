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

extern "C" void mProject__initHandleFromCast(void *);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32);
extern "C" s32 func_00229B48(s32, s32);
extern "C" void mRootWindowHandle__initRetained(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mRootWindowHandle__destroy(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void mProjectHandle__destroy(void *, s32);

extern "C" void MProject__findPage(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s3;
    s32 v_s0;
    s32 *p_s1;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mProject__initHandleFromCast(buf0);
        p_s3 = buf1;
        hString__initHandleFromCast(p_s3, arg3);
        v_s0 = buf0[0];
        t1 = func_00229B48(v_s0, adhoc__add0x10ToInput_00314920(*p_s3));
        p_s1 = buf2;
        buf3[0] = t1;
        mRootWindowHandle__initRetained(p_s1, buf3);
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
        mRootWindowHandle__destroy(p_s1, 0x2);
        hStringHandle__destroy(p_s3, 0x2);
        mProjectHandle__destroy(buf0, 0x2);
    }
}
