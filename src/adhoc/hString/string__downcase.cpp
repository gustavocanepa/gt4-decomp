#include "types.h"

extern "C" void hString__initHandleFromCast(s32 *arg0);
extern "C" void func_00315008(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void hStringHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void hStringHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void string__downcase(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    hString__initHandleFromCast(p1);
    func_00315008(buf0, *p1);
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
    hStringHandle__destroy(buf0, 2);
    hStringHandle__destroy(p1, 2);
}
