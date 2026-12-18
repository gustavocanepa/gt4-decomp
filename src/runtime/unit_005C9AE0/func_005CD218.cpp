#include "types.h"

struct Obj {
    char pad[0x10];
    s32 unk10;
};

extern "C" s32 race__addressOfGlobal0x6A6240(s32 arg0);

extern "C" s32 func_005CD218(struct Obj *arg0) {
    return race__addressOfGlobal0x6A6240(arg0->unk10 + 0x1650);
}
