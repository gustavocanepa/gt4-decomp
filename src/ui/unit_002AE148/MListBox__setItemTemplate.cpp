#include "types.h"

extern "C" void mListBox__initHandleFromCast(void *, void *);
extern "C" void mRenderContext__initHandleFromCast(void *, s32 *);
extern "C" void mWidgetHandle__initRetained(void *, s32 *);
extern "C" void func_002B48F0(s32, s32, s32);
extern "C" void mWidgetHandle__destroy(void *, s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mListBoxHandle__destroy(void *, s32);

extern "C" void MListBox__setItemTemplate(s32 *arg0, void *arg1, s32 arg2, s32 *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s1;
    s32 *p_s0;
    s32 *p_v0;
    if (arg2 == 0x2) {
        mListBox__initHandleFromCast(buf0, arg1);
        p_s1 = buf1;
        mRenderContext__initHandleFromCast(p_s1, arg3);
        p_v0 = buf3;
        p_s0 = buf2;
        *p_v0 = arg3[1];
        mWidgetHandle__initRetained(p_s0, p_v0);
        func_002B48F0(buf0[0], *p_s1, *p_s0);
        mWidgetHandle__destroy(p_s0, 0x2);
        mRenderContextHandle__destroy(p_s1, 0x2);
        mListBoxHandle__destroy(buf0, 0x2);
    }
}
