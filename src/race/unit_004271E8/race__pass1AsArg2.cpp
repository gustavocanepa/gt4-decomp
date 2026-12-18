#include "types.h"

extern "C" void func_004330D0(s32 arg0, s32 arg1, s32 arg2);

extern "C" void race__pass1AsArg2(s32 arg0, s32 arg1) {
    func_004330D0(arg0, arg1, 1);
}
