#include "types.h"

struct Obj {
    char pad0[0x10D8];
    s32 unk10D8;
};

extern "C" s32 func_00430270(s32 arg0);

extern "C" s32 race__forwardWordAt0x10D8(Obj *arg0)
{
    return func_00430270(arg0->unk10D8);
}
