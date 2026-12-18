#include "types.h"
struct runtime__writeByteAt0x12Layout {
    char pad0[0x12];
    s8 unk12;
};

extern "C" void runtime__writeByteAt0x12(struct runtime__writeByteAt0x12Layout *object, s8 value) {
    object->unk12 = value;
}
