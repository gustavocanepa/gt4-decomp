#include "types.h"
struct runtime__writeWordAt0x74_0060ADE8Layout {
    char pad0[0x74];
    s32 unk74;
};

extern "C" void runtime__writeWordAt0x74_0060ADE8(struct runtime__writeWordAt0x74_0060ADE8Layout *object, s32 value) {
    object->unk74 = value;
}
