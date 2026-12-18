#include "types.h"
struct runtime__writeByteAt0x8Layout {
    char pad0[0x8];
    s8 unk8;
};

extern "C" void runtime__writeByteAt0x8(struct runtime__writeByteAt0x8Layout *object, s8 value) {
    object->unk8 = value;
}
