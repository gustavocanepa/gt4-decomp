#include "types.h"
struct runtime__writeWordAt0x5C_00612478Layout {
    char pad0[0x5C];
    s32 unk5C;
};

extern "C" void runtime__writeWordAt0x5C_00612478(struct runtime__writeWordAt0x5C_00612478Layout *object, s32 value) {
    object->unk5C = value;
}
