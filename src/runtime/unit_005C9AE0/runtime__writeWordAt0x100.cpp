#include "types.h"
struct runtime__writeWordAt0x100Layout {
    char pad0[0x100];
    s32 unk100;
};

extern "C" void runtime__writeWordAt0x100(struct runtime__writeWordAt0x100Layout *object, s32 value) {
    object->unk100 = value;
}
