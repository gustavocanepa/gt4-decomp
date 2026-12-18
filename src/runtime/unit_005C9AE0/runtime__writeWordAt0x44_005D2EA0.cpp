#include "types.h"
struct runtime__writeWordAt0x44_005D2EA0Layout {
    char pad0[0x44];
    s32 unk44;
};

extern "C" void runtime__writeWordAt0x44_005D2EA0(struct runtime__writeWordAt0x44_005D2EA0Layout *object, s32 value) {
    object->unk44 = value;
}
