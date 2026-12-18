#include "types.h"
struct runtime__writeByteAt0x21Layout {
    char pad0[0x21];
    s8 unk21;
};

extern "C" void runtime__writeByteAt0x21(struct runtime__writeByteAt0x21Layout *object, s8 value) {
    object->unk21 = value;
}
