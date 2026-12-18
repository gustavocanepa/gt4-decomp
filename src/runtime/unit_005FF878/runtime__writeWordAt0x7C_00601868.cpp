#include "types.h"
struct runtime__writeWordAt0x7C_00601868Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" void runtime__writeWordAt0x7C_00601868(struct runtime__writeWordAt0x7C_00601868Layout *object, s32 value) {
    object->unk7C = value;
}
