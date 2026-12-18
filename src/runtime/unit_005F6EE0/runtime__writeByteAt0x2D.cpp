#include "types.h"
struct runtime__writeByteAt0x2DLayout {
    char pad0[0x2D];
    s8 unk2D;
};

extern "C" void runtime__writeByteAt0x2D(struct runtime__writeByteAt0x2DLayout *object, s8 value) {
    object->unk2D = value;
}
