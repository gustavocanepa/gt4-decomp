#include "types.h"
struct runtime__writeByteAt0x1DLayout {
    char pad0[0x1D];
    s8 unk1D;
};

extern "C" void runtime__writeByteAt0x1D(struct runtime__writeByteAt0x1DLayout *object, s8 value) {
    object->unk1D = value;
}
