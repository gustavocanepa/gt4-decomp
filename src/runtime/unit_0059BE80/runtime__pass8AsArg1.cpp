#include "types.h"

extern "C" void func_005B3ED8(s32 arg0, s32 arg1);

extern "C" void runtime__pass8AsArg1(s32 arg0) {
    func_005B3ED8(arg0, 8);
}
