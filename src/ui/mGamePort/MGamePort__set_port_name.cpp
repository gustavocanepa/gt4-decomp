#include "types.h"

extern "C" void mGamePort__initHandleFromCast(s32 *arg0);
extern "C" void hString__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_0029C7F8(s32 arg0, s32 *arg1);
extern "C" void hStringHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mGamePortHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MGamePort__set_port_name(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 > 0) {
        s32 buf0[4];
        s32 buf1[4];

        mGamePort__initHandleFromCast(buf0);
        hString__initHandleFromCast(buf1, arg3);
        func_0029C7F8(buf0[0], buf1);
        hStringHandle__destroy(buf1, 2);
        mGamePortHandle__destroy(buf0, 2);
    }
}
