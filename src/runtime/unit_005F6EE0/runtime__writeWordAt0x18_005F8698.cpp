#include "types.h"
struct runtime__writeWordAt0x18_005F8698Layout {
    char pad0[0x18];
    s32 unk18;
};

extern "C" void runtime__writeWordAt0x18_005F8698(struct runtime__writeWordAt0x18_005F8698Layout *object, s32 value) {
    object->unk18 = value;
}
