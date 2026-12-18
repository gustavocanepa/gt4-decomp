#include "types.h"
struct runtime__writeWordAt0x58_005C2548Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" void runtime__writeWordAt0x58_005C2548(struct runtime__writeWordAt0x58_005C2548Layout *object, s32 value) {
    object->unk58 = value;
}
