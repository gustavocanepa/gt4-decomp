#include "types.h"

struct Obj {
    char pad[0x8];
    s32 unk8;
};

extern s32 HSymbol__nil_00323D60;

extern "C" s32 hValue__isValid(Obj *arg0) {
    return arg0->unk8 != HSymbol__nil_00323D60;
}
