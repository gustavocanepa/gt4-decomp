#include "types.h"
struct runtime__writeByteAt0x10_005CDED0Layout {
    char pad0[0x10];
    s8 unk10;
};

extern "C" void runtime__writeByteAt0x10_005CDED0(struct runtime__writeByteAt0x10_005CDED0Layout *object, s8 value) {
    object->unk10 = value;
}
