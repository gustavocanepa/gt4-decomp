#include "types.h"
struct runtime__writeWordAt0xAB8Layout {
    char pad0[0xAB8];
    s32 unkAB8;
};

extern "C" void runtime__writeWordAt0xAB8(struct runtime__writeWordAt0xAB8Layout *object, s32 value) {
    object->unkAB8 = value;
}
