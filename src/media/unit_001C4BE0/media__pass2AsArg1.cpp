#include "types.h"

extern "C" void func_001D2610(s32 arg0, s32 arg1);

extern "C" void media__pass2AsArg1(s32 arg0) {
    func_001D2610(arg0, 2);
}
