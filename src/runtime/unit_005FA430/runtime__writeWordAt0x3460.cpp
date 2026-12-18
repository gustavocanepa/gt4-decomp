#include "types.h"
struct runtime__writeWordAt0x3460Layout {
    char pad0[0x3460];
    s32 unk3460;
};

extern "C" void runtime__writeWordAt0x3460(struct runtime__writeWordAt0x3460Layout *object, s32 value) {
    object->unk3460 = value;
}
