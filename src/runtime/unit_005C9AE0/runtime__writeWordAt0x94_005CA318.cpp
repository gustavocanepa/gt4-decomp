#include "types.h"
struct runtime__writeWordAt0x94_005CA318Layout {
    char pad0[0x94];
    s32 unk94;
};

extern "C" void runtime__writeWordAt0x94_005CA318(struct runtime__writeWordAt0x94_005CA318Layout *object, s32 value) {
    object->unk94 = value;
}
