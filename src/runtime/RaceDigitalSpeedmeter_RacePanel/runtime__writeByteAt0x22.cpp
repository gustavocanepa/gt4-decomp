#include "types.h"
struct runtime__writeByteAt0x22Layout {
    char pad0[0x22];
    s8 unk22;
};

extern "C" void runtime__writeByteAt0x22(struct runtime__writeByteAt0x22Layout *object, s8 value) {
    object->unk22 = value;
}
