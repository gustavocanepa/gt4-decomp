#include "types.h"

extern "C" void *func_005A48D8(void *arg0, s32 arg1, s32 arg2);

extern "C" void engine__pass16AsArg2ToMemset(void *arg0) {
    func_005A48D8(arg0, 0, 0x10);
}
