#include "types.h"

struct Obj {
    char pad[0x10];
    s32 unk10;
};

extern "C" void network__passZeroAsArg1(s32 arg0, struct Obj *arg1);

extern "C" void func_004F70D0(struct Obj *arg0) {
    network__passZeroAsArg1(arg0->unk10, arg0);
}
