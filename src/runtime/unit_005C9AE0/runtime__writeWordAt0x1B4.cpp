#include "types.h"
struct runtime__writeWordAt0x1B4Layout {
    char pad0[0x1B4];
    s32 unk1B4;
};

extern "C" void runtime__writeWordAt0x1B4(struct runtime__writeWordAt0x1B4Layout *object, s32 value) {
    object->unk1B4 = value;
}
