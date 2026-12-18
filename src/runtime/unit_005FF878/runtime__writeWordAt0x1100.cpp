#include "types.h"
struct runtime__writeWordAt0x1100Layout {
    char pad0[0x1100];
    s32 unk1100;
};

extern "C" void runtime__writeWordAt0x1100(struct runtime__writeWordAt0x1100Layout *object, s32 value) {
    object->unk1100 = value;
}
