#include "types.h"
struct runtime__writeWordAt0x40_0060F888Layout {
    char pad0[0x40];
    s32 unk40;
};

extern "C" void runtime__writeWordAt0x40_0060F888(struct runtime__writeWordAt0x40_0060F888Layout *object, s32 value) {
    object->unk40 = value;
}
