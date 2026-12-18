#include "types.h"

extern "C" void func_00537F58(s32 arg0, s32 arg1, s32 arg2);

extern "C" void network__pass2AsArg1(s32 arg0, s32 arg1) {
    func_00537F58(arg0, 2, arg1);
}
