#include "types.h"

extern "C" void mDomNode__initHandleFromCast(s32 *arg0);
extern "C" void func_00209928(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void hArrayHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mDomNodeHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MDomNode__get_elems(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    mDomNode__initHandleFromCast(p1);
    func_00209928(buf0, *p1);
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
    hArrayHandle__destroy(buf0, 2);
    mDomNodeHandle__destroy(p1, 2);
}
