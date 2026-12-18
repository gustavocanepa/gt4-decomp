#include "types.h"

extern "C" void func_00295A80(void *arg0, s32 arg1);
extern "C" void func_00295AD8(void *arg0);
extern "C" s32 func_002964F8(s32 arg0);
extern "C" void func_00312318(s32 *arg0, s32 arg1);
extern "C" void func_00314B20(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MFrameImageFace__getTRImagePath(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    func_00295AD8(sp);
    {
        s32 t = func_002964F8(sp[0]);
        p1 = sp10;
        func_00314B20(p1, t);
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
    func_00312318(p1, 2);
    func_00295A80(sp, 2);
}
