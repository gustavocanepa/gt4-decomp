#include "types.h"
struct runtime__writeWordAt0x1158Layout {
    char pad0[0x1158];
    s32 unk1158;
};

extern "C" void runtime__writeWordAt0x1158(struct runtime__writeWordAt0x1158Layout *object, s32 value) {
    object->unk1158 = value;
}
