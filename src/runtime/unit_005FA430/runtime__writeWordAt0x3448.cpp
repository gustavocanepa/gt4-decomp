#include "types.h"
struct runtime__writeWordAt0x3448Layout {
    char pad0[0x3448];
    s32 unk3448;
};

extern "C" void runtime__writeWordAt0x3448(struct runtime__writeWordAt0x3448Layout *object, s32 value) {
    object->unk3448 = value;
}
