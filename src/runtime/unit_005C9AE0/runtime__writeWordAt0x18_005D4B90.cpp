#include "types.h"
struct runtime__writeWordAt0x18_005D4B90Layout {
    char pad0[0x18];
    s32 unk18;
};

extern "C" void runtime__writeWordAt0x18_005D4B90(struct runtime__writeWordAt0x18_005D4B90Layout *object, s32 value) {
    object->unk18 = value;
}
