#include "types.h"

extern "C" void func_004FA0E0(s32 arg0, s32 arg1);

extern "C" void runtime__pass5AsArg1(s32 arg0) {
    func_004FA0E0(arg0, 5);
}
