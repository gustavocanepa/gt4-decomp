#include "types.h"
struct runtime__writeWordAt0x4_00601578Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void runtime__writeWordAt0x4_00601578(struct runtime__writeWordAt0x4_00601578Layout *object, s32 value) {
    object->unk4 = value;
}
