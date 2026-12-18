#include "types.h"
struct runtime__writeWordAt0xB4_005EA180Layout {
    char pad0[0xB4];
    s32 unkB4;
};

extern "C" void runtime__writeWordAt0xB4_005EA180(struct runtime__writeWordAt0xB4_005EA180Layout *object, s32 value) {
    object->unkB4 = value;
}
