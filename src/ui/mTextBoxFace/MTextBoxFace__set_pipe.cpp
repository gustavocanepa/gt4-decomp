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

extern "C" void mTextBoxFace__initHandleFromCast(void *);
extern "C" void mPipe__initHandleFromCast(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mPipeHandle__destroy(void *, s32);
extern "C" void mTextBoxFaceHandle__destroy(void *, s32);

extern "C" void MTextBoxFace__set_pipe(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 v_s1;
    s32 v_s0;
    if (arg2 > 0) {
        mTextBoxFace__initHandleFromCast(buf0);
        p_s2 = buf1;
        v_s1 = buf0[0] + 0xbc;
        mPipe__initHandleFromCast(p_s2, arg3);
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
        mPipeHandle__destroy(p_s2, 0x2);
        mTextBoxFaceHandle__destroy(buf0, 0x2);
    }
}
