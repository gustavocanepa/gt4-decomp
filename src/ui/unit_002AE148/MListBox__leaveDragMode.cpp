#include "types.h"

extern "C" void mListBoxHandle__destroy(void *arg0, int arg1);
extern "C" void mListBox__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mListBox__leaveDragMode(s32 arg0, s32 arg1);
extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);

extern "C" void MListBox__leaveDragMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 s0 = arg3;

    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];

        mListBox__initHandleFromCast(buf0, (void *)arg1);
        s32 *p1 = buf1;
        mRenderContext__initHandleFromCast(p1, (void *)s0);
        mListBox__leaveDragMode(buf0[0], p1[0]);
        mRenderContextHandle__destroy(p1, 2);
        mListBoxHandle__destroy(buf0, 2);
    }
}
