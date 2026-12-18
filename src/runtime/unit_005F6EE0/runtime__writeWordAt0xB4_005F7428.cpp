#include "types.h"
struct runtime__writeWordAt0xB4_005F7428Layout {
    char pad0[0xB4];
    s32 unkB4;
};

extern "C" void runtime__writeWordAt0xB4_005F7428(struct runtime__writeWordAt0xB4_005F7428Layout *object, s32 value) {
    object->unkB4 = value;
}
