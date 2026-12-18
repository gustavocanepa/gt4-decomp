#include "types.h"
struct runtime__writeWordAt0x1134Layout {
    char pad0[0x1134];
    s32 unk1134;
};

extern "C" void runtime__writeWordAt0x1134(struct runtime__writeWordAt0x1134Layout *object, s32 value) {
    object->unk1134 = value;
}
