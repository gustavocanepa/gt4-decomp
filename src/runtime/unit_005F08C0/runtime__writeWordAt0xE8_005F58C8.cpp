#include "types.h"
struct runtime__writeWordAt0xE8_005F58C8Layout {
    char pad0[0xE8];
    s32 unkE8;
};

extern "C" void runtime__writeWordAt0xE8_005F58C8(struct runtime__writeWordAt0xE8_005F58C8Layout *object, s32 value) {
    object->unkE8 = value;
}
