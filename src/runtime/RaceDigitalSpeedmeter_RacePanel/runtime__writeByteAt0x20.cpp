#include "types.h"
struct runtime__writeByteAt0x20Layout {
    char pad0[0x20];
    s8 unk20;
};

extern "C" void runtime__writeByteAt0x20(struct runtime__writeByteAt0x20Layout *object, s8 value) {
    object->unk20 = value;
}
