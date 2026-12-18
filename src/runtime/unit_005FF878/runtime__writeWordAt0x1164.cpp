#include "types.h"
struct runtime__writeWordAt0x1164Layout {
    char pad0[0x1164];
    s32 unk1164;
};

extern "C" void runtime__writeWordAt0x1164(struct runtime__writeWordAt0x1164Layout *object, s32 value) {
    object->unk1164 = value;
}
