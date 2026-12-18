#include "types.h"

extern "C" void func_004B4A60(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern "C" void network__pass1AsArg3(s32 arg0, s32 arg1, s32 arg2) {
    func_004B4A60(arg0, arg1, arg2, 1);
}
