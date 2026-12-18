#include "types.h"

struct Obj;

extern "C" void setFlagsAt0x1140(Obj *arg0, s32 arg1, s32 arg2);

extern "C" void func_00601D38(Obj *arg0, s32 arg1) {
    setFlagsAt0x1140(arg0, 0x400, arg1 > 0);
}
