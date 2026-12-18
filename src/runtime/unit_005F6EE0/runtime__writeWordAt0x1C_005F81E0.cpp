#include "types.h"
struct runtime__writeWordAt0x1C_005F81E0Layout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" void runtime__writeWordAt0x1C_005F81E0(struct runtime__writeWordAt0x1C_005F81E0Layout *object, s32 value) {
    object->unk1C = value;
}
