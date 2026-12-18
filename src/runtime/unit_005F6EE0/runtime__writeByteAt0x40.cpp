#include "types.h"
struct runtime__writeByteAt0x40Layout {
    char pad0[0x40];
    s8 unk40;
};

extern "C" void runtime__writeByteAt0x40(struct runtime__writeByteAt0x40Layout *object, s8 value) {
    object->unk40 = value;
}
