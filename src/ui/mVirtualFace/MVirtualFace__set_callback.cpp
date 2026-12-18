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

extern "C" void * mVirtualFace__initHandleFromCast(void *);
extern "C" void * hFunctionObject__initHandleFromCast(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mVirtualFaceHandle__destroy(void *, s32);

extern "C" void MVirtualFace__set_callback(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 v_s1;
    s32 v_s0;
    if (arg2 > 0) {
        mVirtualFace__initHandleFromCast(buf0);
        p_s2 = buf1;
        hFunctionObject__initHandleFromCast(p_s2, arg3);
        v_s1 = buf0[0] + 0xa0;
        if ((char *)v_s1 != (char *)p_s2) {
            v_s0 = *p_s2;
            if (v_s0 != 0) {
                RefCounter__retain(v_s0);
            }
            if (*(s32 *)(char *)v_s1 != 0) {
                RefCounter__release(*(s32 *)(char *)v_s1);
            }
            *(s32 *)(char *)v_s1 = v_s0;
        }
        hFunctionObjectHandle__destroy(p_s2, 0x2);
        mVirtualFaceHandle__destroy(buf0, 0x2);
    }
}
