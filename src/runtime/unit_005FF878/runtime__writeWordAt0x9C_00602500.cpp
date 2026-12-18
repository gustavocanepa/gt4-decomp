#include "types.h"
struct runtime__writeWordAt0x9C_00602500Layout {
    char pad0[0x9C];
    s32 unk9C;
};

extern "C" void runtime__writeWordAt0x9C_00602500(struct runtime__writeWordAt0x9C_00602500Layout *object, s32 value) {
    object->unk9C = value;
}
