#include "types.h"
struct runtime__writeByteAt0x11_006015F8Layout {
    char pad0[0x11];
    s8 unk11;
};

extern "C" void runtime__writeByteAt0x11_006015F8(struct runtime__writeByteAt0x11_006015F8Layout *object, s8 value) {
    object->unk11 = value;
}
