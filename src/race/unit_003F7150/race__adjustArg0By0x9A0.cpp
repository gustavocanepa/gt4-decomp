#include "types.h"

extern "C" void func_00386BF8(char *arg0, char *arg1);

extern "C" void race__adjustArg0By0x9A0(char *arg0) {
    func_00386BF8(arg0 + 0x9A0, arg0);
}
