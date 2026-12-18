#include "types.h"
struct runtime__writeWordAt0x164Layout {
    char pad0[0x164];
    s32 unk164;
};

extern "C" void runtime__writeWordAt0x164(struct runtime__writeWordAt0x164Layout *object, s32 value) {
    object->unk164 = value;
}
