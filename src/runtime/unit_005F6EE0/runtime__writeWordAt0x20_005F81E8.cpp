#include "types.h"
struct runtime__writeWordAt0x20_005F81E8Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" void runtime__writeWordAt0x20_005F81E8(struct runtime__writeWordAt0x20_005F81E8Layout *object, s32 value) {
    object->unk20 = value;
}
