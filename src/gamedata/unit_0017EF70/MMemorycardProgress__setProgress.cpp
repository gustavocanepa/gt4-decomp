#include "types.h"

extern f32 D_00618A38;
extern f32 D_00618A3C;

extern "C" void hFloat__initHandleFromCast(s32 *buf, s32 arg);
extern "C" f32 adhoc__readFloatAt0x10(s32 arg0);
extern "C" void HFloat__dtor(s32 *buf, s32 arg1);

extern "C" void MMemorycardProgress__setProgress(s32 arg0, s32 argc, s32 argv) {
    if (argc > 0) {
        s32 buf[4];
        hFloat__initHandleFromCast(buf, argv);
        D_00618A38 = D_00618A3C = adhoc__readFloatAt0x10(buf[0]);
        HFloat__dtor(buf, 2);
    }
}
