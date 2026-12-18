#include "types.h"

extern "C" void mMovieFace__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" s32 ui__add0x114ToInput(s32 arg0);
extern "C" void func_0021FAD8(s32 arg0, s32 arg1);
extern "C" void mMovieFaceHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MMovieFace__refOther(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf0[4];
    s32 buf1[4];

    if (arg2 > 0) {
        mMovieFace__initHandleFromCast(buf0, arg1);
        s32 *p1 = buf1;
        mMovieFace__initHandleFromCast(p1, arg3);
        s32 base0 = buf0[0];
        s32 result = ui__add0x114ToInput(p1[0]);
        func_0021FAD8(base0, result);
        mMovieFaceHandle__destroy(p1, 2);
        mMovieFaceHandle__destroy(buf0, 2);
    }
}
