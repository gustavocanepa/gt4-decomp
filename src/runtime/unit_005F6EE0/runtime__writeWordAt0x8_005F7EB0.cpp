#include "types.h"
struct runtime__writeWordAt0x8_005F7EB0Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" void runtime__writeWordAt0x8_005F7EB0(struct runtime__writeWordAt0x8_005F7EB0Layout *object, s32 value) {
    object->unk8 = value;
}
