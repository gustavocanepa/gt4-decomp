#include "types.h"

extern "C" void func_003BB898(s32 arg0);

extern "C" void runtime__adjustArg0By0x928(s32 arg0) {
    func_003BB898(arg0 + 0x928);
}
