#include "types.h"
struct runtime__writeByteAt0x7Layout {
    char pad0[0x7];
    s8 unk7;
};

extern "C" void runtime__writeByteAt0x7(struct runtime__writeByteAt0x7Layout *object, s8 value) {
    object->unk7 = value;
}
