#include "types.h"
struct runtime__writeByteAt0x48Layout {
    char pad0[0x48];
    s8 unk48;
};

extern "C" void runtime__writeByteAt0x48(struct runtime__writeByteAt0x48Layout *object, s8 value) {
    object->unk48 = value;
}
