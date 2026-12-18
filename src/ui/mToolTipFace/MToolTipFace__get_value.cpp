#include "types.h"

extern "C" void mToolTipFace__initHandleFromCast(s32 *arg0);
extern "C" s32 ui__add0x104ToInput_00249EE0(s32 arg0);
extern "C" void hString__allocateHandle(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void hStringHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mToolTipFaceHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MToolTipFace__get_value(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    mToolTipFace__initHandleFromCast(p1);
    hString__allocateHandle(buf0, ui__add0x104ToInput_00249EE0(*p1));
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
    mToolTipFaceHandle__destroy(p1, 2);
}
