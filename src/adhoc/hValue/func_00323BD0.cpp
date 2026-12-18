#include "types.h"

struct Struct_00323BD0 {
    char pad0[0x8];
    s32 unk8;
};

extern "C" s32 HSymbol__nil_00323D60;

extern "C" void func_00323BD0(struct Struct_00323BD0 *arg0) {
    s32 *p = &arg0->unk8;

    if (p != &HSymbol__nil_00323D60) {
        *p = HSymbol__nil_00323D60;
    }
}
