#include "types.h"

extern "C" void func_005011C8(s32 arg0);

extern "C" void network__adjustArg0By0xB8(s32 arg0) {
    func_005011C8(arg0 + 0xB8);
}
