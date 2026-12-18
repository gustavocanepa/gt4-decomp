#include "types.h"
struct runtime__writeWordAt0x28_00600420Layout {
    char pad0[0x28];
    s32 unk28;
};

extern "C" void runtime__writeWordAt0x28_00600420(struct runtime__writeWordAt0x28_00600420Layout *object, s32 value) {
    object->unk28 = value;
}
