#include "types.h"

extern "C" void func_001F6FE8(s32 arg0, s32 arg1);

extern "C" void online__pass36AsArg1(void *arg0, s32 arg1) {
    (void)arg0;
    func_001F6FE8(arg1, 0x24);
}
