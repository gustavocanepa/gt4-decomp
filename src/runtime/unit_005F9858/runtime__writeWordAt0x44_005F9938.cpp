#include "types.h"
struct runtime__writeWordAt0x44_005F9938Layout {
    char pad0[0x44];
    s32 unk44;
};

extern "C" void runtime__writeWordAt0x44_005F9938(struct runtime__writeWordAt0x44_005F9938Layout *object, s32 value) {
    object->unk44 = value;
}
