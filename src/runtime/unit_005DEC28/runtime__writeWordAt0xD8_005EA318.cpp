#include "types.h"
struct runtime__writeWordAt0xD8_005EA318Layout {
    char pad0[0xD8];
    s32 unkD8;
};

extern "C" void runtime__writeWordAt0xD8_005EA318(struct runtime__writeWordAt0xD8_005EA318Layout *object, s32 value) {
    object->unkD8 = value;
}
