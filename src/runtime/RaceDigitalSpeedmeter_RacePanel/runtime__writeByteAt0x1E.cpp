#include "types.h"
struct runtime__writeByteAt0x1ELayout {
    char pad0[0x1E];
    s8 unk1E;
};

extern "C" void runtime__writeByteAt0x1E(struct runtime__writeByteAt0x1ELayout *object, s8 value) {
    object->unk1E = value;
}
