#include "types.h"

extern "C" void mListBox__initHandleFromCast(void *);
extern "C" void mRenderContextHandle__initRetained(void *, void *);
extern "C" void mWidgetHandle__initRetained(void *, void *);
extern "C" void func_002B5238(s32, s32, s32);
extern "C" void mWidgetHandle__destroy(void *, s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mListBoxHandle__destroy(void *, s32);

extern "C" void MListBox__enterDragMode(void *arg0, void *arg1, s32 arg2, s32 *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 t30;
    s32 t34;
    s32 *p1;
    s32 *p2;
    s32 *q30;
    s32 *q34;
    s32 v;

    if (arg2 == 0x2) {
        mListBox__initHandleFromCast(buf0);
        v = arg3[0];
        q30 = &t30;
        p1 = buf1;
        *q30 = v;
        mRenderContextHandle__initRetained(p1, q30);
        v = arg3[1];
        q34 = &t34;
        p2 = buf2;
        *q34 = v;
        mWidgetHandle__initRetained(p2, q34);
        func_002B5238(buf0[0], p1[0], p2[0]);
        mWidgetHandle__destroy(p2, 0x2);
        mRenderContextHandle__destroy(p1, 0x2);
        mListBoxHandle__destroy(buf0, 0x2);
    }
}
