#include "types.h"
struct runtime__writeByteAt0x28Layout {
    char pad0[0x28];
    s8 unk28;
};

extern "C" void runtime__writeByteAt0x28(struct runtime__writeByteAt0x28Layout *object, s8 value) {
    object->unk28 = value;
}
