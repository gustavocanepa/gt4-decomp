#include "types.h"

extern "C" void mRootWindowHandle__destroy(void *arg0, int arg1);
extern "C" void mRootWindow__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_00235C00(s32 arg0);
extern "C" void mWidgetHandle__initRetained(s32 *arg0, s32 *arg1);
extern "C" void mWidgetHandle__destroy(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MRootWindow__getFocusedWidget(s32 *arg0, void *arg1) {
    s32 buf1[4];
    s32 buf0[4];
    s32 temp;
    s32 newVal;
    s32 oldVal;

    mRootWindow__initHandleFromCast(buf1, arg1);
    s32 *ptemp = &temp;
    temp = func_00235C00(buf1[0]);
    s32 *p0 = buf0;
    mWidgetHandle__initRetained(p0, ptemp);
    if (arg0 != p0) {
        newVal = *p0;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    mWidgetHandle__destroy(p0, 2);
    mRootWindowHandle__destroy(buf1, 2);
}
