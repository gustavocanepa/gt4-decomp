#include "types.h"
struct runtime__writeWordAt0xE0_005EA338Layout {
    char pad0[0xE0];
    s32 unkE0;
};

extern "C" void runtime__writeWordAt0xE0_005EA338(struct runtime__writeWordAt0xE0_005EA338Layout *object, s32 value) {
    object->unkE0 = value;
}
