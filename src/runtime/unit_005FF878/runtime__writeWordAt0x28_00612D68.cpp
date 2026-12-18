#include "types.h"
struct runtime__writeWordAt0x28_00612D68Layout {
    char pad0[0x28];
    s32 unk28;
};

extern "C" void runtime__writeWordAt0x28_00612D68(struct runtime__writeWordAt0x28_00612D68Layout *object, s32 value) {
    object->unk28 = value;
}
