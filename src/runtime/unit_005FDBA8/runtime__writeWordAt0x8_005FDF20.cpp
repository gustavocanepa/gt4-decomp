#include "types.h"
struct runtime__writeWordAt0x8_005FDF20Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" void runtime__writeWordAt0x8_005FDF20(struct runtime__writeWordAt0x8_005FDF20Layout *object, s32 value) {
    object->unk8 = value;
}
