#include "types.h"
struct runtime__writeWordAt0x38_0060AF20Layout {
    char pad0[0x38];
    s32 unk38;
};

extern "C" void runtime__writeWordAt0x38_0060AF20(struct runtime__writeWordAt0x38_0060AF20Layout *object, s32 value) {
    object->unk38 = value;
}
