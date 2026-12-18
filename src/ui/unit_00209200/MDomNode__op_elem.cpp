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
extern "C" void mDomNode__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32);
extern "C" void func_002098B8(void *, s32, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mDomNodeListHandle__destroy(void *, s32);
extern "C" void mDomNodeHandle__destroy(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);

extern "C" void MDomNode__op_elem(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    s32 *p_s2;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    hString__initHandleFromCast(buf0, arg3);
    p_s3 = buf2;
    p_s2 = buf1;
    if (buf0[0] != 0) {
        mDomNode__initHandleFromCast(p_s3, arg1);
        v_s0 = *p_s3;
        func_002098B8(p_s2, v_s0, adhoc__add0x10ToInput_00314920(buf0[0]));
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mDomNodeListHandle__destroy(p_s2, 0x2);
        mDomNodeHandle__destroy(p_s3, 0x2);
    }
    hStringHandle__destroy(buf0, 0x2);
}
