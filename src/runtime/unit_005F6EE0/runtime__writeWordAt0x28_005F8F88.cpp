#include "types.h"
struct runtime__writeWordAt0x28_005F8F88Layout {
    char pad0[0x28];
    s32 unk28;
};

extern "C" void runtime__writeWordAt0x28_005F8F88(struct runtime__writeWordAt0x28_005F8F88Layout *object, s32 value) {
    object->unk28 = value;
}
