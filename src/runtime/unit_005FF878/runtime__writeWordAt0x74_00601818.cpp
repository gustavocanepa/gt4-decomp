#include "types.h"
struct runtime__writeWordAt0x74_00601818Layout {
    char pad0[0x74];
    s32 unk74;
};

extern "C" void runtime__writeWordAt0x74_00601818(struct runtime__writeWordAt0x74_00601818Layout *object, s32 value) {
    object->unk74 = value;
}
