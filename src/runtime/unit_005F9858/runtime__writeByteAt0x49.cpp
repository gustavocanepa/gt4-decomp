#include "types.h"
struct runtime__writeByteAt0x49Layout {
    char pad0[0x49];
    s8 unk49;
};

extern "C" void runtime__writeByteAt0x49(struct runtime__writeByteAt0x49Layout *object, s8 value) {
    object->unk49 = value;
}
