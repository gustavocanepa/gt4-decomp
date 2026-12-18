#include "types.h"
struct runtime__writeByteAt0x30Layout {
    char pad0[0x30];
    s8 unk30;
};

extern "C" void runtime__writeByteAt0x30(struct runtime__writeByteAt0x30Layout *object, s8 value) {
    object->unk30 = value;
}
