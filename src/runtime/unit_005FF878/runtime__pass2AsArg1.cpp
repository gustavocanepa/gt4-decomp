#include "types.h"

extern "C" void func_00578230(s32 arg0, s32 arg1, s32 arg2);

extern "C" void runtime__pass2AsArg1(s32 arg0) {
    func_00578230(arg0, 2, 1);
}
