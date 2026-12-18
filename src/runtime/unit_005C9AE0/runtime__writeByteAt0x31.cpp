#include "types.h"
struct runtime__writeByteAt0x31Layout {
    char pad0[0x31];
    s8 unk31;
};

extern "C" void runtime__writeByteAt0x31(struct runtime__writeByteAt0x31Layout *object, s8 value) {
    object->unk31 = value;
}
