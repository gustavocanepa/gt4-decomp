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

extern "C" void * mNetwork__initHandleFromCast(void *);
extern "C" void * mPipeHandle__copyRetained(void *, s32);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mPipeHandle__destroy(void *, s32);
extern "C" void mNetworkHandle__destroy(void *, s32);

extern "C" void MNetwork__imHaveMessage(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s3;
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s3 = buf3;
    mNetwork__initHandleFromCast(p_s3);
    p_s2 = buf1;
    mPipeHandle__copyRetained(p_s2, *p_s3 + 0x1c4);
    adhoc__boxInt(buf0, *(s32 *)((char *)(*p_s2) + 0x18));
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf0, 0x2);
    mPipeHandle__destroy(p_s2, 0x2);
    mNetworkHandle__destroy(p_s3, 0x2);
}
