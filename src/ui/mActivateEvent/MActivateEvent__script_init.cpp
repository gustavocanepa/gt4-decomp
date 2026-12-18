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

extern "C" void mActivateEvent__initHandleFromCast(void *);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void ui__writeWordAt0x18_0028EA10(s32, s32);
extern "C" void func_0028EA70(s32, s32);
extern "C" void mWidgetHandle__destroy(void *, s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mActivateEventHandle__destroy(void *, s32);

extern "C" void MActivateEvent__script_init(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s1;
    s32 *p_s0;
    if (arg2 == 0x2) {
        mActivateEvent__initHandleFromCast(buf0);
        p_s1 = buf1;
        mRenderContext__initHandleFromCast(p_s1, arg3);
        p_s0 = buf2;
        mWidget__initHandleFromCast(p_s0, arg3 + 1);
        ui__writeWordAt0x18_0028EA10(buf0[0], *p_s1);
        func_0028EA70(buf0[0], *p_s0);
        mWidgetHandle__destroy(p_s0, 0x2);
        mRenderContextHandle__destroy(p_s1, 0x2);
        mActivateEventHandle__destroy(buf0, 0x2);
    }
}
