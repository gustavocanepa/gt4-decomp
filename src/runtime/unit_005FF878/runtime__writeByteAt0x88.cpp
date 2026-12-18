#include "types.h"
struct runtime__writeByteAt0x88Layout {
    char pad0[0x88];
    s8 unk88;
};

extern "C" void runtime__writeByteAt0x88(struct runtime__writeByteAt0x88Layout *object, s8 value) {
    object->unk88 = value;
}
