#include "types.h"
struct runtime__writeWordAt0x1D4Layout {
    char pad0[0x1D4];
    s32 unk1D4;
};

extern "C" void runtime__writeWordAt0x1D4(struct runtime__writeWordAt0x1D4Layout *object, s32 value) {
    object->unk1D4 = value;
}
