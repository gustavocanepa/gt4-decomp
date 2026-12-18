#include "types.h"
struct runtime__writeWordAt0x3444Layout {
    char pad0[0x3444];
    s32 unk3444;
};

extern "C" void runtime__writeWordAt0x3444(struct runtime__writeWordAt0x3444Layout *object, s32 value) {
    object->unk3444 = value;
}
