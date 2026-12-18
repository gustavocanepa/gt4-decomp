#include "types.h"
struct runtime__writeWordAt0xB8_005FBA48Layout {
    char pad0[0xB8];
    s32 unkB8;
};

extern "C" void runtime__writeWordAt0xB8_005FBA48(struct runtime__writeWordAt0xB8_005FBA48Layout *object, s32 value) {
    object->unkB8 = value;
}
