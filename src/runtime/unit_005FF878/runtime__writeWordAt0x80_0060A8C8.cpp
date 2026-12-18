#include "types.h"
struct runtime__writeWordAt0x80_0060A8C8Layout {
    char pad0[0x80];
    s32 unk80;
};

extern "C" void runtime__writeWordAt0x80_0060A8C8(struct runtime__writeWordAt0x80_0060A8C8Layout *object, s32 value) {
    object->unk80 = value;
}
