#include "types.h"
struct runtime__writeWordAt0x108_005EA548Layout {
    char pad0[0x108];
    s32 unk108;
};

extern "C" void runtime__writeWordAt0x108_005EA548(struct runtime__writeWordAt0x108_005EA548Layout *object, s32 value) {
    object->unk108 = value;
}
