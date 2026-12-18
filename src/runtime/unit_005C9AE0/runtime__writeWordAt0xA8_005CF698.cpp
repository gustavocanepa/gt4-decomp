#include "types.h"
struct runtime__writeWordAt0xA8_005CF698Layout {
    char pad0[0xA8];
    s32 unkA8;
};

extern "C" void runtime__writeWordAt0xA8_005CF698(struct runtime__writeWordAt0xA8_005CF698Layout *object, s32 value) {
    object->unkA8 = value;
}
