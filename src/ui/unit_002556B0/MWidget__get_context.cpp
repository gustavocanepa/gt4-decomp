#include "types.h"

extern "C" void mWidget__initHandleFromCast(s32 *arg0);
extern "C" void ui__adjustArg1By0x30ToRefHandle_copyRetained(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void mWindowContextHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mWidgetHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MWidget__get_context(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    mWidget__initHandleFromCast(p1);
    ui__adjustArg1By0x30ToRefHandle_copyRetained(buf0, *p1);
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
    mWindowContextHandle__destroy(buf0, 2);
    mWidgetHandle__destroy(p1, 2);
}
