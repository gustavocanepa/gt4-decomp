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

extern "C" void mScriptWatcher__initHandleFromCast(void *);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void hFunctionObject__initHandleFromCast(void *, void *);
extern "C" void func_002CEB20(s32, void *);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mScriptWatcherHandle__destroy(void *, s32);

extern "C" void MScriptWatcher__script_init(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s1;
    s32 *p_s0;
    if (arg2 >= 0x2) {
        mScriptWatcher__initHandleFromCast(buf0);
        p_s1 = buf1;
        mRenderContext__initHandleFromCast(p_s1, arg3);
        p_s0 = buf2;
        *(s32 *)((char *)buf0[0] + 0x1c) = *p_s1;
        hFunctionObject__initHandleFromCast(p_s0, (char *)arg3 + 0x4);
        func_002CEB20(buf0[0], p_s0);
        hFunctionObjectHandle__destroy(p_s0, 0x2);
        mRenderContextHandle__destroy(p_s1, 0x2);
        mScriptWatcherHandle__destroy(buf0, 0x2);
    }
}
