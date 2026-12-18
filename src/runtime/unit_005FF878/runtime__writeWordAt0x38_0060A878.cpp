#include "types.h"
struct runtime__writeWordAt0x38_0060A878Layout {
    char pad0[0x38];
    s32 unk38;
};

extern "C" void runtime__writeWordAt0x38_0060A878(struct runtime__writeWordAt0x38_0060A878Layout *object, s32 value) {
    object->unk38 = value;
}
