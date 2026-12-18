#include "types.h"

extern "C" void mTextFaceHandle__destroy(void *arg0, s32 arg1);
extern "C" void mTextFace__initHandleFromCast(void *arg0);
extern "C" s32 ui__forwardWordAt0x104ToAdd0x8ToInput(s32 arg0);
extern "C" void hStringHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void hString__allocateHandle(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MTextFace__get_value(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    mTextFace__initHandleFromCast(sp);
    {
        s32 t = ui__forwardWordAt0x104ToAdd0x8ToInput(sp[0]);
        p1 = sp10;
        hString__allocateHandle(p1, t);
    }
    if (arg0 != p1) {
        temp_s0 = *p1;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        temp_a0 = *arg0;
        if (temp_a0 != 0) {
            RefCounter__release(temp_a0);
        }
        *arg0 = temp_s0;
    }
    hStringHandle__destroy(p1, 2);
    mTextFaceHandle__destroy(sp, 2);
}
