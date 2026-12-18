#include "types.h"
struct runtime__writeByteAt0x6Layout {
    char pad0[0x6];
    s8 unk6;
};

extern "C" void runtime__writeByteAt0x6(struct runtime__writeByteAt0x6Layout *object, s8 value) {
    object->unk6 = value;
}
