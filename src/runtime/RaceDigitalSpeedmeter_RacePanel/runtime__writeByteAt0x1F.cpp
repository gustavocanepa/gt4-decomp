#include "types.h"
struct runtime__writeByteAt0x1FLayout {
    char pad0[0x1F];
    s8 unk1F;
};

extern "C" void runtime__writeByteAt0x1F(struct runtime__writeByteAt0x1FLayout *object, s8 value) {
    object->unk1F = value;
}
