#include "types.h"
struct runtime__writeWordAt0x9C_0060AF48Layout {
    char pad0[0x9C];
    s32 unk9C;
};

extern "C" void runtime__writeWordAt0x9C_0060AF48(struct runtime__writeWordAt0x9C_0060AF48Layout *object, s32 value) {
    object->unk9C = value;
}
