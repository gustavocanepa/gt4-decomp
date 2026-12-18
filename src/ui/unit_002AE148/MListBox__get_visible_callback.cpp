#include "types.h"

extern "C" void mListBoxHandle__destroy(void *arg0, int arg1);
extern "C" void mListBox__initHandleFromCast(void *arg0, void *arg1);
extern "C" void ui__adjustArg1By0x114ToRefHandle_copyRetained(void *arg0, char *arg1);
extern "C" void func_002B4810(char *arg0, void *arg1);
extern "C" void hFunctionObjectHandle__destroy(void *arg0, int arg1);
extern "C" void hFunctionObject__initHandleFromCast(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MListBox__get_visible_callback(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    char *h[4];
    if (arg2 == 0) {
        s32 buf[4];
        s32 *buf0;
        s32 newVal;
        s32 oldVal;
        mListBox__initHandleFromCast(h, arg1);
        buf0 = buf;
        ui__adjustArg1By0x114ToRefHandle_copyRetained(buf0, h[0]);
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
        hFunctionObjectHandle__destroy(buf0, 2);
        mListBoxHandle__destroy(h, 2);
    } else if (arg2 == 1) {
        s32 buf2[4];
        s32 *p2;
        mListBox__initHandleFromCast(h, arg1);
        p2 = buf2;
        hFunctionObject__initHandleFromCast(p2, arg3);
        func_002B4810(h[0], p2);
        hFunctionObjectHandle__destroy(p2, 2);
        mListBoxHandle__destroy(h, 2);
    }
}
