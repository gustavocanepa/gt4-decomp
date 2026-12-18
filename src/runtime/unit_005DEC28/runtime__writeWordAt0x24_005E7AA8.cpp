#include "types.h"
struct runtime__writeWordAt0x24_005E7AA8Layout {
    char pad0[0x24];
    s32 unk24;
};

extern "C" void runtime__writeWordAt0x24_005E7AA8(struct runtime__writeWordAt0x24_005E7AA8Layout *object, s32 value) {
    object->unk24 = value;
}
