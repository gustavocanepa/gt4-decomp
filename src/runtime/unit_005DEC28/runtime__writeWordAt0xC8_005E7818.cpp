#include "types.h"
struct runtime__writeWordAt0xC8_005E7818Layout {
    char pad0[0xC8];
    s32 unkC8;
};

extern "C" void runtime__writeWordAt0xC8_005E7818(struct runtime__writeWordAt0xC8_005E7818Layout *object, s32 value) {
    object->unkC8 = value;
}
