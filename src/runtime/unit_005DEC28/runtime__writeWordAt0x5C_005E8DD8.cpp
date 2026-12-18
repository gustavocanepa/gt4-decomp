#include "types.h"
struct runtime__writeWordAt0x5C_005E8DD8Layout {
    char pad0[0x5C];
    s32 unk5C;
};

extern "C" void runtime__writeWordAt0x5C_005E8DD8(struct runtime__writeWordAt0x5C_005E8DD8Layout *object, s32 value) {
    object->unk5C = value;
}
