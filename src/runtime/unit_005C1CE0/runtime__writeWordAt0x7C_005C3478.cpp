#include "types.h"
struct runtime__writeWordAt0x7C_005C3478Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" void runtime__writeWordAt0x7C_005C3478(struct runtime__writeWordAt0x7C_005C3478Layout *object, s32 value) {
    object->unk7C = value;
}
