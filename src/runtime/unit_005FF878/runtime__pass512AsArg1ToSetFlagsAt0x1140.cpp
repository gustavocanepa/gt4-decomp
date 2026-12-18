#include "types.h"
struct Obj;

extern "C" void setFlagsAt0x1140(struct Obj *arg0, s32 arg1, s32 arg2);

extern "C" void runtime__pass512AsArg1ToSetFlagsAt0x1140(struct Obj *arg0, s32 arg1) {
    setFlagsAt0x1140(arg0, 0x200, arg1);
}
