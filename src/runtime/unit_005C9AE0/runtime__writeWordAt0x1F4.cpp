#include "types.h"
struct runtime__writeWordAt0x1F4Layout {
    char pad0[0x1F4];
    s32 unk1F4;
};

extern "C" void runtime__writeWordAt0x1F4(struct runtime__writeWordAt0x1F4Layout *object, s32 value) {
    object->unk1F4 = value;
}
