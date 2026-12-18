#include "types.h"
struct runtime__writeWordAt0x34_0060B2A8Layout {
    char pad0[0x34];
    s32 unk34;
};

extern "C" void runtime__writeWordAt0x34_0060B2A8(struct runtime__writeWordAt0x34_0060B2A8Layout *object, s32 value) {
    object->unk34 = value;
}
