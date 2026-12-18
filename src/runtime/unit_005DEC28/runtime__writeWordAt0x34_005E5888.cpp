#include "types.h"
struct runtime__writeWordAt0x34_005E5888Layout {
    char pad0[0x34];
    s32 unk34;
};

extern "C" void runtime__writeWordAt0x34_005E5888(struct runtime__writeWordAt0x34_005E5888Layout *object, s32 value) {
    object->unk34 = value;
}
