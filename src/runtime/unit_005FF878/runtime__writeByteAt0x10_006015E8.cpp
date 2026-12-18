#include "types.h"
struct runtime__writeByteAt0x10_006015E8Layout {
    char pad0[0x10];
    s8 unk10;
};

extern "C" void runtime__writeByteAt0x10_006015E8(struct runtime__writeByteAt0x10_006015E8Layout *object, s8 value) {
    object->unk10 = value;
}
