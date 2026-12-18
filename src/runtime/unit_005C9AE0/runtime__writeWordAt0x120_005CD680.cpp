#include "types.h"
struct runtime__writeWordAt0x120_005CD680Layout {
    char pad0[0x120];
    s32 unk120;
};

extern "C" void runtime__writeWordAt0x120_005CD680(struct runtime__writeWordAt0x120_005CD680Layout *object, s32 value) {
    object->unk120 = value;
}
