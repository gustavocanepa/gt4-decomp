#include "types.h"
struct runtime__writeByteAt0x34Layout {
    char pad0[0x34];
    s8 unk34;
};

extern "C" void runtime__writeByteAt0x34(struct runtime__writeByteAt0x34Layout *object, s8 value) {
    object->unk34 = value;
}
