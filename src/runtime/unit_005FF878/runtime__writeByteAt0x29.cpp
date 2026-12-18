#include "types.h"
struct runtime__writeByteAt0x29Layout {
    char pad0[0x29];
    s8 unk29;
};

extern "C" void runtime__writeByteAt0x29(struct runtime__writeByteAt0x29Layout *object, s8 value) {
    object->unk29 = value;
}
