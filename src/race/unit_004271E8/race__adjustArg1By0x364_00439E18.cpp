#include "types.h"

extern "C" void func_00439D98(void *arg0, void *arg1);

extern "C" void race__adjustArg1By0x364_00439E18(void *arg0, char *arg1) {
    func_00439D98(arg0, arg1 + 0x364);
}
