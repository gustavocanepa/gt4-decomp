#include "types.h"
struct runtime__writeWordAt0xE4_005EA9E8Layout {
    char pad0[0xE4];
    s32 unkE4;
};

extern "C" void runtime__writeWordAt0xE4_005EA9E8(struct runtime__writeWordAt0xE4_005EA9E8Layout *object, s32 value) {
    object->unkE4 = value;
}
