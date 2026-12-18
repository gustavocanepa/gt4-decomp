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

extern "C" void mTextFace__initHandleFromCast(void *);
extern "C" void mColorObject__allocateHandle_00204558(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mColorObjectHandle__destroy(void *, s32);
extern "C" void mTextFaceHandle__destroy(void *, s32);

extern "C" void MTextFace__get_shadow_color(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    mTextFace__initHandleFromCast(buf0);
    p_s2 = buf1;
    mColorObject__allocateHandle_00204558(p_s2, buf0[0] + 0xe0);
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
    mColorObjectHandle__destroy(p_s2, 0x2);
    mTextFaceHandle__destroy(buf0, 0x2);
}
