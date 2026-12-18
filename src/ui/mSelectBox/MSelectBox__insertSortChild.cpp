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

extern "C" void mSelectBox__initHandleFromCast(void *);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void hFunctionObject__initHandleFromCast(void *, void *);
extern "C" void func_002DC000(s32, s32, void *, void *, void *);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mWidgetHandle__destroy(void *, s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mSelectBoxHandle__destroy(void *, s32);

extern "C" void MSelectBox__insertSortChild(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 buf4[4];
    s32 *p_s3;
    s32 *p_s2;
    s32 *p_s1;
    s32 *p_s0;
    if (arg2 >= 0x3) {
        mSelectBox__initHandleFromCast(buf0);
        p_s3 = buf1;
        mRenderContext__initHandleFromCast(p_s3, arg3);
        p_s2 = buf2;
        mWidget__initHandleFromCast(p_s2, (char *)arg3 + 0x4);
        p_s1 = buf3;
        hFunctionObject__initHandleFromCast(p_s1, (char *)arg3 + 0x8);
        p_s0 = buf4;
        hFunctionObject__initHandleFromCast(p_s0, (char *)arg3 + 0xc);
        func_002DC000(buf0[0], *p_s3, p_s2, p_s1, p_s0);
        hFunctionObjectHandle__destroy(p_s0, 0x2);
        hFunctionObjectHandle__destroy(p_s1, 0x2);
        mWidgetHandle__destroy(p_s2, 0x2);
        mRenderContextHandle__destroy(p_s3, 0x2);
        mSelectBoxHandle__destroy(buf0, 0x2);
    }
}
